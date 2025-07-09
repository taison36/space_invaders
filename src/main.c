#include "defs.h"
#include "graphics/graphics.h"
#include "events.h"
#include "game.h"

bool init() {
    bool success = true;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("ERROR: could not initialize SDL, SDL_INIT %s", SDL_GetError());
        success= false;
    }

    if (!graphics_init()) {
        printf("ERROR: could not initialize GRAPHICS, graphics_init%s", SDL_GetError());
        success= false;
    }

    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        printf("ERROR: could not initialize IMG_INIT%s", IMG_GetError());
        success= false;
    }

    if (!game_init()) {
        printf("ERROR: could not initialize game_init%s", IMG_GetError());
        success= false;
    }


    return success;
}

void close() {
    graphics_close();
    IMG_Quit();
    SDL_Quit();
}

int main(int args, char** argv) {

    if (!init()) {
        printf("ERROR: couldn't init graphics");
        exit(1);
    }


    bool running = true;

    while (running) {

        if (!event_loop()) {
            running = false;
        }

        game_core();

        graphics_render();

        SDL_Delay(16); // 60 FPS
    }
    close();
    return 0;
}

