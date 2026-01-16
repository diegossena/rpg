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

