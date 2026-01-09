#include "string.h"

// vsnprintf
#include <stdio.h>

u64 string_length(const char* this) {
  const char* ptr = this;
  while (*ptr != '\0') ++ptr;
  return ptr - this;
}
u64 string_nlength(const char* this, u64 count) {
  const char* ptr = this;
  while (count-- && *ptr != '\0') ++ptr;
  return ptr - this;
}
bool string_equal(const char* this, const char* cstr) {
  while (*this != '\0') {
    if (*this++ != *cstr++)
      return false;
  }
  return true;
}
bool string_startswith(const char* this, const char* neddle) {
  while (*neddle != '\0') {
    if (*this++ != *neddle++)
      return false;
  }
  return true;
}
i32 string_format_va(char* this, u64 size, const char* format, va_list args) {
  return vsnprintf(this, size, format, args);
}
i32 string_format(char* target, u64 size, const char* format, ...) {
  va_list argv;
  va_start(argv, format);
  i32 length = string_format_va(target, size, format, argv);
  va_end(argv);
  return length;
}
i64 string_i64(const char* this) {
  if (*this == '\0')
    return 0;
  bool neg = false;
  if (*this == '-') {
    neg = true;
    ++this;
  }
  i64 number = string_u64(this);
  return neg ? -number : number;
}
u64 string_u64(const char* this) {
  u64 number = 0;
  while (IS_DIGIT(*this))
    number = number * 10 + *this++ - '0';
  return number;
}
char* string_replace(const char* this, char* target, const char* pattern, const char* replacement) {
  u64 pattern_pass = string_length(pattern);

  char copy[TEXT_SIZE + 1] = { '\0' };

  const char* replacement_p;
  char
    * target_p = target,
    * copy_p = copy;

  while (*this)
    *copy_p++ = *this++;
  copy_p = copy;
  while (*copy_p) {
    if (string_equal(pattern, copy_p)) {
      replacement_p = replacement;
      while (*replacement_p != '\0')
        *target_p++ = *replacement_p++;
      copy_p += pattern_pass;
    } else {
      *target_p++ = *copy_p++;
    }
  }
  return target;
}