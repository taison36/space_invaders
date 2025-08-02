#include "bullets.h"
#include "main_player.h"

#define BULLET_SPEED 300
#define BULLET_LENGTH 6

typedef enum SHOOTING_STATE{
    SHOOTING,
    NOT_SHOOTING
}SHOOTING_STATE;

typedef struct State_shooters {
    SHOOTING_STATE player;
    SHOOTING_STATE g_monster;
}State_shooters;

typedef struct State_bullet_creation {
   u32 time_since_last_creation;
   u32 time_creation_delay;
}State_bullet_creation;

Bullet_array *bullets_player_array = NULL;
Bullet_array *bullets_g_monster_array= NULL;
State_shooters state_shooters = {NOT_SHOOTING, NOT_SHOOTING};
State_bullet_creation state_p_bullet_creation = {0, 300};

u32 last_time_created_bullet;
u32 last_time_moved_bullets;

i32 bullets_check_collision(const Bullet bullet, const Monsters_array *monsters_array, const Monsters_alive *monsters_alive) {
    for (i32 i = 0; i < monsters_alive->quantity; i++) {
        const Monster *monster = &monsters_array->monsters[monsters_alive->indexes[i]];

        const bool is_hit =
            bullet.coordinates.x >= monster->coordinates.x &&
            bullet.coordinates.x <= monster->coordinates.x + MONSTERS_WIDTH &&
            bullet.coordinates.y >= monster->coordinates.y &&
            bullet.coordinates.y <= monster->coordinates.y + MONSTERS_HEIGHT;

        if (is_hit) {
            return i;
        }
    }
    return -1;
}

void bullets_movement_and_collision_check(const Monsters_array *monsters_array,const Monsters_alive *monsters_alive, const Monsters_dying *monsters_dying){
    const u32 cur_time = SDL_GetTicks();
    const f64 delta_time = (cur_time - last_time_moved_bullets) / 1000.0;
    last_time_moved_bullets = cur_time;

    const f64 distance = delta_time * BULLET_SPEED;

    i32 hit = -1;
    for (u32 i = 0; i < bullets_player_array->quantity; i++) {
        bullets_player_array->bullets[i].coordinates.y -= distance;
        if ((hit = bullets_check_collision(bullets_player_array->bullets[i], monsters_array, monsters_alive)) >= 0) {
            // call monster api
            monsters_kill_green_monster(hit);
        }
    }
}

bool bullets_array_add(const i32 main_player_x, const i32 main_player_y) {
    // If I want to delete a bullet, then all others bullets must be moved in the array. So the Solution is to change the data structure. I don't move "deleted" bullets. Just overwrite them.
    const Bullet new_bullet = {
        main_player_x + (MAIN_PLAYER_WIDTH / 2),
        main_player_y
    };

    for (u32 i = 0; i < bullets_player_array->quantity; i++) {
        if (bullets_player_array->bullets[i].coordinates.y <= 0) {
            bullets_player_array->bullets[i] = new_bullet;
            return true;
        }
    }

    if (bullets_player_array->quantity >= bullets_player_array->capacity) {
        bullets_player_array->capacity *= 2;
        Bullet *temp = realloc(bullets_player_array->bullets, bullets_player_array->capacity * sizeof(Bullet));
        if (temp == NULL) {
            fprintf(stderr, "ERROR: couldn't realloc memory for bullets\n");
            return false;
        }
        bullets_player_array->bullets = temp;
    }

    bullets_player_array->bullets[bullets_player_array->quantity++] = new_bullet;
    return true;
}

bool bullets_player_shoot(const Coordinates main_player_coordinates, u32 delta_time) {
    state_p_bullet_creation.time_since_last_creation += delta_time;
    while (state_p_bullet_creation.time_since_last_creation >= state_p_bullet_creation.time_creation_delay) {
        state_p_bullet_creation.time_since_last_creation -= state_p_bullet_creation.time_creation_delay;
        if (!bullets_array_add((i32) main_player_coordinates.x, (i32) main_player_coordinates.y)) {
            fprintf(stderr, "ERROR: failed adding the new bullets of shooting player\n");
            return false;
        }
    }
    return true;
}

//
// bool bullets_create_new(const Coordinates main_player_coordinates) {
//     bool success = true;
//     const u32 current_time = SDL_GetTicks();
//
//     if (current_time - last_time_created_bullet >= BULLET_CREATION_INTERVAL) {
//         last_time_created_bullet += BULLET_CREATION_INTERVAL;
//         if (!bullets_array_add((i32) main_player_coordinates.x, (i32) main_player_coordinates.y)) {
//             success = false;
//         }
//     }
//
//     return success;
// }

const Bullet_array * bullets_get_bullet_array() {
    return bullets_player_array;
}

bool bullets_init() {
    bullets_player_array = malloc(sizeof(Bullet_array));
    if (bullets_player_array == NULL) {
        fprintf(stderr, "ERROR: could not malloc bullet_array\n");
        return false;
    }

    bullets_player_array->quantity = 0;
    bullets_player_array->capacity = 20;
    bullets_player_array->bullets = malloc(sizeof(Bullet) * bullets_player_array->capacity);
    if (bullets_player_array->bullets == NULL) {
        fprintf(stderr, "ERROR: could not malloc bullet_array->bullets\n");
        free(bullets_player_array);
        bullets_player_array = NULL;
        return false;
    }

    last_time_created_bullet = SDL_GetTicks();
    last_time_moved_bullets = SDL_GetTicks();

    return true;
}

bool bullets_loop(const u32 delta_time) {
    switch (state_shooters.player) {
        case SHOOTING:
            if (!bullets_player_shoot(main_player_get_coordinates(), delta_time)) {
               return false;
            }
            break;
        case NOT_SHOOTING:
            break;
    }
    bullets_movement_and_collision_check(monsters_get_monsters_green_array(),
        monsters_get_monsters_green_alive(),
        monsters_get_monsters_green_dying());

    return true;
}

void bullets_player_shooting_start() {
    state_shooters.player = SHOOTING;
}

void bullets_player_shooting_stop() {
    state_shooters.player = NOT_SHOOTING;
}

void bullets_close() {
    if (bullets_player_array != NULL) {
        if (bullets_player_array->bullets != NULL) {
            free(bullets_player_array->bullets);
        }
        free(bullets_player_array);
    }
}
