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
