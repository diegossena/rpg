#include "tilemap.h"

tilemap_t tilemap = { .player_direction = KEY_DOWN };

void tilemap_load() {
  window_bg_color = (rgba_t) { 0.f, 0.f, 0.f, 1.f };
  const u16 tilemap_rendered_x = math_ceil(TILEMAP_VISIBLE_X) + 1;
  const u16 tilemap_rendered_y = math_ceil(TILEMAP_VISIBLE_Y) + 1;
  const u8 rendered_tiles = tilemap_rendered_x * tilemap_rendered_y * LAYER_MAX;
  window_reserve(
    vertices_capacity + (rendered_tiles + 1) * 4,
    indexes_capacity + (rendered_tiles + 1) * 6
  );
  tilemap.loaded = true;
}
void tilemap_moveto(f32 x, f32 y) {
  tilemap.move_timer = 0;
  tilemap.move_duration = .5f;
  tilemap.start_offset = tilemap.offset;
  tilemap.target_offset.x = x;
  tilemap.target_offset.y = y;
  tilemap.moving = true;
}
void tilemap_onkeypress() {
  if (tilemap.moving == false) {
    if (keyboard_pressed(KEY_UP)) {
      tilemap.player_direction = KEY_UP;
      if (tilemap.offset.y > 0) {
        tilemap_moveto(tilemap.offset.x, tilemap.offset.y - 1.f);
      }
    } else if (keyboard_pressed(KEY_DOWN)) {
      tilemap.player_direction = KEY_DOWN;
      if (tilemap.offset.y < tilemap.height) {
        tilemap_moveto(tilemap.offset.x, tilemap.offset.y + 1.f);
      }
    }
    if (keyboard_pressed(KEY_LEFT)) {
      tilemap.player_direction = KEY_LEFT;
      if (tilemap.offset.x > 0) {
        tilemap_moveto(tilemap.offset.x - 1.f, tilemap.offset.y);
      }
    } else if (keyboard_pressed(KEY_RIGHT)) {
      tilemap.player_direction = KEY_RIGHT;
      if (tilemap.offset.x < tilemap.width) {
        tilemap_moveto(tilemap.offset.x + 1.f, tilemap.offset.y);
      }
    }
  }
}
void tilemap_import(const block_t* tiles, u8 width, u8 height) {
  const u16 area = width * height;
  const u64 capacity = area * sizeof(block_t) * LAYER_MAX;
  void* block = 0;
  if (tilemap.area != 0) {
    if (tilemap.area != area) {
      block = memory_realloc(tilemap.chunks, capacity);
    }
  } else {
    block = memory_alloc(capacity);
  }
  if (!block) {
    console_cwrite("Error: tilemap_import memory_alloc ERR_NOT_ENOUGH_MEMORY");
  }
  tilemap.chunks = block;
  memory_copy(tilemap.chunks, tiles, capacity);
  tilemap.width = width;
  tilemap.height = height;
  tilemap.area = area;
}
void tilemap_set_player(f32 x, f32 y) {
  tilemap.offset.x = x - TILEMAP_VISIBLE_X / 2 + .5f;
  tilemap.offset.y = y - TILEMAP_VISIBLE_Y / 2 + .5f;
  console_fwrite("tilemap_set_player %f %f %f %f\n",
    x, y,
    tilemap.offset.x, tilemap.offset.y
  );
}
void tilemap_unload() {
  const u16 tilemap_rendered_x = math_ceil(TILEMAP_VISIBLE_X) + 1;
  const u16 tilemap_rendered_y = math_ceil(TILEMAP_VISIBLE_Y) + 1;
  const u8 rendered_tiles = tilemap_rendered_x * tilemap_rendered_y * LAYER_MAX;
  window_reserve(
    vertices_capacity - (rendered_tiles + 1) * 4,
    indexes_capacity - (rendered_tiles + 1) * 6
  );
  memory_free(tilemap.chunks);
  tilemap.loaded = false;
}
void tilemap_draw() {
  // moveto_update
  if (tilemap.moving) {
    tilemap.move_timer += window_deltatime;
    f32 progress = tilemap.move_timer / tilemap.move_duration;
    if (progress > 1.f) {
      progress = 1.f;
      tilemap.moving = false;
    }
    tilemap.offset.x = (tilemap.target_offset.x - tilemap.start_offset.x) * progress + tilemap.start_offset.x;
    tilemap.offset.y = (tilemap.target_offset.y - tilemap.start_offset.y) * progress + tilemap.start_offset.y;
  }
  // draw
  const f32 tile_ndc_pixel_x = TILE_SIZE * WINDOW_NDC_X;
  const f32 tile_ndc_pixel_y = TILE_SIZE * WINDOW_NDC_Y;
  const u16 tilemap_rendered_x = math_ceil(TILEMAP_VISIBLE_X) + 1;
  const u16 tilemap_rendered_y = math_ceil(TILEMAP_VISIBLE_Y) + 1;
  const i16 start_x = (i16)math_floor(tilemap.offset.x);
  const i16 start_y = (i16)math_floor(tilemap.offset.y);
  const i16 end_x = start_x + tilemap_rendered_x;
  const i16 end_y = start_y + tilemap_rendered_y;
  const f32 start_x0 = -1.f - (tilemap.offset.x - start_x) * tile_ndc_pixel_x;
  const f32 start_y0 = 1.f + (tilemap.offset.y - start_y) * tile_ndc_pixel_y;
  for (u8 layer = 0; layer < LAYER_MAX; layer++) {
    f32 x0, y0, x1, y1;
#ifndef PLAYER_HIDDEN
    if (layer == 2) {
      // player_draw
      x0 = -tile_ndc_pixel_x / 2;
      y0 = tile_ndc_pixel_y / 2;
      x1 = -x0;
      y1 = -y0;
      window_rect_fill(
        x0, y0, x1, y1,
        1, 0, 0, 1
      );
    }
#endif
    x0 = start_x0;
    for (i16 x = start_x; x < end_x; x++) {
      x1 = x0 + tile_ndc_pixel_x;
      y0 = start_y0;
      for (i16 y = start_y; y < end_y; y++) {
        y1 = y0 - tile_ndc_pixel_y;
        // chunk_draw
        block_t* block = (x >= 0 && x < tilemap.width) && (y >= 0 && y < tilemap.height)
          ? &tilemap_tile(layer, x, y)
          : 0;
        if (block != 0) {
          u8 tile_x;
          u8 tile_y;
          // top_left
          if (block->top_left.id) {
            tile_x = (block->top_left.id - 1) % 10;
            tile_y = math_ceil((f32)block->top_left.id / 10.f) - 1.f;
            tile_draw(
              x0,
              y0,
              x1 - tile_ndc_pixel_x / 2,
              y1 + tile_ndc_pixel_y / 2,
              tile_x, tile_y,
              block->top_left.flags
            );
          }
          // top_right
          if (block->top_right.id) {
            tile_x = (block->top_right.id - 1) % 10;
            tile_y = math_ceil((f32)block->top_right.id / 10.f) - 1.f;
            tile_draw(
              x0 + tile_ndc_pixel_x / 2,
              y0,
              x1,
              y1 + tile_ndc_pixel_y / 2,
              tile_x, tile_y,
              block->top_right.flags
            );
          }
          // bottom_left
          if (block->bottom_left.id) {
            tile_x = (block->bottom_left.id - 1) % 10;
            tile_y = math_ceil((f32)block->bottom_left.id / 10.f) - 1.f;
            tile_draw(
              x0,
              y0 - tile_ndc_pixel_y / 2,
              x1 - tile_ndc_pixel_x / 2,
              y1,
              tile_x, tile_y,
              block->bottom_left.flags
            );
          }
          // bottom_right
          if (block->bottom_right.id) {
            tile_x = (block->bottom_right.id - 1) % 10;
            tile_y = math_ceil((f32)block->bottom_right.id / 10.f) - 1.f;
            tile_draw(
              x0 + tile_ndc_pixel_x / 2,
              y0 - tile_ndc_pixel_y / 2,
              x1,
              y1,
              tile_x, tile_y,
              block->bottom_right.flags
            );
          }
        }
        y0 = y1;
      }
      x0 = x1;
    }
  }
}