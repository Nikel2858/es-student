import argparse
import time
from datetime import datetime
import serial
from serial.tools import list_ports

VENDOR_ID = 0x2E8A
PRODUCT_ID = 0x000A
TASK = "4.2.2"
PROJECT = "421-bme"
LOG_NAME = "device-4-2-2.log"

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
            f"bme_init {args.address}",
            "write_reg 0xE0 0xB6",
            "read_regs 0xF3 1",
            "write_reg 0xF2 0x01",
            "write_reg 0xF4 0x25",
            "read_regs 0xF4 1",
            "read_regs 0xF7 8",
            "read_regs 0xF7 8",
            "bme_raw",
            f"bme_init {args.address}",
            "bme_raw"
        ]
        for cmd in cmds:
            port.write((cmd + "\n").encode("ascii"))
            exchange.append((time.monotonic() - started, "-->", cmd))
            
            time.sleep(0.5)
            while True:
                line = port.readline().decode("ascii", "replace").strip()
                if not line:
                    break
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
