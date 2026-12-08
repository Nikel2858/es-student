import time
from datetime import datetime
import serial
from serial.tools import list_ports

VENDOR_ID = 0x2E8A
PRODUCT_ID = 0x000A
TASK = "3.2.1"
PROJECT = "321-audio-recorder"
LOG_NAME = "device-3-2-1.log"

COMMANDS = [
    ("timer_blink_start 250", 6.0),
    ("pi_start 3000000", 0.5),
    ("uptime", 0.5),
    ("info", 0.5),
    ("pi", 0.5),
    ("timer_blink_stop", 0.5),
    ("timer_blink_start 100", 2.0),
    ("timer_blink_stop", 0.5),
    ("timer_blink_start 5", 0.5),
    ("timer_blink_start", 0.5)
]

def find_board():
    for port in list_ports.comports():
        if port.vid == VENDOR_ID and port.pid == PRODUCT_ID:
            return port
    return None

def talk(board):
    exchange = []
    with serial.Serial(board.device, timeout=0.1) as port:
        time.sleep(0.2)
        port.reset_input_buffer()
        started = time.monotonic()
        
        for cmd, delay in COMMANDS:
            port.write((cmd + "\n").encode("ascii"))
            exchange.append((time.monotonic() - started, "-->", cmd))
            
            # For timer_blink_start 250, we want to send the next commands DURING the blink
            if cmd == "timer_blink_start 250":
                time.sleep(0.5)
                port.write(b"pi_start 3000000\n")
                exchange.append((time.monotonic() - started, "-->", "pi_start 3000000"))
                time.sleep(0.5)
                port.write(b"uptime\n")
                exchange.append((time.monotonic() - started, "-->", "uptime"))
                time.sleep(0.5)
                port.write(b"info\n")
                exchange.append((time.monotonic() - started, "-->", "info"))
                time.sleep(0.5)
                port.write(b"pi\n")
                exchange.append((time.monotonic() - started, "-->", "pi"))
                
                # Read for the remainder of the 6 seconds
                end_time = time.monotonic() + (6.0 - 2.0)
                while time.monotonic() < end_time:
                    line = port.readline().decode("ascii", "replace").strip()
                    if line:
                        exchange.append((time.monotonic() - started, "<--", line))
            else:
                end_time = time.monotonic() + delay
                while time.monotonic() < end_time:
                    line = port.readline().decode("ascii", "replace").strip()
                    if line:
                        exchange.append((time.monotonic() - started, "<--", line))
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
