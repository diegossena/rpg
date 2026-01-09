#include "memory.h"


void memory_fill(void* target, u8 value, u64 size) {
  while (size--)
    *(u8*)target++ = value;
}

void* memory_copy(void* target, const void* src, u64 size) {
  while (size--)
    *(u8*)target++ = *(u8*)src++;
  return target;
}