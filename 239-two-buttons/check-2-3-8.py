import time
from datetime import datetime
import serial
from serial.tools import list_ports

VENDOR_ID = 0x2E8A
PRODUCT_ID = 0x000A
TASK = "2.3.8"
PROJECT = "231-firmware-template"
LOG_NAME = "device-2-3-8.log"

COMMANDS = [
    ("help", 0.5),
    ("info", 0.5),
    ("uptime", 0.5),
    ("led_enable", 0.5),
    ("led_disable", 0.5),
    ("led_blink", 0.5),
    ("led_period 2000", 0.5),
    ("led_period", 0.5),
    ("led_period 0", 0.5),
    ("led_period 5x", 0.5),
    ("button", 0.5),
    ("pi", 0.5),
    ("pi_start", 0.5),
    ("pi", 0.5),
    ("uptime", 0.5),
    ("pi_start", 0.5),
    ("profiling", 0.5),
    ("profiling_reset", 0.5),
    ("unknown_cmd", 0.5),
    ("a" * 70, 0.5),
    ("led_period 1 2 3 4 5", 0.5),
    ("led_enabX\b\ble", 0.5),
    ("led_enable", 0.5),
    ("led_disable", 0.5),
    ("led_blink", 0.5),
    ("led_period 500", 0.5),
    ("button", 0.5),
    ("info", 0.5),
    ("uptime", 0.5),
    ("pi", 0.5),
    ("pi_start 100", 0.5),
    ("pi", 1.0),
    ("pi", 0.5),
    ("help", 0.5),
    ("uptime", 0.5),
    ("info", 0.5)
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
            for char in cmd:
                port.write(char.encode("ascii"))
                time.sleep(0.01)
            port.write(b"\n")
            exchange.append((time.monotonic() - started, "-->", cmd))
            while True:
                line = port.readline().decode("ascii", "replace").strip()
                if not line:
                    break
                exchange.append((time.monotonic() - started, "<--", line))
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
