#include "console.h"

void console_fwrite(const char* message, ...) {
  va_list args;
  va_start(args, message);
  char buffer[TEXT_SIZE];
  i32 length = string_format_va(buffer, sizeof(buffer) + 1, message, args);
  va_end(args);
  if (length < 0)
    return;
  console_write(buffer, length);
}
void console_write_buffer(const u8* buffer, u64 size) {
  if (size) {
    console_fwrite("%02x", *buffer);
    ++buffer;
    if (--size) {
      while (true) {
        console_fwrite(" %02x", *buffer);
        if (!--size)
          break;
        ++buffer;
      }
    }
  }
}