#include "hero_home_2f.h"

void hero_home_2f() {
  tilemap_load();
  const u64 width = 11;
  const u64 height = 9;
  const u64 size = LAYER_MAX * width * height;
  tilemap.width = width;
  tilemap.height = height;
  tilemap.tiles = memory_alloc0(size * sizeof(tile_t));
  tilemap_set_player(0, 0);
}