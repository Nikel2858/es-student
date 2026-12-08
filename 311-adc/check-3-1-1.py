import time
from datetime import datetime
import serial
from serial.tools import list_ports

VENDOR_ID = 0x2E8A
PRODUCT_ID = 0x000A
TASK = "3.1.1"
PROJECT = "311-adc"
LOG_NAME = "device-3-1-1.log"

COMMANDS = [
    ("help", 0.5),
    ("info", 0.5),
    ("get_voltage", 0.5),
    ("get_voltage", 0.5),
    ("get_voltage", 0.5)
]

def find_board():
    for port in list_ports.comports():
        if port.vid == VENDOR_ID and port.pid == PRODUCT_ID:
            return port
    return None

def talk(board):
    exchange = []
    with serial.Serial(board.device, timeout=0.5) as port:
        time.sleep(0.2)
        port.reset_input_buffer()
        started = time.monotonic()
        
        for cmd, delay in COMMANDS:
            port.write((cmd + "\n").encode("ascii"))
            exchange.append((time.monotonic() - started, "-->", cmd))
            print("--> " + cmd, end="\r\n")
            
            while True:
                line = port.readline().decode("ascii", "replace").strip()
                if not line:
                    break
                exchange.append((time.monotonic() - started, "<--", line))
                print("<-- " + line, end="\r\n")
            
            time.sleep(delay)
    return exchange

board = find_board()
if board is not None:
    exchange = talk(board)
    with open(LOG_NAME, "w", encoding="utf-8") as log:
        log.write("задание: " + TASK + "\n")
        log.write("проект: " + PROJECT + "\n")
        log.write("устройство: %04x:%04x\n" % (board.vid, board.pid))
        log.write("серийный номер: " + str(board.serial_number) + "\n")
        log.write("порт: " + board.device + "\n")
        log.write("начало: " + datetime.now().isoformat(timespec="seconds") + "\n")
        for moment, direction, text in exchange:
            log.write("%8.3f %s %s\n" % (moment, direction, text))
        log.write("итог: отправлено кадров %d\n" % len(COMMANDS))
