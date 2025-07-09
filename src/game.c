#include "game.h"

typedef struct Main_player{
   Coordinates coordinates;
} Main_player;

Main_player *player = NULL;
Bullet_array *bullet_array = NULL;
u32 last_created_bullet_time = 0;

const u32 BULLET_CREATION_INTERVAL = 300;
const u32 BULLET_SPEED = 2;
const u32 BULLET_LENGTH = 4;



bool game_core();
bool game_init();
bool game_bullets_array_add(u32 x, u32 y, u32 quantity_new_bullets);
bool game_create_new_bullets();
bool game_handle_bullets();
void game_move_bullets();
Bullet_array *game_get_bullet_array();
Coordinates game_get_main_player_coordinates();


bool game_bullets_array_add(const u32 x, const u32 y, u32 quantity_new_bullets) {
// If I want to delete a bullet, then all others bullets must be moved in the array. So the Solution is to change the data structure. I don't move "deleted" bullets. Just overwrite them.
   bool success = true;
   const Bullet new_bullet = {x,y};

   for (u32 i = 0; i < bullet_array->quantity && quantity_new_bullets > 0; i++) {
      if (bullet_array->bullets[i].coordinates.y >= WINDOW_HEIGHT) {
         bullet_array->bullets[i] = new_bullet;
         quantity_new_bullets--;
      }
   }

   for (;bullet_array->quantity < bullet_array->capacity && quantity_new_bullets > 0; quantity_new_bullets--) {
      bullet_array->bullets[bullet_array->quantity++] = new_bullet;
   }

   if (quantity_new_bullets > 0 ) {
      while (bullet_array->capacity <= bullet_array->quantity + quantity_new_bullets) {
         bullet_array->capacity *= 2;
         Bullet *temp = realloc(bullet_array->bullets, bullet_array->capacity);
         if (temp == NULL) {
            fprintf(stderr, "ERROR: couldn't realloc memory for bullets");
            success = false;
         }else {
            bullet_array->bullets = temp;
         }
      }

      for (;bullet_array->quantity < bullet_array->capacity && quantity_new_bullets > 0; quantity_new_bullets--) {
         bullet_array->bullets[bullet_array->quantity++] = new_bullet;
      }
   }

   return success;
}

bool game_handle_bullets() {
   bool success = true;

   if (!game_create_new_bullets()) {
      fprintf(stderr, "ERROR: game_create_new_bullets");
      success = false;
   }

   game_move_bullets();

   return success;
}

void game_move_bullets() {
   for (u32 i = 0; i < bullet_array->quantity; i++) {
      if (bullet_array->bullets[i].coordinates.y < WINDOW_HEIGHT) {
         bullet_array->bullets[i].coordinates.y += BULLET_SPEED;
      }
   }
}

bool game_create_new_bullets() {
   u32 current_time = SDL_GetTicks();
   bool success = true;
   if (current_time - last_created_bullet_time >= BULLET_CREATION_INTERVAL) {
      u32 quantity_new_bullets = (current_time - last_created_bullet_time) / BULLET_CREATION_INTERVAL;
      Coordinates main_player_coordinates = game_get_main_player_coordinates();
      if (!game_bullets_array_add(main_player_coordinates.x, main_player_coordinates.y, quantity_new_bullets)) {
         success = false;
      }
      last_created_bullet_time = current_time;
   }

   return success;
}

bool game_init() {
   bool success = true;

   player = malloc(sizeof(player));
   if (player == NULL) {
      fprintf(stderr, "ERROR: could not do malloc on player");
      success = false;
   }
   player->coordinates.x = (WINDOW_WIDTH / 2) - MAIN_PLAYER_WIDTH;
   player->coordinates.y = WINDOW_HEIGHT - WINDOW_HEIGHT/ 4;

   bullet_array = malloc(sizeof(Bullet_array));
   bullet_array->quantity = 0;
   bullet_array->capacity= 100;
   bullet_array->bullets = malloc(sizeof(Bullet) * bullet_array->capacity);
   if (bullet_array == NULL || bullet_array->bullets == NULL) {
      fprintf(stderr, "ERROR: could not do malloc on bullet_array, bullets");
      success = false;
   }

   return success;
}


Coordinates game_get_main_player_coordinates() {
   return player->coordinates;
}

bool game_core() {
   bool success = true;
   if (!game_handle_bullets()) {
      success = false;
   }

   return success;
}

Bullet_array *game_get_bullet_array() {
   return bullet_array;
}