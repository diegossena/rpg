#include "window.h"

bool window_focus;
f32 window_deltatime;
rgba_t window_bg_color = { 0.f, 0.f, 0.f, 1.f };

u8 _keyboard_count;
u8 _keyboard_state[32];

u64 vertices_capacity;
vertex_t* _vertices_virtual;
u64 _vertices_length;
u64 indexes_capacity;
u32* _indexes_virtual;
u64 _indexes_length;

void window_rect_draw(
  f32 x0, f32 y0, f32 x1, f32 y1,
  f32 u0, f32 v0, f32 u1, f32 v1
) {
  // vertex
  u64 vertex_offset = _vertices_length;
  _vertices_virtual[_vertices_length++] = (vertex_t) { x0, y0, .texcoord = {u0, v0} };
  _vertices_virtual[_vertices_length++] = (vertex_t) { x1, y0, .texcoord = {u1, v0} };
  _vertices_virtual[_vertices_length++] = (vertex_t) { x1, y1, .texcoord = {u1, v1} };
  _vertices_virtual[_vertices_length++] = (vertex_t) { x0, y1, .texcoord = {u0, v1} };
  // indexes
  _indexes_virtual[_indexes_length++] = vertex_offset;
  _indexes_virtual[_indexes_length++] = vertex_offset + 1;
  _indexes_virtual[_indexes_length++] = vertex_offset + 2;
  _indexes_virtual[_indexes_length++] = vertex_offset;
  _indexes_virtual[_indexes_length++] = vertex_offset + 2;
  _indexes_virtual[_indexes_length++] = vertex_offset + 3;
}
void window_rect_fill(
  f32 x0, f32 y0, f32 x1, f32 y1,
  f32 r, f32 g, f32 b, f32 a
) {
  // vertex
  u32 vertex_offset = _vertices_length;
  _vertices_virtual[_vertices_length++] = (vertex_t) { x0, y0, .color = { r, g, b, a } };
  _vertices_virtual[_vertices_length++] = (vertex_t) { x1, y0, .color = { r, g, b, a } };
  _vertices_virtual[_vertices_length++] = (vertex_t) { x1, y1, .color = { r, g, b, a } };
  _vertices_virtual[_vertices_length++] = (vertex_t) { x0, y1, .color = { r, g, b, a } };
  // indexes
  _indexes_virtual[_indexes_length++] = vertex_offset;
  _indexes_virtual[_indexes_length++] = vertex_offset + 1;
  _indexes_virtual[_indexes_length++] = vertex_offset + 2;
  _indexes_virtual[_indexes_length++] = vertex_offset;
  _indexes_virtual[_indexes_length++] = vertex_offset + 2;
  _indexes_virtual[_indexes_length++] = vertex_offset + 3;
}
void tile_draw(
  f32 x0, f32 y0, f32 x1, f32 y1,
  u8 x, u8 y,
  u8 flags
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
      u8 tile_x = *text - 'A';
      const f32 x1 = x0 + WINDOW_NDC_X * size;
      // draw
      tile_draw(x0, y0, x1, y1, tile_x, 0, 0);
    }
    x0 += spacing;
    ++text;
  }
}