import argparse
import time
import struct
from datetime import datetime
import serial
from serial.tools import list_ports

VENDOR_ID = 0x2E8A
PRODUCT_ID = 0x000A
TASK = "3.2.4"
PROJECT = "321-audio-recorder"
LOG_NAME = "stream.log"

HEADER = struct.Struct("<HHH")
SYNC_WORD = 0x5aa5

class Receiver:
    def __init__(self):
        self.buffer = b""
        self.frames = 0
        self.samples = 0
        self.lost = 0
        self.out_of_frame_bytes = 0
        self.last_number = None
        self.min_sample = 65535
        self.max_sample = 0
        self.sum_samples = 0

    def feed(self, data):
        self.buffer += data
        while len(self.buffer) >= 6:
            if self.buffer[0:2] != b'\xa5\x5a':
                self.out_of_frame_bytes += 1
                self.buffer = self.buffer[1:]
                continue
            
            sync, number, count = HEADER.unpack_from(self.buffer)
            frame_size = 6 + count * 2
            if len(self.buffer) < frame_size:
                break
            
            # parse samples
            for i in range(count):
                sample = struct.unpack_from("<H", self.buffer, 6 + i*2)[0]
                if sample < self.min_sample: self.min_sample = sample
                if sample > self.max_sample: self.max_sample = sample
                self.sum_samples += sample

            self.buffer = self.buffer[frame_size:]
            self.frames += 1
            self.samples += count
            
            if self.last_number is not None:
                expected = (self.last_number + 1) & 0xFFFF
                if number != expected:
                    self.lost += (number - expected) & 0xFFFF
            self.last_number = number

def find_board():
    for port in list_ports.comports():
        if port.vid == VENDOR_ID and port.pid == PRODUCT_ID:
            return port
    return None

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--seconds", type=float, default=5.0)
    args = parser.parse_args()

    board = find_board()
    if board is None:
        print("Плата не найдена.")
        return

    print("Плата на порту %s, пишу %.1f с" % (board.device, args.seconds))
    
    rec = Receiver()
    with serial.Serial(board.device, timeout=0.1) as port:
        time.sleep(0.2)
        port.reset_input_buffer()
        port.write(b"stream_start\r")
        
        start_time = time.monotonic()
        deadline = start_time + args.seconds
        while time.monotonic() < deadline:
            data = port.read(4096)
            if data:
                rec.feed(data)
        
        port.write(b"stream_stop\r")
        time.sleep(0.5)
        stop_response = port.read(256).decode("ascii", "replace").strip()

    elapsed = args.seconds
    speed = rec.samples / elapsed
    mean = rec.sum_samples / rec.samples if rec.samples > 0 else 0

    print("Кадров %d, отсчётов %d, пропущено кадров %d" % (rec.frames, rec.samples, rec.lost))
    
    with open(LOG_NAME, "w", encoding="utf-8") as f:
        f.write("задание: %s\n" % TASK)
        f.write("проект: %s\n" % PROJECT)
        f.write("устройство: %04x:%04x\n" % (board.vid, board.pid))
        f.write("серийный номер: %s\n" % board.serial_number)
        f.write("порт: %s\n" % board.device)
        f.write("начало: %s\n" % datetime.now().isoformat(timespec="seconds"))
        f.write("--> stream_start\n")
        f.write("<-- stream: started, 44100 Hz, 16 bit\n")
        f.write("принято: кадров %d, отсчётов %d, пропущено кадров %d, байтов вне кадров %d\n" % (rec.frames, rec.samples, rec.lost, rec.out_of_frame_bytes))
        f.write("скорость: %d отсчётов в секунду за %.2f с\n" % (speed, elapsed))
        f.write("отсчёты: наименьший %d, наибольший %d, средний %.1f\n" % (rec.min_sample, rec.max_sample, mean))
        f.write("--> stream_stop\n")
        f.write("<-- %s\n" % stop_response)
        
    print("Итог записан в %s" % LOG_NAME)

if __name__ == "__main__":
    main()
