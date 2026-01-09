#ifndef MEMORY_H
#define MEMORY_H

#include "types.h"
#include "error.h"
#include "math.h"

void memory_fill(void* block, u8 value, u64 size);
void* memory_copy(void* dest, const void* src, u64 size);
inline void* memory_alloc(u64 size);
inline void* memory_alloc0(u64 size);
inline void* memory_realloc(void* this, u64 size);
inline void* memory_realloc0(void* this, u64 size);
inline void memory_free(void* this);

#endif