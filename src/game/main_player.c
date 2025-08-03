//
// Created by Tykhon Korol on 12.07.25.
//

#include "main_player.h"

#define MAIN_PLAYER_ACCELERATION  2000

typedef enum MAIN_PLAYER_STATE {
    MOVING_LEFT,
    MOVING_RIGHT,
    STAY
} MAIN_PLAYER_STATE;

typedef struct Main_player {
    Coordinates coordinates;
} Main_player;

Main_player *main_player = NULL;

u32 movement_last_frame_time_left = 0;
u32 movement_last_frame_time_right = 0;
MAIN_PLAYER_STATE current_state = STAY;
f64 speed = 750;

void main_player_perform_moving_left();
void main_player_perform_moving_right();

bool main_player_init() {

    main_player = malloc(sizeof(Main_player));
    if (main_player == NULL) {
        fprintf(stderr, "ERROR: could not do malloc on player");
        return false;
    }
    main_player->coordinates.x = (WINDOW_WIDTH / 2) - MAIN_PLAYER_WIDTH;
    main_player->coordinates.y = WINDOW_HEIGHT - WINDOW_HEIGHT / 4;
    return true;
}

void main_player_loop() {
    switch (current_state) {
        case MOVING_LEFT:
            main_player_perform_moving_left();
            break;
        case MOVING_RIGHT:
            main_player_perform_moving_right();
            break;
        case STAY:
            break;
    }
}

void main_player_perform_moving_left() {
    const u32 current_time = SDL_GetTicks();
    //TODO Change it to milliseconds from seconds
    const f64 delta_time = (current_time - movement_last_frame_time_left) / 1000.0;
    movement_last_frame_time_left = current_time;

    printf("delta time player moving %f \n", delta_time);
    speed += delta_time * MAIN_PLAYER_ACCELERATION * 0.5f;
    const f64 distance = speed * delta_time;
    speed += delta_time * MAIN_PLAYER_ACCELERATION * 0.5f;

    main_player->coordinates.x -= distance;
    if (main_player->coordinates.x < 0) main_player->coordinates.x = 0;

    printf("Δt: %f, v: %.4f, d: %.4f \n", delta_time, distance, distance);
}


void main_player_start_move_left() {
    if (current_state != MOVING_LEFT) {
        current_state = MOVING_LEFT;
        movement_last_frame_time_left = SDL_GetTicks();
        speed = 750;
    }
}

void main_player_stop_move_left() {
    current_state = STAY;
}

void main_player_perform_moving_right() {
    const u32 current_time = SDL_GetTicks();
    const f64 delta_time = (current_time - movement_last_frame_time_right) / 1000.0;
    movement_last_frame_time_right = current_time;

    speed += delta_time * MAIN_PLAYER_ACCELERATION * 0.5f;
    const f64 distance = speed * delta_time;
    speed += delta_time * MAIN_PLAYER_ACCELERATION * 0.5f;

    main_player->coordinates.x += distance;
    if (main_player->coordinates.x > WINDOW_WIDTH - MAIN_PLAYER_WIDTH) main_player->coordinates.x = WINDOW_WIDTH - MAIN_PLAYER_WIDTH;

    printf("Δt: %f, v: %.4f, d: %.4f \n", delta_time, distance, distance);
}

void main_player_start_move_right() {
    if (current_state != MOVING_RIGHT) {
        current_state = MOVING_RIGHT;
        movement_last_frame_time_right = SDL_GetTicks();
        speed = 750;
    }
}

void main_player_stop_move_right() {
    current_state = STAY;
}

Coordinates main_player_get_coordinates() {
    return main_player->coordinates;
}

void main_player_close() {
    free(main_player);
}