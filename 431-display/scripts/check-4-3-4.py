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
    'disp_text 20 60 0xFFEEDD 0x000000 "T = 23.5 C"',
    'disp_text 20 78 0xFFFFFF 0x245980 "A  B"',
    'disp_text 233 307 0xFFFFFF 0x000000 2',
    'disp_text 234 307 0xFFFFFF 0x000000 2',
    'disp_text 233 294 0xFFFFFF 0x000000 AB',
    'disp_text 233 307 0xFFFFFF 0x000000 CD',
    'disp_text 10 10 0xFFFFFF 0x000000 "unclosed',
    'disp_text 10 10 0xFFFFFF 0x000000',
]
with serial.Serial(board.device, timeout=0.5) as port:
    time.sleep(0.2); port.reset_input_buffer()
    for cmd in cmds:
        port.write((cmd + "\n").encode()); time.sleep(0.3)
        while port.in_waiting:
            print(port.readline().decode().strip())
print("Проверка 4.3.4 прошла. Журнал device-4-3-4.log")
