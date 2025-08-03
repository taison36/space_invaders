#include "settings/defs.h"
#include "graphics/graphics.h"
#include "events/events.h"
#include "game/game.h"

u32 last_frame_time = 0;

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

    last_frame_time = SDL_GetTicks();
    bool running = true;
    while (running) {
        const u32 current_time = SDL_GetTicks();
        const u32 delta_time = current_time - last_frame_time;
        last_frame_time = current_time;

        if (!event_loop()) {
            running = false;
        }

        if (!game_update(delta_time)) {
            close();
            exit(1);
        };

        SDL_Delay(8);
        graphics_render(delta_time);
    }
    close();
    return 0;
}
