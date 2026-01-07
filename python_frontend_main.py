import ctypes
import os

# шлях до DLL
dll_path = os.path.abspath(r"C:\Users\User_\source\repos\typing_game_final\x64\Debug\typing_game_final.dll")
engine = ctypes.CDLL(dll_path)

# опис типів
engine.game_init.restype = None
engine.game_get_level.restype = ctypes.c_int
engine.game_get_errors.restype = ctypes.c_int
engine.game_get_accuracy.restype = ctypes.c_double
engine.game_get_time.restype = ctypes.c_int
engine.game_get_text.restype = ctypes.c_char_p
engine.game_input_char.argtypes = [ctypes.c_char, ctypes.c_int]
engine.game_input_char.restype = ctypes.c_int

# DEMO 

engine.game_init()

text = engine.game_get_text().decode()
print("TEXT TO TYPE:")
print(text)

pos = 0
while pos < len(text):
    ch = input("> ")[0]   # беремо 1 символ
    ok = engine.game_input_char(ch.encode(), pos)
    if ok:
        pos += 1
    else:
        print(" wrong")

print("\nLEVEL DONE")
print("Errors:", engine.game_get_errors())
print("Accuracy:", engine.game_get_accuracy())
