#include "memory.h"
#ifdef PLATFORM_WINDOWS
#define align(value, alignment) ((value + alignment - 1) & ~(alignment - 1))

#include <heapapi.h>

inline void* memory_alloc(u64 size) {
  return HeapAlloc(GetProcessHeap(), 0, align(size, MEMORY_ALLOCATION_ALIGNMENT));
}
inline void* memory_alloc0(u64 size) {
  return HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, align(size, MEMORY_ALLOCATION_ALIGNMENT));
}
inline void* memory_realloc(void* this, u64 size) { return HeapReAlloc(GetProcessHeap(), 0, this, align(size, MEMORY_ALLOCATION_ALIGNMENT)); }
inline void* memory_realloc0(void* this, u64 size) { return HeapReAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, this, align(size, MEMORY_ALLOCATION_ALIGNMENT)); }
inline void memory_free(void* this) { HeapFree(GetProcessHeap(), 0, this); }

#undef align
#endif