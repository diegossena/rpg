#define ATLAS_WIDTH 256
#define ATLAS_HEIGHT 256
#define ATLAS_TILE_SIZE 16
#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 800

#include "types.h"
#include "window.h"
#include "keyboard.h"
#include "console.h"
#include "memory.h"
#include "tilemap.h"
#include "hero_home_2f.h"
#include "unity.h"

u8 cursor_position = 0;
u8 cursor_tile = 0;
u8 cursor_layer = 0;
u8 cursor_flags = 0;

void window_onkeypress() {}
void window_onkeydown(key_t key) {
  const u64 area = tilemap.width * tilemap.height;
  switch (key) {
    case KEY_UP:
      tilemap.offset.y -= 1.f;
      console_fwrite("offset[%d, %d] [%f, %f]\n",
        (i16)(tilemap.offset.x + TILEMAP_VISIBLE_X / 2 - .5f),
        (i16)(tilemap.offset.y + TILEMAP_VISIBLE_Y / 2 - .5f),
        tilemap.offset.x + TILEMAP_VISIBLE_X / 2 - .5f,
        tilemap.offset.y + TILEMAP_VISIBLE_Y / 2 - .5f
      );
      break;
    case KEY_DOWN:
      tilemap.offset.y += 1.f;
      console_fwrite("offset[%d, %d] [%f, %f]\n",
        (i16)(tilemap.offset.x + TILEMAP_VISIBLE_X / 2 - .5f),
        (i16)(tilemap.offset.y + TILEMAP_VISIBLE_Y / 2 - .5f),
        tilemap.offset.x + TILEMAP_VISIBLE_X / 2 - .5f,
        tilemap.offset.y + TILEMAP_VISIBLE_Y / 2 - .5f
      );
      break;
    case KEY_LEFT:
      tilemap.offset.x -= 1.f;
      console_fwrite("offset[%d, %d] [%f, %f]\n",
        (i16)(tilemap.offset.x + TILEMAP_VISIBLE_X / 2 - .5f),
        (i16)(tilemap.offset.y + TILEMAP_VISIBLE_Y / 2 - .5f),
        tilemap.offset.x + TILEMAP_VISIBLE_X / 2 - .5f,
        tilemap.offset.y + TILEMAP_VISIBLE_Y / 2 - .5f
      );
      break;
    case KEY_RIGHT:
      tilemap.offset.x += 1.f;
      console_fwrite("offset[%d, %d] [%f, %f]\n",
        (i16)(tilemap.offset.x + TILEMAP_VISIBLE_X / 2 - .5f),
        (i16)(tilemap.offset.y + TILEMAP_VISIBLE_Y / 2 - .5f),
        tilemap.offset.x + TILEMAP_VISIBLE_X / 2 - .5f,
        tilemap.offset.y + TILEMAP_VISIBLE_Y / 2 - .5f
      );
      break;
    case KEY_R:
      cursor_flags = (cursor_flags + 1) % (TILE_FLAG_MAX + 1);
      console_fwrite("flags %d\n", cursor_flags);
      break;
    case KEY_ENTER: {
      i16 x = tilemap.offset.x + TILEMAP_VISIBLE_X / 2 - .5f;
      i16 y = tilemap.offset.y + TILEMAP_VISIBLE_Y / 2 - .5f;
      if (x >= 0 && x < tilemap.width && y >= 0 && y < tilemap.height) {
        console_fwrite("Enter %d %d\n", x, y);
        tilemap.tiles[cursor_layer * area + y * tilemap.width + x] = (tile_t) { cursor_tile, cursor_flags };
      }
      break;
    }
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
  if (tilemap.tiles) {
    tilemap_draw();
  }
  // cursor_draw
  f32 x0 = -TILE_X_NDC / 2;
  f32 y0 = TILE_Y_NDC / 2;
  u8 tile_x = (cursor_tile - 1) % (ATLAS_WIDTH / ATLAS_TILE_SIZE);
  u8 tile_y = math_ceil((f32)cursor_tile / (f32)(ATLAS_HEIGHT / ATLAS_TILE_SIZE)) - 1.f;
  tile_draw(
    x0, y0, x0 + TILE_X_NDC, y0 - TILE_Y_NDC,
    tile_x, tile_y, cursor_flags
  );
}


i32 main(i32 argc, char** argv) {
  window_startup("RPG", "share/atlas.bin");
  hero_home_2f();
  window_run();
  return 0;
}