import ctypes

# якщо dll поруч з py
engine = ctypes.CDLL("./typing_game_final.dll")

#  оголошую типи 
engine.game_init.restype = None
engine.game_restart_level.restype = None
engine.game_next_level.restype = None

engine.game_input_char.argtypes = [ctypes.c_char, ctypes.c_int]
engine.game_input_char.restype = ctypes.c_int

engine.game_get_state.restype = ctypes.c_int
engine.game_get_level.restype = ctypes.c_int
engine.game_get_errors.restype = ctypes.c_int
engine.game_get_combo.restype = ctypes.c_int
engine.game_get_wpm.restype = ctypes.c_double
engine.game_get_accuracy.restype = ctypes.c_double
engine.game_get_time_left.restype = ctypes.c_int
engine.game_get_position.restype = ctypes.c_int
engine.game_get_text.restype = ctypes.c_char_p

# ТЕСТ 
engine.game_init()

text = engine.game_get_text().decode("utf-8")
print("TEXT:", text)

pos = 0
for ch in text:
    ok = engine.game_input_char(ch.encode("utf-8"), pos)
    if ok:
        pos += 1

print("STATE:", engine.game_get_state())
print("WPM:", engine.game_get_wpm())
print("ACC:", engine.game_get_accuracy())
print("ERRORS:", engine.game_get_errors())
print("COMBO:", engine.game_get_combo())
