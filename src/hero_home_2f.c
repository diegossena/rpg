#include "hero_home_2f.h"

void hero_home_2f() {
  tilemap_load();
  const u64 width = 11;
  const u64 height = 9;
  const u64 area = width * height;
  tilemap.width = width;
  tilemap.height = height;
  tilemap.tiles = memory_alloc0(LAYER_MAX * area * sizeof(tile_t));
  for (u8 x = 0; x < width; x++) {
    tilemap_tile(LAYER_0, x, 0).id = tile_id_by_coord(12, 1);
    tilemap_tile(LAYER_0, x, 1).id = tile_id_by_coord(13, 1);
    for (u8 y = 2; y < height; y++) {
      tilemap_tile(LAYER_0, x, y).id = tile_id_by_coord(y == 2 || x == 0 ? 14 : 15, 1);
    }
  }
  // board
  tilemap_tile(LAYER_2, 10, 0).id = tile_id_by_coord(12, 2);
  tilemap_tile(LAYER_2, 10, 1).id = tile_id_by_coord(13, 2);
  // table
  tilemap_tile(LAYER_1, 0, 1) = (tile_t) { tile_id_by_coord(2, 2), 1 };
  tilemap_tile(LAYER_1, 1, 1).id = tile_id_by_coord(2, 2);
  tilemap_tile(LAYER_1, 0, 2) = (tile_t) { tile_id_by_coord(3, 2), 1 };
  tilemap_tile(LAYER_1, 1, 2).id = tile_id_by_coord(3, 2);
  // computer
  tilemap_tile(LAYER_2, 0, 0).id = tile_id_by_coord(0, 2);
  tilemap_tile(LAYER_2, 0, 1).id = tile_id_by_coord(1, 2);
  // counter
  tilemap_tile(LAYER_1, 2, 1).id = tile_id_by_coord(4, 2);
  tilemap_tile(LAYER_1, 2, 2).id = tile_id_by_coord(5, 2);
  // bookshelf
  tilemap_tile(LAYER_1, 3, 0).id = tile_id_by_coord(6, 2);
  tilemap_tile(LAYER_1, 4, 0).id = tile_id_by_coord(7, 2);
  tilemap_tile(LAYER_1, 3, 1).id = tile_id_by_coord(8, 2);
  tilemap_tile(LAYER_1, 4, 1).id = tile_id_by_coord(9, 2);
  tilemap_tile(LAYER_1, 3, 2).id = tile_id_by_coord(10, 2);
  tilemap_tile(LAYER_1, 4, 2).id = tile_id_by_coord(11, 2);
  // stair carpet
  tilemap_tile(LAYER_1, 9, 2).id = tile_id_by_coord(14, 2);
  tilemap_tile(LAYER_1, 9, 3).id = tile_id_by_coord(15, 2);
  // stair
  tilemap_tile(LAYER_1, 7, 1).id = tile_id_by_coord(0, 3);
  tilemap_tile(LAYER_1, 7, 2).id = tile_id_by_coord(1, 3);
  tilemap_tile(LAYER_1, 8, 2).id = tile_id_by_coord(2, 3);
  tilemap_tile(LAYER_1, 7, 3).id = tile_id_by_coord(3, 3);
  tilemap_tile(LAYER_1, 8, 3).id = tile_id_by_coord(4, 3);
  tilemap_tile(LAYER_0, 7, 3).id = tile_id_by_coord(14, 1);
  tilemap_tile(LAYER_0, 8, 3).id = tile_id_by_coord(14, 1);
  // bed
  tilemap_tile(LAYER_1, 0, 4).id = tile_id_by_coord(5, 3);
  tilemap_tile(LAYER_1, 1, 4).id = tile_id_by_coord(6, 3);
  tilemap_tile(LAYER_1, 2, 4).id = tile_id_by_coord(7, 3);
  tilemap_tile(LAYER_1, 0, 5).id = tile_id_by_coord(8, 3);
  tilemap_tile(LAYER_1, 1, 5).id = tile_id_by_coord(9, 3);
  tilemap_tile(LAYER_1, 2, 5).id = tile_id_by_coord(10, 3);
  tilemap_tile(LAYER_1, 0, 6).id = tile_id_by_coord(11, 3);
  tilemap_tile(LAYER_1, 1, 6).id = tile_id_by_coord(12, 3);
  tilemap_tile(LAYER_1, 2, 6).id = tile_id_by_coord(13, 3);
  // carpet
  tilemap_tile(LAYER_1, 3, 4).id = tile_id_by_coord(14, 3);
  for (u8 x = 4; x <= 6; x++) {
    tilemap_tile(LAYER_1, x, 4).id = tile_id_by_coord(15, 3);
  }
  tilemap_tile(LAYER_1, 7, 4) = (tile_t) { tile_id_by_coord(14, 3), 1 };
  for (u8 y = 5; y <= 6; y++) {
    tilemap_tile(LAYER_1, 3, y).id = tile_id_by_coord(0, 4);
    for (u8 x = 4; x <= 6; x++) {
      tilemap_tile(LAYER_1, x, y).id = tile_id_by_coord(1, 4);
    }
    tilemap_tile(LAYER_1, 7, y) = (tile_t) { tile_id_by_coord(0, 4), 1 };
  }
  tilemap_tile(LAYER_1, 3, 4).id = tile_id_by_coord(14, 3);
  for (u8 x = 4; x <= 6; x++) {
    tilemap_tile(LAYER_1, x, 4).id = tile_id_by_coord(15, 3);
  }
  tilemap_tile(LAYER_1, 3, 7) = (tile_t) { tile_id_by_coord(14, 3), 2 };
  for (u8 x = 4; x <= 6; x++) {
    tilemap_tile(LAYER_1, x, 7) = (tile_t) { tile_id_by_coord(15, 3), 2 };
  }
  tilemap_tile(LAYER_1, 7, 7) = (tile_t) { tile_id_by_coord(14, 3), 3 };
  // tv
  tilemap_tile(LAYER_2, 5, 3).id = tile_id_by_coord(2, 4);
  tilemap_tile(LAYER_2, 5, 4).id = tile_id_by_coord(3, 4);
  tilemap_tile(LAYER_2, 5, 5).id = tile_id_by_coord(4, 4);
  tilemap_tile(LAYER_2, 5, 6).id = tile_id_by_coord(5, 4);

  tilemap_set_player(0, 0);
}