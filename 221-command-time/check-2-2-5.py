import time
from datetime import datetime
import serial
from serial.tools import list_ports

VENDOR_ID = 0x2E8A
PRODUCT_ID = 0x000A
TASK = "2.2.5"
PROJECT = "221-command-time"
LOG_NAME = "device-2-2-5.log"

COMMANDS = [
    ("clk_info", 1.0),
    ("main_time_exec", 1.0),
    ("calc_pi", 6.0),
    ("clk_sys_low", 1.0),
    ("clk_info", 1.0),
    ("main_time_exec", 1.0),
    ("calc_pi", 10.0),
    ("uptime", 1.0),
    ("uptime", 1.0),
    ("clk_sys_default", 1.0),
    ("clk_info", 1.0),
    ("calc_pi", 6.0)
]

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
        
        for cmd, delay in COMMANDS:
            port.write((cmd + "\n").encode("ascii"))
            exchange.append((time.monotonic() - started, "-->", cmd))
            
            while True:
                line = port.readline().decode("ascii", "replace").strip()
                if not line:
                    break
                exchange.append((time.monotonic() - started, "<--", line))
            
            time.sleep(delay)
    
    write_log(board, exchange)
