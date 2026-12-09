import argparse
import time
from datetime import datetime
import serial
from serial.tools import list_ports

VENDOR_ID = 0x2E8A
PRODUCT_ID = 0x000A
TASK = "4.2.4"
PROJECT = "421-bme"
LOG_NAME = "device-4-2-4.log"

def find_board():
    for port in list_ports.comports():
        if port.vid == VENDOR_ID and port.pid == PRODUCT_ID:
            return port
    return None

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--address", default="0x76")
    args = parser.parse_args()

    board = find_board()
    if board is None:
        print("Плата не найдена.")
        return

    exchange = []
    with serial.Serial(board.device, timeout=0.5) as port:
        time.sleep(0.2)
        port.reset_input_buffer()
        started = time.monotonic()
        
        cmds = [
            (f"bme_init {args.address}", 0.5),
            ("bme_tm 1000", 2.5),
            ("bme_id", 1.5),
            ("bme_tm 2000", 4.5),
            ("bme_id", 2.0),
            ("bme_tm 1000", 1.0),
            ("bme_init 0x77", 3.0),
            (f"bme_init {args.address}", 2.0),
            ("bme_tm 0", 1.5),
            ("measure", 0.5),
            ("bme_tm 0", 0.5)
        ]
        for cmd, delay in cmds:
            port.write((cmd + "\n").encode("ascii"))
            exchange.append((time.monotonic() - started, "-->", cmd))
            
            end_time = time.monotonic() + delay
            while time.monotonic() < end_time:
                line = port.readline().decode("ascii", "replace").strip()
                if line:
                    exchange.append((time.monotonic() - started, "<--", line))

    with open(LOG_NAME, "w", encoding="utf-8") as log:
        log.write("задание: " + TASK + "\n")
        log.write("проект: " + PROJECT + "\n")
        log.write("устройство: %04x:%04x\n" % (board.vid, board.pid))
        log.write("серийный номер: " + str(board.serial_number) + "\n")
        log.write("порт: " + board.device + "\n")
        log.write("начало: " + datetime.now().isoformat(timespec="seconds") + "\n")
        for moment, direction, text in exchange:
            log.write("%8.3f %s %s\n" % (moment, direction, text))
        log.write("итог: отправлено команд %d\n" % len(cmds))

if __name__ == "__main__":
    main()
