#include "graphics.h"

#include "../game.h"

typedef struct Textures{
    SDL_Texture* main_player;
    SDL_Texture* enemy_green;
    SDL_Texture* enemy_red;
    SDL_Texture* enemy_yellow;
} Textures;


SDL_Window *g_window = NULL;
SDL_Renderer *g_renderer = NULL;
Textures * textures;

bool graphics_create_textures() {
    bool success = true;
    textures = malloc(sizeof(Textures));
    if (textures == NULL) {
        fprintf(stderr, "ERROR: couldn't allocate memory to textures");
        success = false;
    }

    SDL_Surface *temp_surface_player = IMG_Load(SOURCE_PATH_PLAYER);
    if (temp_surface_player == NULL) {
        fprintf(stderr, "ERROR: couldn't find SOURCE_PATH_PLAYER to read as a file, %s", IMG_GetError());
        success = false;
    }
    textures->main_player = SDL_CreateTextureFromSurface(g_renderer, temp_surface_player);
    if (textures->main_player == NULL ) {
        fprintf(stderr, "ERROR: couldn't create texture from surface player, %s", IMG_GetError());
        success = false;
    }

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

    g_renderer = SDL_CreateRenderer(g_window, -1, 0);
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
    SDL_SetRenderDrawColor(g_renderer, 100,100,100,255);

    for (u32 i = 0; i<bullet_array->quantity; i++) {
        if (bullet_array->bullets[i].coordinates.y < WINDOW_HEIGHT) {
            SDL_RenderDrawLine(g_renderer, bullet_array->bullets[i].coordinates.x, bullet_array->bullets[i].coordinates.y,
                bullet_array->bullets[i].coordinates.x , bullet_array->bullets[i].coordinates.y + BULLET_LENGTH);
        }
    }
}

void graphics_render() {
    graphics_draw_background();

    graphics_draw_player();

    graphics_draw_bullets();

    SDL_RenderPresent(g_renderer);
}