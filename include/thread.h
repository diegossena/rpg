#ifndef THREAD_H
#define THREAD_H

#include "types.h"

typedef void thread_t;

inline thread_t* thread_new(function_t handle, void* context);
inline void thread_free(thread_t* this);
inline void thread_wait(thread_t* this);

#endif