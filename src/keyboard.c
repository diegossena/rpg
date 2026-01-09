#include "keyboard.h"

inline bool keyboard_pressed(key_t key) {
  u8 byte_index = key / 8;
  u8 bit_index = key % 8;
  return _keyboard_state[byte_index] & (1 << bit_index);
}