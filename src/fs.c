#include "fs.h"

/**
 * @param mode 'r' | 'w' | 'rw' | 'rb'
 */
inline file_t* fs_open(const char* path, const char* mode) { return fopen(path, mode); }
inline void fs_close(file_t* this) { fclose(this); }
inline u64 fs_read(file_t* this, u8* buffer, u64 size) { return fread(buffer, sizeof(u8), size, this); }

i32 fs_size(file_t* this) {
  i32 code;
  code = fseek(this, 0, SEEK_END);
  if (code != ERR_SUCCESS)
    goto onerror;
  i32 file_size = ftell(this);
  if (file_size == -1)
    goto onerror;
  code = fseek(this, 0, SEEK_SET);
  if (code != ERR_SUCCESS)
    goto onerror;
  return file_size;
onerror:
  fclose(this);
  return 0;
}