#include "time.h"
#ifdef PLATFORM_WINDOWS

#include <windows.h>

f32 _time_clock_frequency;

void time_startup() {
  LARGE_INTEGER frequency;
  QueryPerformanceFrequency(&frequency);
  _time_clock_frequency = frequency.QuadPart;
}

f64 time_absolute() {
  LARGE_INTEGER count;
  QueryPerformanceCounter(&count);
  return (f64)count.QuadPart / _time_clock_frequency;
}

#endif