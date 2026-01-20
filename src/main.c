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
#include "titlescreen.scene.h"
#include "hero_home_2f.h"
#include "unity.h"

void window_onkeypress() {
  if (tilemap.tiles) {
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
  if (tilemap.tiles) {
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