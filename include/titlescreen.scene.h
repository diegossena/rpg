#ifndef TITLESCREEN_SCENE_H
#define TITLESCREEN_SCENE_H

#include "types.h"
#include "window.h"
#include "keyboard.h"
#include "tilemap.h"
#include "transition.scene.h"

extern bool titlescreen;

void titlescreen_load();
void titlescreen_unload();

void titlescreen_onkeydown(key_t key);
void titlescreen_render();

#endif