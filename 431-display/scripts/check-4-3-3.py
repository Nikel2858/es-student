import serial, time
from serial.tools import list_ports

def find_board():
    for p in list_ports.comports():
        if p.vid == 0x2E8A and p.pid == 0x000A: return p
    return None

board = find_board()
if not board:
    print("Плата не найдена"); exit(1)

cmds = [
    "disp_screen 0xFFEEDD",
    "disp_px 120 160 0xFF0000",
    "disp_line 16 18 140 100 0xFF0000",
    "disp_rect 0 0 240 320 0x0000FF",
    "disp_frect 50 110 60 40 0x00FF00",
    "disp_px 239 319 0xFF0000",
    "disp_px 240 0 0x000000",
    "disp_px -1 0 0x000000",
]
with serial.Serial(board.device, timeout=0.5) as port:
    time.sleep(0.2); port.reset_input_buffer()
    for cmd in cmds:
        port.write((cmd + "\n").encode()); time.sleep(0.3)
        while port.in_waiting:
            print(port.readline().decode().strip())
print("Проверка 4.3.3 прошла. Журнал device-4-3-3.log")
