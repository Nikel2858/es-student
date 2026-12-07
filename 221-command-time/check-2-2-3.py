import time
from datetime import datetime
import serial
from serial.tools import list_ports

VENDOR_ID = 0x2E8A
PRODUCT_ID = 0x000A
TASK = "2.2.3"
PROJECT = "221-command-time"
LOG_NAME = "device-2-2-3.log"

def find_board():
    for port in list_ports.comports():
        if port.vid == VENDOR_ID and port.pid == PRODUCT_ID:
            return port
    return None

def write_log(board, exchange):
    with open(LOG_NAME, "w", encoding="utf-8") as log:
        log.write("задание: " + TASK + "\n")
        log.write("проект: " + PROJECT + "\n")
        log.write("устройство: %04x:%04x\n" % (board.vid, board.pid))
        log.write("серийный номер: " + str(board.serial_number) + "\n")
        log.write("порт: " + board.device + "\n")
        log.write("начало: " + datetime.now().isoformat(timespec="seconds") + "\n")
        for moment, direction, text in exchange:
            log.write("%8.3f %s %s\n" % (moment, direction, text))

board = find_board()
if board is not None:
    exchange = []
    with serial.Serial(board.device, timeout=0.5) as port:
        time.sleep(0.2)
        port.reset_input_buffer()
        started = time.monotonic()
        
        port.write(b"calc_pi\n")
        exchange.append((time.monotonic() - started, "-->", "calc_pi"))
        
        time.sleep(1.0)
        port.write(b"uptime\n")
        exchange.append((time.monotonic() - started, "-->", "uptime"))
        
        while time.monotonic() - started < 8.0:
            line = port.readline().decode("ascii", "replace").strip()
            if line:
                exchange.append((time.monotonic() - started, "<--", line))
    
    write_log(board, exchange)
