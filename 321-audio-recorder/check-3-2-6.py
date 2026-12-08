import time
from datetime import datetime
import serial
from serial.tools import list_ports

VENDOR_ID = 0x2E8A
PRODUCT_ID = 0x000A
TASK = "3.2.6"
PROJECT = "321-audio-recorder"
LOG_NAME = "device-3-2-6.log"

COMMANDS = [
    ("reset_reason", 0.5),
    ("wdt_enable 9000", 0.5),
    ("wdt_enable 2000", 0.5),
    ("uptime", 0.5),
    ("uptime", 0.5),
    ("hang", 0.5)
]

def find_board():
    for port in list_ports.comports():
        if port.vid == VENDOR_ID and port.pid == PRODUCT_ID:
            return port
    return None

def wait_reconnect(timeout=10):
    for _ in range(timeout * 10):
        port = find_board()
        if port: return port
        time.sleep(0.1)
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
            
            end_time = time.monotonic() + delay
            while time.monotonic() < end_time:
                line = port.readline().decode("ascii", "replace").strip()
                if line:
                    exchange.append((time.monotonic() - started, "<--", line))
                    
            if cmd == "hang":
                print("Ждём перезагрузки...")
                time.sleep(2.5)
                board = wait_reconnect()
                if not board:
                    print("Плата не появилась.")
                    return exchange
                port = serial.Serial(board.device, timeout=0.5)
                time.sleep(0.5)
                started = time.monotonic()
                
                port.write(b"reset_reason\n")
                exchange.append((0.0, "-->", "reset_reason"))
                port.write(b"uptime\n")
                exchange.append((0.0, "-->", "uptime"))
                time.sleep(1.0)
                while True:
                    line = port.readline().decode("ascii", "replace").strip()
                    if not line:
                        break
                    exchange.append((0.0, "<--", line))
                    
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
