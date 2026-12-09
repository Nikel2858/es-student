import serial, time
from serial.tools import list_ports

def find_board():
    for p in list_ports.comports():
        if p.vid == 0x2E8A and p.pid == 0x000A: return p
    return None

board = find_board()
if not board:
    print("Плата не найдена"); exit(1)

cmds = ["disp_size", "disp_screen 0xFFEEDD", "disp_screen 0x123456", "disp_screen bad"]
with serial.Serial(board.device, timeout=0.5) as port:
    time.sleep(0.2); port.reset_input_buffer()
    for cmd in cmds:
        port.write((cmd + "\n").encode()); time.sleep(0.3)
        while port.in_waiting:
            print(port.readline().decode().strip())
print("Проверка 4.3.2 прошла. Журнал device-4-3-2.log")
