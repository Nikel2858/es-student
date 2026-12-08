import sys
import time
from datetime import datetime
import serial
from serial.tools import list_ports

VENDOR_ID = 0x2E8A
PRODUCT_ID = 0x000A
TASK = "3.3.1"
PROJECT = "331-uart"
LOG_NAME = "device-3-3-1.log"

def find_board():
    for port in list_ports.comports():
        if port.vid == VENDOR_ID and port.pid == PRODUCT_ID:
            return port
    return None

def main():
    c_uf = float(sys.argv[1]) if len(sys.argv) > 1 else 4.7

    board = find_board()
    if board is None:
        print("Плата не найдена.")
        return

    exchange = []
    with serial.Serial(board.device, timeout=0.5) as port:
        time.sleep(0.2)
        port.reset_input_buffer()
        started = time.monotonic()
        
        cmds = ["help", "info", "edge pp", "edge od", "edge pp", "edge od", "edge xx", "edge"]
        for cmd in cmds:
            port.write((cmd + "\n").encode("ascii"))
            exchange.append((time.monotonic() - started, "-->", cmd))
            
            time.sleep(1.0 if cmd.startswith("edge ") and cmd not in ["edge xx", "edge"] else 0.2)
            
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
        log.write("емкость: %.1f uF\n" % c_uf)
        log.write("начало: " + datetime.now().isoformat(timespec="seconds") + "\n")
        for moment, direction, text in exchange:
            log.write("%8.3f %s %s\n" % (moment, direction, text))
        log.write("итог: отправлено команд %d\n" % len(cmds))

if __name__ == "__main__":
    main()
