#define ATLAS_WIDTH 256
#define ATLAS_HEIGHT 256
#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 800
#define ATLAS_TILE_SIZE 8

#include "unity.h"

void window_onkeypress() {
  if (tilemap.loaded) {
    tilemap_onkeypress();
  }
}
void window_onkeydown(key_t key) {
  if (titlescreen) {
    titlescreen_onkeydown(key);
  }
}
void window_onrender() {
  if (titlescreen) {
    titlescreen_render();
  }
  if (tilemap.loaded) {
    tilemap_draw();
  }
  if (transition.state) {
    transition_render();
  }
}


i32 main(i32 argc, char** argv) {
  window_startup("Pokemon", "share/atlas.bin");
  titlescreen_load();
  window_run();
  return 0;
}