#ifndef TILEMAP_H
#define TILEMAP_H

#include "types.h"
#include "window.h"

#define CHUNK_SIZE 16
#define TILE_SIZE 60
#define TILEMAP_VISIBLE_X ((f32)WINDOW_WIDTH / (f32)TILE_SIZE)
#define TILEMAP_VISIBLE_Y ((f32)WINDOW_HEIGHT / (f32)TILE_SIZE)

#define tilemap_index(layer, tile_x, tile_y) (layer * tilemap.area + tile_y * tilemap.width + tile_x)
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
typedef enum chunk_position_t {
  CHUNK_TOP_LEFT,
  CHUNK_TOP,
  CHUNK_TOP_RIGHT,
  CHUNK_LEFT,
  CHUNK_CENTER,
  CHUNK_RIGHT,
  CHUNK_BOTTOM_LEFT,
  CHUNK_BOTTOM,
  CHUNK_BOTTOM_RIGHT,
  // MAX
  CHUNK_MAX
} chunk_position_t;
typedef enum layer_t {
  LAYER_0,
  LAYER_1,
  LAYER_2,
  LAYER_MAX
} layer_t;
typedef tile_t block_t[4];
typedef block_t chunk_t[CHUNK_SIZE][CHUNK_SIZE][LAYER_MAX]; // [x][y][layer]
typedef struct tilemap_t {
  bool loaded;
  u8 layers;
  u8 width;
  u8 height;
  u16 area;
  chunk_t chunks[CHUNK_MAX];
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
void tilemap_import(const block_t* tiles, u8 width, u8 height);


#endif