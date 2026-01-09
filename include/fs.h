#ifndef FS_H
#define FS_H

#include "types.h"
#include "error.h"

// FILE, fopen, fclose, fseek, fclose, ftell
#include <stdio.h>

typedef FILE file_t;

inline file_t* fs_open(const char* path, const char* mode);
inline void fs_close(file_t* this);
inline u64 fs_read(file_t* this, u8* buffer, u64 size);

i32 fs_size(file_t* this);

#endif