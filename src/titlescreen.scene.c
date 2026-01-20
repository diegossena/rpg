#include "titlescreen.scene.h"

#define TITLESCREEN_VERTICES_USED 96
#define TITLESCREEN_INDEXES_USED 144

bool titlescreen = false;

void titlescreen_load() {
  titlescreen = true;
  // background
  window_bg_color = (rgba_t) {
    120.f / 255.f,
    168.f / 255.f,
    192.f / 255.f,
    1
  };
  window_reserve(
    vertices_capacity + TITLESCREEN_VERTICES_USED,
    indexes_capacity + TITLESCREEN_INDEXES_USED
  );
}
void titlescreen_unload() {
  titlescreen = false;
  window_reserve(
    vertices_capacity - TITLESCREEN_VERTICES_USED,
    indexes_capacity - TITLESCREEN_INDEXES_USED
  );
}
void titlescreen_onkeydown(key_t key) {
  switch (key) {
    case KEY_SPACE:
      transition_load(titlescreen_unload, hero_home_2f);
      break;
    default:
      return;
  }
}
void titlescreen_render() {
  const char game_text [] = "POKEMON";
  f32 size = 120.f;
  f32 width = text_width(sizeof(game_text) - 1, size);
  f32 x0 = -width / 2;
  f32 y0 = .8f;
  text_draw(game_text, x0, y0, size);
  size = 60.f;
  x0 = 0.f;
  y0 = -.4f;
  text_draw("PRESS SPACE", x0, y0, size);
  x0 += .12f;
  y0 -= size * WINDOW_NDC_Y;
  text_draw("TO START", x0, y0, size);
}