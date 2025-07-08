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
    SDL_Rect dst = game_get_main_player_coordinates();
    dst.w = MAIN_PLAYER_WIDTH;
    dst.h = MAIN_PLAYER_HEIGHT;


    SDL_RenderCopy( g_renderer, textures->main_player, NULL, &dst );
}

void graphics_render() {
    graphics_draw_background();

    graphics_draw_player();

    SDL_RenderPresent(g_renderer);
}
