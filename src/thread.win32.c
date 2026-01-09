#include "thread.h"
#ifdef PLATFORM_WINDOWS
#include <windows.h>

inline thread_t* thread_new(function_t handle, void* context) {
  return CreateThread(
    0,                              // default security attributes
    0,                              // use default stack size  
    (LPTHREAD_START_ROUTINE)handle, // thread function
    context,                        // argument to thread function 
    0,                              // use default creation flags 
    0                               // thread_id
  );
}
inline void thread_free(thread_t* this) { CloseHandle(this); }
inline void thread_wait(thread_t* this) { WaitForSingleObject((HANDLE)this, INFINITE); }

#endif