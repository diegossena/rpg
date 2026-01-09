#ifndef TRANSITION_H
#define TRANSITION_H

#include "types.h"
#include "window.h"


typedef enum transition_state_t {
  TRANSITION_EXITED,
  TRANSITION_EXITING,
  TRANSITION_ENTERED,
  TRANSITION_ENTERING,
} transition_state_t;

typedef struct transition_t {
  function_t unload, load;
  u8 state; // transition_state_t
  f32 timer;
} transition_t;

void transition_load(function_t unload, function_t load);
void transition_render();

extern transition_t transition;

#endif