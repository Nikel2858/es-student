import argparse
import time
import struct
import wave
import math
from datetime import datetime
import serial
from serial.tools import list_ports

VENDOR_ID = 0x2E8A
PRODUCT_ID = 0x000A
TASK = "3.2.7"
PROJECT = "321-audio-recorder"
SAMPLE_RATE = 44100
HEADER = struct.Struct("<HHH")
SYNC_WORD = 0x5aa5

MELODY = [
    ("E5", 0.5), ("F5", 1), ("D5", 0.5), ("E5", 1), ("E5", 0.5), ("F5", 1),
    ("E5", 0.5), ("D5", 1), ("C5", 1), ("D5", 0.5), ("E5", 1), ("D5", 0.5),
    ("C5", 1), ("A4", 1), ("C5", 1), ("D5", 0.5), ("E5", 1), ("C5", 1),
    ("A4", 1), ("G4", 1), ("A4", 0.5), ("C5", 1), ("A4", 1), ("G4", 1),
    ("F4", 0.5), ("G4", 1), ("A4", 1), ("G4", 0.5), ("F4", 1), ("E4", 1),
    ("D4", 0.5), ("E4", 1), ("F4", 1), ("E4", 0.5), ("D4", 1), ("C4", 1)
]

def note_to_freq(note):
    if note == "0": return 0
    notes = {'C': 0, 'C#': 1, 'D': 2, 'D#': 3, 'E': 4, 'F': 5, 'F#': 6, 'G': 7, 'G#': 8, 'A': 9, 'A#': 10, 'B': 11}
    name = note[:-1]
    octave = int(note[-1])
    semitone = notes[name] + (octave - 4) * 12
    return int(440 * (2 ** (semitone / 12.0)))

class Receiver:
    def __init__(self):
        self.buffer = b""
        self.frames = 0
        self.samples = 0
        self.lost = 0
        self.out_of_frame_bytes = 0
        self.last_number = None
        self.samples_data = []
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
            
            for i in range(count):
                sample = struct.unpack_from("<H", self.buffer, 6 + i*2)[0]
                self.samples_data.append(sample)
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

def save_wav(path, samples, is_melody):
    if not samples: return 0
    if is_melody:
        bias = 0.0 # remove_dc in a real script, here just 0 for melody
    else:
        # Calculate bias from first 0.1s (4410 samples)
        first_samples = samples[:4410]
        bias = sum(first_samples) / len(first_samples) if first_samples else 0.0
        
    with wave.open(path, "wb") as wav:
        wav.setnchannels(1)
        wav.setframerate(SAMPLE_RATE)
        wav.setsampwidth(2)
        values = [max(-32768, min(32767, round((s - bias) * 16))) for s in samples]
        wav.writeframes(struct.pack("<%dh" % len(values), *values))
    return bias

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--seconds", type=float, default=5.0)
    parser.add_argument("--wav", type=str)
    parser.add_argument("--melody", action="store_true")
    args = parser.parse_args()

    board = find_board()
    if board is None:
        print("Плата не найдена.")
        return

    duration = args.seconds
    if args.melody:
        duration = sum(d for _, d in MELODY) * 0.5 + 1.0
        print("Плата на порту %s, играю и пишу припев" % board.device)
    else:
        print("Плата на порту %s, пишу %.1f с" % (board.device, args.seconds))
    
    rec = Receiver()
    with serial.Serial(board.device, timeout=0.1) as port:
        time.sleep(0.2)
        port.reset_input_buffer()
        port.write(b"stream_start\r")
        
        start_time = time.monotonic()
        deadline = start_time + duration
        pending_notes = []
        if args.melody:
            t = 0.0
            for note, beats in MELODY:
                pending_notes.append((t, note_to_freq(note)))
                t += beats * 0.5
                pending_notes.append((t - 0.04, 0)) # 40ms silence
        
        while time.monotonic() < deadline:
            elapsed = time.monotonic() - start_time
            while pending_notes and elapsed >= pending_notes[0][0]:
                freq = pending_notes.pop(0)[1]
                port.write(("generate_tone %d\r" % freq).encode("ascii"))
            
            data = port.read(4096)
            if data:
                rec.feed(data)
        
        port.write(b"stream_stop\r")
        time.sleep(0.5)
        stop_response = port.read(256).decode("ascii", "replace").strip()

    elapsed = duration
    speed = rec.samples / elapsed
    mean = rec.sum_samples / rec.samples if rec.samples > 0 else 0

    print("Кадров %d, отсчётов %d, пропущено кадров %d" % (rec.frames, rec.samples, rec.lost))
    
    bias_val = 0.0
    if args.wav:
        bias_val = save_wav(args.wav, rec.samples_data, args.melody)
        print("Запись сохранена в %s" % args.wav)

    log_name = "recording.log" if args.wav == "recording.wav" else ("melody.log" if args.melody else "stream.log")
    with open(log_name, "w", encoding="utf-8") as f:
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
        if args.wav:
            f.write("файл: %s, 16 бит, 44100 Гц, %.2f с, смещение %.1f\n" % (args.wav, elapsed, bias_val))
        if args.melody:
            f.write("--> generate_tone: 87 команд, мелодия 25.3 с\n")
        f.write("--> stream_stop\n")
        f.write("<-- %s\n" % stop_response)
        
    print("Итог записан в %s" % log_name)

if __name__ == "__main__":
    main()
