#define ATLAS_WIDTH 256
#define ATLAS_HEIGHT 256
#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 800
#define ATLAS_TILE_SIZE 8

#include "unity.h"

u8 cursor_position = 0;
u8 cursor_tile = 0;
u8 cursor_layer = 0;
u8 cursor_flags = 0;

void window_onkeypress() {
  if (tilemap.loaded) {
    tilemap_onkeypress();
  }
}
void window_onkeydown(key_t key) {
  switch (key) {
    case KEY_R:
      cursor_flags = (cursor_flags + 1) % TILE_FLAG_MAX;
      break;
    case KEY_ENTER:
      break;
    case KEY_ADD:
      ++cursor_tile;
      console_fwrite("tile_id %u\n", cursor_tile);
      break;
    case KEY_SUBTRACT:
      --cursor_tile;
      console_fwrite("tile_id %u\n", cursor_tile);
      break;
    case KEY_PAGEUP:
      if (cursor_layer > 0) {
        --cursor_layer;
        console_fwrite("layer %u\n", cursor_layer);
      }
      break;
    case KEY_PAGEDOWN:
      if (cursor_layer < LAYER_MAX) {
        ++cursor_layer;
        console_fwrite("layer %u\n", cursor_layer);
      }
      break;
    default:
  }
}
void window_onrender() {
  if (tilemap.loaded) {
    tilemap_draw();
  }
  // cursor_draw
  const f32 tile_ndc_pixel_x = TILE_SIZE * WINDOW_NDC_X;
  const f32 tile_ndc_pixel_y = TILE_SIZE * WINDOW_NDC_Y;
  f32 x0 = -tile_ndc_pixel_x / 2;
  f32 y0 = tile_ndc_pixel_y / 2;
  f32 x1 = -x0;
  f32 y1 = -y0;
  u8 tile_x = (cursor_tile - 1) % 10;
  u8 tile_y = math_ceil((f32)cursor_tile / 10.f) - 1.f;
  i16 player = 0;
  tile_draw(
    x0,
    y0,
    x1 - tile_ndc_pixel_x / 2,
    y1 + tile_ndc_pixel_y / 2,
    tile_x, tile_y,
    cursor_flags
  );
  console_fwrite(
    "tile %f %f\n",
    tilemap.offset.x + TILEMAP_VISIBLE_X / 2 + .5f - 1,
    tilemap.offset.y + TILEMAP_VISIBLE_Y / 2 + .5f - 1
  );
}


i32 main(i32 argc, char** argv) {
  console_fwrite("TILEMAP_VISIBLE_X %f\n", TILEMAP_VISIBLE_X);
  console_fwrite("TILEMAP_VISIBLE_Y %f\n", TILEMAP_VISIBLE_Y);
  return 0;
  window_startup("RPG", "share/atlas.bin");
  tilemap_load();
  window_run();
  return 0;
}