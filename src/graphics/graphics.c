#include "graphics.h"

#include "../game/game.h"

typedef struct Textures{
    SDL_Texture* main_player;
    SDL_Texture* monster_green;
    SDL_Texture* monster_red;
    SDL_Texture* monster_yellow;
} Textures;


SDL_Window *g_window = NULL;
SDL_Renderer *g_renderer = NULL;
Textures * textures;

void graphics_draw_background(void);
void graphics_draw_player(void);
void graphics_draw_bullets(void);
void graphics_draw_monsters_green();

void graphics_render() {
    graphics_draw_background();

    graphics_draw_player();

    graphics_draw_monsters_green();

    graphics_draw_bullets();

    SDL_RenderPresent(g_renderer);
}

void graphics_draw_monsters_green() {
   const Monsters_array *monsters_green_array = game_get_monsters_green_array();
   const Monsters_alive *monsters_green_alive = game_get_monsters_green_alive();

    for (u16 i = 0; i < monsters_green_alive->quantity; i++) {
        const SDL_Rect dst = {monsters_green_array->monsters[monsters_green_alive->indexes[i]].coordinates.x, monsters_green_array->monsters[monsters_green_alive->indexes[i]].coordinates.y,
            MONSTERS_WIDTH, MONSTERS_HEIGHT};
        SDL_RenderCopy(g_renderer, textures->monster_green, NULL, &dst);
    }
}

bool graphics_create_textures() {
    bool success = true;
    textures = malloc(sizeof(Textures));
    if (textures == NULL) {
        fprintf(stderr, "ERROR: couldn't allocate memory to textures");
        success = false;
    }

    SDL_Surface *temp_surface_player = IMG_Load(SOURCE_PATH_PLAYER);
    if (temp_surface_player == NULL) {
        fprintf(stderr, "ERROR: couldn't open SOURCE_PATH_PLAYER to read as a file, %s", IMG_GetError());
        success = false;
    }
    textures->main_player = SDL_CreateTextureFromSurface(g_renderer, temp_surface_player);
    if (textures->main_player == NULL ) {
        fprintf(stderr, "ERROR: couldn't create texture from surface player, %s", IMG_GetError());
        success = false;
    }
    SDL_free(temp_surface_player);

    SDL_Surface *temp_surface_monster_green = IMG_Load(SOURCE_PATH_GREEN_MONSTER);
    if (temp_surface_monster_green == NULL) {
        fprintf(stderr, "ERROR: couldn't open SOURCE_PATH_GREEN_MONSTER to read as a file, %s", IMG_GetError());
        success = false;
    }
    textures->monster_green= SDL_CreateTextureFromSurface(g_renderer, temp_surface_monster_green);
    if (textures->monster_green == NULL ) {
        fprintf(stderr, "ERROR: couldn't create texture from surface green monster, %s", IMG_GetError());
        success = false;
    }
    SDL_free(temp_surface_monster_green);

    return success;
}

void graphics_close() {
    SDL_DestroyWindow(g_window);
    SDL_DestroyRenderer(g_renderer);
    g_window = NULL;
    g_renderer = NULL;
}

bool graphics_init() {
    bool success = true;

    g_window = SDL_CreateWindow("Main_Window", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH,
                                WINDOW_HEIGHT, SDL_WINDOW_SHOWN);

    g_renderer = SDL_CreateRenderer(g_window, -1, SDL_RENDERER_PRESENTVSYNC);
    if (g_window == NULL|| g_renderer == NULL) {
        printf("ERROR: could not initialize SDL_WINDOW, SDL_CreateWindow %s", SDL_GetError());
        success= false;
    }

    if (!graphics_create_textures()) {
       success = false;
    }

    return success;
}

void graphics_draw_background() {
    SDL_SetRenderDrawColor(g_renderer, 0,0,0,255);
    SDL_RenderClear(g_renderer);
}

void graphics_draw_player() {
    const Coordinates coordinates = game_get_main_player_coordinates();
    const SDL_Rect dst = {coordinates.x, coordinates.y, MAIN_PLAYER_WIDTH, MAIN_PLAYER_HEIGHT};

    SDL_RenderCopy( g_renderer, textures->main_player, NULL, &dst );
}

void graphics_draw_bullets() {
    const Bullet_array *bullet_array = game_get_bullet_array();
    SDL_SetRenderDrawColor(g_renderer, 255,100,100,255);

    for (u32 i = 0; i<bullet_array->quantity; i++) {
        if (bullet_array->bullets[i].coordinates.y > 0) {
            SDL_RenderDrawLine(g_renderer, bullet_array->bullets[i].coordinates.x, bullet_array->bullets[i].coordinates.y,
                bullet_array->bullets[i].coordinates.x , bullet_array->bullets[i].coordinates.y - BULLET_LENGTH);
        }
    }
}
