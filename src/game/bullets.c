#include "bullets.h"
#include "main_player.h"
#include <stdlib.h>

#define BULLET_SPEED 15

typedef enum SHOOTING_STATE{
    SHOOTING,
    NOT_SHOOTING
}SHOOTING_STATE;

typedef struct State_bullet_creation {
   u32 time_since_last_creation;
   u32 time_creation_delay;
}State_bullet_creation;

Bullet_array *bullets_player_array = NULL;
Bullet_array *bullets_g_monster_array= NULL;
SHOOTING_STATE player_shooting_state = NOT_SHOOTING;
State_bullet_creation state_p_bullet_creation = {0, BULLET_CREATION_INTERVAL};

const u8 BULLET_LENGTH = 6;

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

void bullets_g_monsters_movement_and_collision_check(const u32 delta_time, const Monsters_array *monsters_array,const Monsters_alive *monsters_alive, const Monsters_dying *monsters_dying){
    const f64 distance = delta_time * BULLET_SPEED;

    // i32 hit = -1;
    for (u32 i = 0; i < bullets_player_array->quantity; i++) {
        bullets_player_array->bullets[i].coordinates.y += distance;
        // if ((hit = bullets_check_collision(bullets_player_array->bullets[i], monsters_array, monsters_alive)) >= 0) {
        //     // call monster api
        //     monsters_kill_green_monster(hit);
        // }
    }
}

void bullets_p_movement_and_collision_check(const u32 delta_time, const Monsters_array *monsters_array, const Monsters_alive *monsters_alive){
    const f64 distance = delta_time * BULLET_SPEED;

    i32 hit = -1;
    for (u32 i = 0; i < bullets_player_array->quantity; i++) {
        bullets_player_array->time_since_last_movement[i] += delta_time;
        while (bullets_player_array->time_since_last_movement[i] >= bullets_player_array->time_frame_duration) {
            bullets_player_array->time_since_last_movement[i] -= bullets_player_array->time_frame_duration;

            bullets_player_array->bullets[i].coordinates.y -= distance;
            if ((hit = bullets_check_collision(bullets_player_array->bullets[i], monsters_array, monsters_alive)) >= 0) {
                monsters_kill_green_monster(hit);
            }
        }
    }
}

bool bullets_monsters_array_add(Bullet_array *bullets_array, const i32 x, const i32 y) {
    const Bullet new_bullet = {
        x + (MAIN_PLAYER_WIDTH / 2),
        y
    };

    for (u32 i = 0; i < bullets_array->quantity; i++) {
        if (bullets_array->bullets[i].coordinates.y >= WINDOW_WIDTH) {
            bullets_array->bullets[i] = new_bullet;
            return true;
        }
    }

    if (bullets_array->quantity >= bullets_array->capacity) {
        bullets_array->capacity *= 2;
        Bullet *temp = realloc(bullets_array->bullets, bullets_array->capacity * sizeof(Bullet));
        if (temp == NULL) {
            fprintf(stderr, "ERROR: couldn't realloc memory for bullets\n");
            return false;
        }
        bullets_array->bullets = temp;
    }

    bullets_array->bullets[bullets_array->quantity++] = new_bullet;
    return true;
}

bool bullets_player_array_add(Bullet_array *bullets_array, const i32 x, const i32 y) {
    // If I want to delete a bullet, then all others bullets must be moved in the array. So the Solution is to change the data structure. I don't move "deleted" bullets. Just overwrite them.
    const Bullet new_bullet = {
        x + (MAIN_PLAYER_WIDTH / 2),
        y
    };

    for (u32 i = 0; i < bullets_array->quantity; i++) {
        if (bullets_array->bullets[i].coordinates.y <= 0) {
            bullets_array->bullets[i] = new_bullet;
            bullets_array->time_since_last_movement[i] = 0;
            return true;
        }
    }

    if (bullets_array->quantity >= bullets_array->capacity) {
        bullets_array->capacity *= 2;
        Bullet *temp = realloc(bullets_array->bullets, bullets_array->capacity * sizeof(Bullet));
        if (temp == NULL) {
            fprintf(stderr, "ERROR: couldn't realloc memory for bullets\n");
            return false;
        }
        bullets_array->bullets = temp;
    }

    bullets_array->time_since_last_movement[bullets_array->quantity] = 0;
    bullets_array->bullets[bullets_array->quantity++] = new_bullet;
    return true;
}

bool bullets_player_shoot(const Coordinates main_player_coordinates, const u32 delta_time) {
    state_p_bullet_creation.time_since_last_creation += delta_time;

    while (state_p_bullet_creation.time_since_last_creation >= state_p_bullet_creation.time_creation_delay) {

        state_p_bullet_creation.time_since_last_creation -= state_p_bullet_creation.time_creation_delay;

        if (!bullets_player_array_add(bullets_player_array ,(i32) main_player_coordinates.x, (i32) main_player_coordinates.y)) {
            fprintf(stderr, "ERROR: failed adding the new bullets of shooting player\n");
            return false;
        }

    }
    return true;
}


