#include "settings/defs.h"
#include "graphics/graphics.h"
#include "events/events.h"
#include "game/game.h"

const int TARGET_FPS = 60;
const int FRAME_DELAY = 1000 / TARGET_FPS;

bool init() {
    bool success = true;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("ERROR: could not initialize SDL, SDL_INIT %s \n", SDL_GetError());
        success= false;
    }

    if (!graphics_init()) {
        printf("ERROR: could not initialize GRAPHICS, graphics_init%s \n", SDL_GetError());
        success= false;
    }

    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        printf("ERROR: could not initialize IMG_INIT%s \n", IMG_GetError());
        success= false;
    }

    if (!game_init()) {
        printf("ERROR: could not initialize game_init%s \n", IMG_GetError());
        success= false;
    }


    return success;
}

void close() {
    game_close();
    graphics_close();
    IMG_Quit();
    SDL_Quit();
}

int main(int args, char** argv) {

    if (!init()) {
        printf("ERROR: couldn't init graphics\n");
        exit(1);
    }


    bool running = true;
    while (running) {

        const u32 frame_start = SDL_GetTicks();

        if (!event_loop()) {
            running = false;
        }

        if (!game_update()) {
            running = false;
        };

        graphics_render();


        const u32 frame_time = SDL_GetTicks() - frame_start;

        if (frame_time < FRAME_DELAY) {
            SDL_Delay(FRAME_DELAY - frame_time);
        }
    }
    close();
    return 0;
}
