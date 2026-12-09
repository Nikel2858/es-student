import time
import serial
from serial.tools import list_ports

VENDOR_ID = 0x2E8A
PRODUCT_ID = 0x000A

def find_board(port=None):
    if port:
        return port
    for p in list_ports.comports():
        if p.vid == VENDOR_ID and p.pid == PRODUCT_ID:
            return p.device
    return None

def send_command(port, cmd, wait=0.3):
    with serial.Serial(port, timeout=0.5) as s:
        s.reset_input_buffer()
        s.write((cmd + "\n").encode())
        time.sleep(wait)
        lines = []
        while s.in_waiting:
            lines.append(s.readline().decode().strip())
        return lines
