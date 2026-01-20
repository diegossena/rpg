#ifndef TILEMAP_H
#define TILEMAP_H

#include "types.h"
#include "window.h"
#include "math.number.h"

#define TILE_SIZE 70
#define TILEMAP_VISIBLE_X ((f32)WINDOW_WIDTH / (f32)TILE_SIZE)
#define TILEMAP_VISIBLE_Y ((f32)WINDOW_HEIGHT / (f32)TILE_SIZE)
#define TILE_X_NDC ((f32)TILE_SIZE * WINDOW_NDC_X)
#define TILE_Y_NDC ((f32)TILE_SIZE * WINDOW_NDC_Y)
#define tile_id_by_coord(x, y) (x) + (y) * 16 + 1

#define tilemap_index(layer, tile_x, tile_y) (layer * area + tile_y * tilemap.width + tile_x)
#define tilemap_tile(layer, tile_x, tile_y) tilemap.tiles[tilemap_index(layer, tile_x, tile_y)]

typedef enum tile_flag_t {
  TILE_X_FLIP = 1 << 0,
  TILE_Y_FLIP = 1 << 1,
  TILE_FLAG_MAX = TILE_X_FLIP | TILE_Y_FLIP
} tile_flag_t;
typedef struct tile_t {
  u8 id;
  u8 flags; // tile_flag_t
} tile_t;
typedef enum layer_t {
  LAYER_0,
  LAYER_1,
  LAYER_2,
  LAYER_MAX
} layer_t;
typedef struct tilemap_t {
  tile_t* tiles; // [x][y][layer]
  u8 width;
  u8 height;
  // camera_movement
  vec2_t start_offset;
  vec2_t target_offset;
  f32 move_timer;
  f32 move_duration;
  bool moving;
  // player
  key_t player_direction;
  enum {
    PLAYER_STATE_STANDING_1,
    PLAYER_STATE_WALKING_1,
    PLAYER_STATE_STANDING_2,
    PLAYER_STATE_WALKING_2,
    PLAYER_STATE_MAX
  } moving_state;
  // camera
  vec2_t offset;
} tilemap_t;

void tilemap_load();
void tilemap_unload();
void tilemap_onkeypress();
void tilemap_draw();
void tilemap_set_player(f32 x, f32 y);
void tilemap_moveto(f32 x, f32 y);

void tile_draw(
  f32 x0, f32 y0, f32 x1, f32 y1,
  u8 tile_x, u8 tile_y,
  u8 flags
);
void text_draw(const char* text, f32 x0, f32 y0, f32 size);
f32 text_width(u64 length, f32 size);


#endif