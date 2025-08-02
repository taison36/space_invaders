#include "events.h"

#include "../game/game.h"

enum KeyPressSurfaces
{
    KEY_PRESS_SURFACE_DEFAULT,
    KEY_PRESS_SURFACE_UP,
    KEY_PRESS_SURFACE_DOWN,
    KEY_PRESS_SURFACE_LEFT,
    KEY_PRESS_SURFACE_RIGHT,
    KEY_PRESS_SURFACE_TOTAL
};

bool event_loop() {
    SDL_Event event;

    while (SDL_PollEvent( &event ) != 0) {

        while  (event.type == SDL_QUIT) {
            return 0;
        }

        if (event.type == SDL_KEYDOWN){
            switch (event.key.keysym.sym) {
                case SDLK_q:
                    return 0;
                case SDLK_LEFT:
                    game_main_player_start_move_left();
                    break;
                case SDLK_RIGHT:
                    game_main_player_start_move_right();
                    break;
                case SDLK_SPACE:
                    game_player_shooting_start();
                    break;
                default:
                    break;
            }
        }else if (event.type == SDL_KEYUP) {
            switch (event.key.keysym.sym) {
                case SDLK_LEFT:
                    game_main_player_stop_move_left();
                    break;
                case SDLK_RIGHT:
                    game_main_player_stop_move_right();
                    break;
                case SDLK_SPACE:
                    game_player_shooting_stop();
                    break;
                default:
                    break;
            }
        }
    }

    return 1;
}