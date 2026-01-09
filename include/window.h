#ifndef WINDOW_H
#define WINDOW_H

#include "types.h"
#include "keyboard.h"
#include "thread.h"
#include "fs.h"
#include "assert.h"
#include "time.h"

#ifndef ATLAS_WIDTH
#error "ATLAS_WIDTH definition is required"
#endif
#ifndef ATLAS_HEIGHT
#error "ATLAS_HEIGHT definition is required"
#endif
#ifndef ATLAS_TILE_SIZE
#error "ATLAS_TILE_SIZE definition is required"
#endif
#ifndef WINDOW_WIDTH
#error "WINDOW_WIDTH definition is required"
#endif
#ifndef WINDOW_HEIGHT
#error "WINDOW_HEIGHT definition is required"
#endif
#define ATLAS_NDC_X (1.f / ATLAS_WIDTH)
#define ATLAS_NDC_Y (1.f / ATLAS_HEIGHT)
#define WINDOW_NDC_X (2.f / WINDOW_WIDTH)
#define WINDOW_NDC_Y (2.f / WINDOW_HEIGHT)

typedef struct vertex_t {
  f32 x, y; // position
  union {
    f32 texcoord[2];
    f32 color[4];
  };
} vertex_t;

f32 window_deltatime;
bool window_focus;
rgba_t window_bg_color;

u8 _keyboard_count;
u8 _keyboard_state[32];
u64 vertices_capacity;
vertex_t* _vertices_virtual;
u64 _vertices_length;
u64 indexes_capacity;
u32* _indexes_virtual;
u64 _indexes_length;

void window_startup(const char* title, const char* atlas_path);
inline void window_close();
void window_run();
void window_reserve(u64 vertices_size, u64 indexes_size);
void window_rect_draw(
  f32 x0, f32 y0, f32 x1, f32 y1,
  f32 u0, f32 v0, f32 u1, f32 v1
);
void window_rect_fill(
  f32 x0, f32 y0, f32 x1, f32 y1,
  f32 r, f32 g, f32 b, f32 a
);
void tile_draw(
  f32 x0, f32 y0, f32 x1, f32 y1,
  u8 tile_x, u8 tile_y,
  u8 flags
);
void text_draw(const char* text, f32 x0, f32 y0, f32 size);
f32 text_width(u64 length, f32 size);
/**
 * - Event Listener
 * - Externally-defined function
 * The `onkeypress` event occurs when the user presses a key on the keyboard.
 * It repeats while the user keeps the key depressed.
 */
extern void window_onkeypress();
/**
 * - Event Listener
 * - Externally-defined function
 * The `onkeydown` event occurs when the user presses a key on the keyboard.
 * It repeats if the key is kept pressed after a delay.
 */
extern void window_onkeydown(key_t key);
/**
 * - Event Listener
 * - Externally-defined function
 * The `onrender` event occurs when a draw is requested.
 */
extern void window_onrender();


#endif