bool bullets_g_monsters_shoot(const u32 delta_time, const Monsters_alive *m_alive, const Monsters_array *m_array) {
    for (u32 i = 0; i < m_alive->quantity; i++) {
        m_alive->time_since_last_shoot[i] += delta_time;
        while (m_alive->time_since_last_shoot[i] >= m_alive->time_shoot_duration) {
            m_alive->time_since_last_shoot[i] -= m_alive->time_shoot_duration;
            // only 20% chance of the monster shoot
            if (arc4random_uniform(100) <= 20) {
                if (!bullets_monsters_array_add(bullets_g_monster_array, (i32) m_array->monsters[m_alive->indexes[i]].coordinates.x, (i32) m_array->monsters[m_alive->indexes[i]].coordinates.y)) {
                    fprintf(stderr, "ERROR: failed adding the new bullets of shooting green monster\n");
                    return false;
                }
            }
        }
    }

    return true;
}

const Bullet_array * bullets_get_bullet_array() {
    return bullets_player_array;
}

bool bullets_init() {
    bullets_player_array = malloc(sizeof(Bullet_array));
    if (bullets_player_array == NULL) {
        fprintf(stderr, "ERROR: could not malloc bullet_array\n");
        goto error;
    }

    bullets_player_array->quantity = 0;
    bullets_player_array->capacity = 20;
    bullets_player_array->time_frame_duration = BULLET_MOVEMENT_INTERVAL;
    bullets_player_array->bullets = malloc(sizeof(Bullet) * bullets_player_array->capacity);
    if (bullets_player_array->bullets == NULL) {
        fprintf(stderr, "ERROR: could not malloc bullet_array->bullets\n");
        goto error;
    }
    bullets_player_array->time_since_last_movement = malloc(sizeof(Bullet) * bullets_player_array->capacity);
    if (bullets_player_array->time_since_last_movement == NULL) {
        fprintf(stderr, "ERROR: could not malloc bullet_array->time_since_last_movement\n");
        goto error;
    }

    bullets_g_monster_array = malloc(sizeof(Bullet_array));
    if (bullets_g_monster_array == NULL) {
        fprintf(stderr, "ERROR: could not malloc bullets_g_monster_array\n");
        goto error;
    }

    bullets_g_monster_array->quantity = 0;
    bullets_g_monster_array->capacity = 20;
    bullets_g_monster_array->time_frame_duration = BULLET_MOVEMENT_INTERVAL;
    bullets_g_monster_array->bullets = malloc(sizeof(Bullet) * bullets_g_monster_array->capacity);
    if (bullets_g_monster_array->bullets == NULL) {
        fprintf(stderr, "ERROR: could not malloc bullets_g_monster_array->bullets\n");
        goto error;
    }

     bullets_g_monster_array->time_since_last_movement = malloc(sizeof(Bullet) * bullets_g_monster_array->capacity);
    if (bullets_g_monster_array->time_since_last_movement == NULL) {
        fprintf(stderr, "ERROR: could not malloc bullets_g_monster_array->time_since_last_movement\n");
        goto error;
    }

    return true;

    error:
    if (bullets_player_array) {
        if (bullets_player_array->bullets) {
            free(bullets_player_array->bullets);
        }
        if (bullets_player_array->time_since_last_movement) {
            free(bullets_player_array->time_since_last_movement);
        }
        free(bullets_player_array);
        bullets_player_array = NULL;
        }
    if (bullets_g_monster_array) {
        if (bullets_g_monster_array->bullets) {
            free(bullets_g_monster_array->bullets);
        }
        if (bullets_g_monster_array->time_since_last_movement) {
            free(bullets_g_monster_array->time_since_last_movement);
        }
        free(bullets_g_monster_array);
        bullets_g_monster_array = NULL;
    }
    return false;
}

bool bullets_loop(const u32 delta_time) {
    switch (player_shooting_state) {
        case SHOOTING:
            if (!bullets_player_shoot(main_player_get_coordinates(), delta_time)) {
               return false;
            }
            break;
        case NOT_SHOOTING:
            break;
    }
    bullets_p_movement_and_collision_check(delta_time,
        monsters_get_monsters_green_array(),
        monsters_get_monsters_green_alive());

    // bullets_g_monsters_shoot(delta_time, monsters_get_monsters_green_alive(), monsters_get_monsters_green_array());

    return true;
}

void bullets_player_shooting_start() {
    player_shooting_state = SHOOTING;
}

void bullets_player_shooting_stop() {
    player_shooting_state = NOT_SHOOTING;
}

void bullets_close() {
    if (bullets_player_array != NULL) {
        if (bullets_player_array->bullets != NULL) {
            free(bullets_player_array->bullets);
        }
        free(bullets_player_array);
    }
}
