#ifndef STRING_H
#define STRING_H

#include "types.h"
#include "error.h"

// va_list, va_start, va_end
#include <stdarg.h>

#define TINY_SIZE 255
#define URL_SIZE 2048
#define TEXT_SIZE 65535

#define IS_DIGIT(x)  (((x) >= '0') && ((x) <= '9'))
#define IS_LOWER(x)  (((x) >= 'a') && ((x) <= 'z'))
#define IS_UPPER(x)  (((x) >= 'A') && ((x) <= 'Z'))
#define IS_HEX_ALPHA_LOWER(x) (((x) >= 'a') && ((x) <= 'f'))
#define IS_HEX_ALPHA_UPPER(x) (((x) >= 'A') && ((x) <= 'F'))

#define IS_URL_PUNCT(x) (((x) == '-') || ((x) == '.') || ((x) == '_') || ((x) == '~'))

#define IS_ALPHA(x)  (IS_DIGIT(x) || IS_LOWER(x) || IS_UPPER(x))

u64 string_length(const char* str);
i32 string_format_va(char* this, u64 size, const char* format, va_list va_list);
i32 string_format(char* this, u64 size, const char* format, ...);
bool string_equal(const char* this, const char* cstr);
bool string_startswith(const char* this, const char* needle);
char* string_replace(const char* this, char* target, const char* pattern, const char* replacement);

i64 string_i64(const char* this);
u64 string_u64(const char* this);

#endif