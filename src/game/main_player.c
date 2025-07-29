//
// Created by Tykhon Korol on 12.07.25.
//

#include "main_player.h"

#define MAIN_PLAYER_SPEED_BASE 200
#define MAIN_PLAYER_ACCELERATION 6000
#define MAIN_PLAYER_PIXEL_MAX_SPEED 40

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
u32 movement_start_time_left = 0;
u32 movement_start_time_right = 0;
bool main_player_moving_left = false;
bool main_player_moving_right = false;
MAIN_PLAYER_STATE current_state = STAY;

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
    const f64 delta_time = (current_time - movement_last_frame_time_left) / 1000.0;
    movement_last_frame_time_left = current_time;

    const f64 time_since_start = (current_time - movement_start_time_left) / 1000.0;
    const f64 acceleration = time_since_start * MAIN_PLAYER_ACCELERATION;
    f64 velocity = (MAIN_PLAYER_SPEED_BASE + acceleration) * delta_time;

    if (velocity > MAIN_PLAYER_PIXEL_MAX_SPEED) {
        printf("DEBUG: Max main player speed is reached, max speed: %d", MAIN_PLAYER_PIXEL_MAX_SPEED);
        velocity = MAIN_PLAYER_PIXEL_MAX_SPEED;
    }

    main_player->coordinates.x -= velocity;
    if (main_player->coordinates.x < 0) main_player->coordinates.x = 0;

    printf("Δt: %f, v: %.4f, d: %.4f \n", delta_time, velocity, velocity);
}


void main_player_start_move_left() {
    if (current_state != MOVING_LEFT) {
        current_state = MOVING_LEFT;
        movement_last_frame_time_left = SDL_GetTicks();
        movement_start_time_left = SDL_GetTicks();
    }
}

void main_player_stop_move_left() {
    current_state = STAY;
    movement_start_time_left = 0;
}

void main_player_perform_moving_right() {
    const u32 current_time = SDL_GetTicks();
    const f64 delta_time = (current_time - movement_last_frame_time_right) / 1000.0;
    movement_last_frame_time_right = current_time;

    const f64 time_since_start = (current_time - movement_start_time_right) / 1000.0;
    const f64 acceleration = time_since_start * MAIN_PLAYER_ACCELERATION;
    f64 velocity = (MAIN_PLAYER_SPEED_BASE + acceleration) * delta_time;

    if (velocity > MAIN_PLAYER_PIXEL_MAX_SPEED) {
        printf("DEBUG: Max main player speed is reached, max speed: %d", MAIN_PLAYER_PIXEL_MAX_SPEED);
        velocity = MAIN_PLAYER_PIXEL_MAX_SPEED;
    }

    main_player->coordinates.x += velocity;
    if (main_player->coordinates.x > WINDOW_WIDTH - MAIN_PLAYER_WIDTH) main_player->coordinates.x = WINDOW_WIDTH - MAIN_PLAYER_WIDTH;

    printf("Δt: %f, v: %.4f, d: %.4f \n", delta_time, velocity, velocity);
}

void main_player_start_move_right() {
    if (current_state != MOVING_RIGHT) {
        current_state = MOVING_RIGHT;
        movement_last_frame_time_right = SDL_GetTicks();
        movement_start_time_right = SDL_GetTicks();
    }
}

void main_player_stop_move_right() {
    current_state = STAY;
    movement_start_time_right = 0;
}

Coordinates main_player_get_coordinates() {
    return main_player->coordinates;
}

void main_player_close() {
    free(main_player);
}