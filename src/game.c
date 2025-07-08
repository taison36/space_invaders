#include "game.h"

typedef struct Main_player{
   SDL_Rect rect;
} Main_player;

Main_player *player = NULL;

bool game_init() {
   player = malloc(sizeof(player));
   player->rect.x = (WINDOW_WIDTH / 2) - MAIN_PLAYER_WIDTH;
   player->rect.y = WINDOW_HEIGHT - WINDOW_HEIGHT/ 4;

   return true;
};

//bool game_core() {
//}

SDL_Rect game_get_main_player_coordinates() {
   return player->rect;
}
