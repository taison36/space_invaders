//
// Created by Tykhon Korol on 06.07.25.
//

#ifndef INIT_H
#define INIT_H

#include "../settings/defs.h"

extern SDL_Window *g_window;
extern SDL_Renderer *g_renderer;


extern bool graphics_init();
extern void graphics_close();
extern void graphics_render(u32 delta_time);

#endif //INIT_H
