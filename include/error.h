#ifndef ERROR_H
#define ERROR_H

#include "types.h"
#include "console.h"

typedef enum error_t {
  ERR_MIN = MIN_I16,
  ERR_UNKNOWN = -1,
  // https://learn.microsoft.com/en-us/windows/win32/debug/system-error-codes--0-499-
  ERR_SUCCESS = 0,
  ERR_INVALID_FUNCTION = 1,
  ERR_FILE_NOT_FOUND = 2,
  ERR_PATH_NOT_FOUND = 3,
  ERR_TOO_MANY_OPEN_FILES = 4,
  ERR_ACCESS_DENIED = 5,
  ERR_INVALID_HANDLE = 6,
  ERR_ARENA_TRASHED = 7,
  ERR_NOT_ENOUGH_MEMORY = 8,
  ERR_INVALID_BLOCK = 9,
  ERR_BAD_ENVIRONMENT = 10,
  ERR_BAD_FORMAT = 11,
  ERR_NETNAME_DELETED = 64,
  ERR_SEM_TIMEOUT = 121,
  ERR_INSUFFICIENT_BUFFER = 122,
  ERR_WAIT_TIMEOUT = 258,
  // https://learn.microsoft.com/en-us/windows/win32/debug/system-error-codes--500-999-
  ERR_PAGE_FAULT_TRANSITION = 0x2ec,
  ERR_DEVICE_ENUMERATION_ERROR = 0x288,
  // https://learn.microsoft.com/en-us/windows/win32/debug/system-error-codes--1000-1299-
  ERR_NOT_FOUND = 1168,
} error_t;

void error(error_t code, const char* message, ...);
const char* error_cstr(error_t code);

#endif