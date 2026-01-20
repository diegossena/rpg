#include "tilemap.h"

tilemap_t tilemap = { .player_direction = KEY_DOWN };

void tilemap_load() {
  window_bg_color = (rgba_t) { 0.f, 0.f, 0.f, 1.f };
  const u16 tilemap_rendered_x = math_ceil(TILEMAP_VISIBLE_X) + 1;
  const u16 tilemap_rendered_y = math_ceil(TILEMAP_VISIBLE_Y) + 1;
  const u8 rendered_tiles = LAYER_MAX * tilemap_rendered_x * tilemap_rendered_y;
  window_reserve(
    vertices_capacity + (rendered_tiles + 1) * 4,
    indexes_capacity + (rendered_tiles + 1) * 6
  );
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
void tilemap_set_player(f32 x, f32 y) {
  tilemap.offset.x = x - TILEMAP_VISIBLE_X / 2 + .5f;
  tilemap.offset.y = y - TILEMAP_VISIBLE_Y / 2 + .5f;
}
void tilemap_unload() {
  const u16 tilemap_rendered_x = math_ceil(TILEMAP_VISIBLE_X) + 1;
  const u16 tilemap_rendered_y = math_ceil(TILEMAP_VISIBLE_Y) + 1;
  const u8 rendered_tiles = tilemap_rendered_x * tilemap_rendered_y * LAYER_MAX;
  window_reserve(
    vertices_capacity - (rendered_tiles + 1) * 4,
    indexes_capacity - (rendered_tiles + 1) * 6
  );
  memory_free(tilemap.tiles);
  tilemap.tiles = 0;
}
void tilemap_draw() {
  // tilemap_moveto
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
  const u64 area = tilemap.width * tilemap.height;
  const u16 tilemap_rendered_x = math_ceil(TILEMAP_VISIBLE_X) + 1;
  const u16 tilemap_rendered_y = math_ceil(TILEMAP_VISIBLE_Y) + 1;
  const i16 start_x = (i16)math_floor(tilemap.offset.x);
  const i16 start_y = (i16)math_floor(tilemap.offset.y);
  const i16 end_x = start_x + tilemap_rendered_x;
  const i16 end_y = start_y + tilemap_rendered_y;
  const f32 start_x0 = -1.f - (tilemap.offset.x - start_x) * TILE_X_NDC;
  const f32 start_y0 = 1.f + (tilemap.offset.y - start_y) * TILE_Y_NDC;
  f32 x0, y0, x1, y1;
  for (u8 layer = 0; layer < LAYER_MAX; layer++) {
#ifndef PLAYER_HIDDEN
    // player_draw
    // if (layer == LAYER_2) {
    //   x0 = -TILE_X_NDC / 2;
    //   y0 = TILE_Y_NDC / 2;
    //   x1 = x0 + TILE_X_NDC;
    //   y1 = y0 - TILE_Y_NDC;
    //   window_rect_fill(
    //     x0, y0, x1, y1,
    //     1, 0, 0, 1
    //   );
    // }
#endif
    x0 = start_x0;
    for (i16 x = start_x; x < end_x; x++) {
      x1 = x0 + TILE_X_NDC;
      y0 = start_y0;
      for (i16 y = start_y; y < end_y; y++) {
        y1 = y0 - TILE_Y_NDC;
        // tile_draw
        if (x >= 0 && x < tilemap.width && y >= 0 && y < tilemap.height) {
          const tile_t tile = tilemap.tiles[layer * area + y * tilemap.width + x];
          if (tile.id != 0) {
            const u8 tile_x = (tile.id - 1) % (ATLAS_WIDTH / ATLAS_TILE_SIZE);
            const u8 tile_y = math_ceil((f32)tile.id / (f32)(ATLAS_HEIGHT / ATLAS_TILE_SIZE)) - 1.f;
            tile_draw(
              x0, y0, x1, y1,
              tile_x, tile_y,
              tile.flags
            );
          }
        }
        y0 = y1;
      }
      x0 = x1;
    }
  }
}

void tile_draw(
  f32 x0, f32 y0, f32 x1, f32 y1,
  u8 x, u8 y, u8 flags
) {
  const f32 atlas_ngc_per_px = (1.f / ATLAS_WIDTH) * ATLAS_TILE_SIZE;
  const f32 u0 = atlas_ngc_per_px * x;
  const f32 v0 = atlas_ngc_per_px * y;
  const f32 u1 = u0 + atlas_ngc_per_px;
  const f32 v1 = v0 + atlas_ngc_per_px;
  window_rect_draw(
    x0, y0, x1, y1,
    flags & TILE_X_FLIP ? u1 : u0,
    flags & TILE_Y_FLIP ? v1 : v0,
    flags & TILE_X_FLIP ? u0 : u1,
    flags & TILE_Y_FLIP ? v0 : v1
  );
}
f32 text_width(u64 length, f32 size) {
  const f32 tile_pixel = size / ATLAS_TILE_SIZE;
  const f32 spacing = (size - tile_pixel * 3) * WINDOW_NDC_X;
  return spacing * length;
}
void text_draw(const char* text, f32 x0, f32 y0, f32 size) {
  const f32 tile_pixel = size / ATLAS_TILE_SIZE;
  const f32 spacing = (size - tile_pixel * 3) * WINDOW_NDC_X;
  const f32 y1 = y0 - WINDOW_NDC_Y * size;
  x0 -= tile_pixel * WINDOW_NDC_X * 2;
  while (*text != '\0') {
    if (*text >= 'A' && *text <= 'Z') {
      u8 tile_id = *text - 'A' + 1;
      u8 tile_x = (tile_id - 1) % (ATLAS_WIDTH / ATLAS_TILE_SIZE);
      u8 tile_y = math_ceil((f32)tile_id / (f32)(ATLAS_HEIGHT / ATLAS_TILE_SIZE)) - 1.f;
      const f32 x1 = x0 + WINDOW_NDC_X * size;
      tile_draw(x0, y0, x1, y1, tile_x, tile_y, 0);
    }
    x0 += spacing;
    ++text;
  }
}