import time
import serial
from serial.tools import list_ports

VENDOR_ID = 0x2E8A
PRODUCT_ID = 0x000A

def find_board():
    for p in list_ports.comports():
        if p.vid == VENDOR_ID and p.pid == PRODUCT_ID:
            return p.device
    return None

def main():
    port = find_board()
    if not port:
        print("Плата не найдена")
        return

    cmds = [
        "disp_test_bus",
        "disp_size",
        'disp_text 20 60 0xFFEEDD 0x000000 "T = 23.5 C"',
        'disp_text 20 78 0xFFFFFF 0x245980 "A  B"',
        'disp_text 205 307 0xFFFFFF 0x000000 "A\\"B\\\\C"',
        'disp_text 219 307 0xFFFFFF 0x000000 "A  B"',
        "disp_text 233 307 0xFFFFFF 0x000000 2",
        "disp_text 234 307 0xFFFFFF 0x000000 2",
        "disp_text 233 308 0xFFFFFF 0x000000 2",
        "disp_text 233 294 0xFFFFFF 0x000000 AB",
        "disp_text 233 307 0xFFFFFF 0x000000 CD",
        "disp_text 0 0 0xFFFFFF 0x000000",
        'disp_text 0 0 0xFFFFFF 0x000000 "AB',
        'disp_text 0 0 0xFFFFFF 0x000000 "' + "A"*127 + '"',
        'disp_text 0 0 0xFFFFFF 0x000000 "' + "A"*128 + '"',
        "disp_text 20 96 0xFFFFFF 0x000000 OK",
    ]

    with serial.Serial(port, timeout=0.5) as s:
        time.sleep(0.2)
        s.reset_input_buffer()
        for cmd in cmds:
            s.write((cmd + "\n").encode())
            time.sleep(0.4)
            while s.in_waiting:
                print(s.readline().decode().strip())

if __name__ == "__main__":
    main()
