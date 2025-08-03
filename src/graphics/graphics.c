#include "graphics.h"

#include <complex.h>

#include "dirent.h"
#include <sys/stat.h>

#include "../game/game.h"

typedef struct Entity_textures{
    SDL_Texture* main_player;
    SDL_Texture* monster_green;
    SDL_Texture* monster_red;
    SDL_Texture* monster_yellow;
    SDL_Texture* background;
} Entity_textures;

typedef struct Explosion_textures {
    SDL_Texture** textures;
    u16 quantity;
}Explosion_textures;

const char* g_explosion_textures[] = {
    "../resources/explosion/Explosion_1.png",
    "../resources/explosion/Explosion_2.png",
    "../resources/explosion/Explosion_3.png",
    "../resources/explosion/Explosion_4.png",
    "../resources/explosion/Explosion_5.png",
    "../resources/explosion/Explosion_6.png",
    "../resources/explosion/Explosion_7.png",
    "../resources/explosion/Explosion_8.png",
    "../resources/explosion/Explosion_9.png",
    "../resources/explosion/Explosion_10.png"
};

SDL_Window *g_window = NULL;
SDL_Renderer *g_renderer = NULL;
Entity_textures * entity_textures;
Explosion_textures *explosion_textures;

void graphics_draw_background(void);
void graphics_draw_player(void);
void graphics_draw_bullets(void);
void graphics_draw_monsters_green(u32 delta_time);

void graphics_render(const u32 delta_time) {

    graphics_draw_background();

    graphics_draw_player();

    graphics_draw_monsters_green(delta_time);

    graphics_draw_bullets();

    SDL_RenderPresent(g_renderer);
}

void graphics_draw_alive_monsters_green() {
    const Monsters_array *monsters_green_array = game_get_monsters_green_array();
    const Monsters_alive *monsters_green_alive = game_get_monsters_green_alive();

    for (u16 i = 0; i < monsters_green_alive->quantity; i++) {
        const SDL_Rect dst = {(i32) monsters_green_array->monsters[monsters_green_alive->indexes[i]].coordinates.x, (i32) monsters_green_array->monsters[monsters_green_alive->indexes[i]].coordinates.y,
            MONSTERS_WIDTH, MONSTERS_HEIGHT};
        SDL_RenderCopy(g_renderer, entity_textures->monster_green, NULL, &dst);
    }
}

void graphics_draw_dying_monsters_green(const u32 delta_time) {
    const Monsters_array *m_g_array = game_get_monsters_green_array();
    const Monsters_dying *m_g_dying = game_get_monsters_green_dying();

    for (i32 i = 0; i < m_g_dying->quantity; i++) {
       if (m_g_dying->animation_frames[i] >= explosion_textures->quantity) {
           game_destroy_dying_green_monster(i);
           i--; // because we need to recheck the monsters, that got switched to the position of the old one
       }else {
           m_g_dying->time_since_last_frame[i] += delta_time;
           while (m_g_dying->time_since_last_frame[i] >= m_g_dying->time_frame_duration) {
               m_g_dying->time_since_last_frame[i] -= m_g_dying->time_frame_duration;
               m_g_dying->animation_frames[i]++;
           }
           const SDL_Rect dst = {(i32) m_g_array->monsters[m_g_dying->indexes[i]].coordinates.x, (i32) m_g_array->monsters[m_g_dying->indexes[i]].coordinates.y,
           MONSTERS_WIDTH,
           MONSTERS_HEIGHT};
           SDL_RenderCopy(g_renderer, explosion_textures->textures[m_g_dying->animation_frames[i]], NULL, &dst);
       }
    }
}

void graphics_draw_monsters_green(const u32 delta_time) {
    graphics_draw_alive_monsters_green();
    graphics_draw_dying_monsters_green(delta_time);
}

bool graphics_load_explosion_textures(){
    explosion_textures = malloc(sizeof(Explosion_textures));
    if (explosion_textures == NULL) {
        fprintf(stderr, "ERROR: couldn't allocate memory to explosion_textures");
        goto error;
    }

    explosion_textures->quantity = 10;
    explosion_textures->textures = malloc(sizeof(SDL_Texture*) * 10);
    for (i32 i = 0; i < explosion_textures->quantity; i++) {
        SDL_Surface *temp_surface_expl = IMG_Load(g_explosion_textures[i]);
        if (temp_surface_expl == NULL) {
            fprintf(stderr, "ERROR: couldn't open %s to read as a file, %s", g_explosion_textures[i], IMG_GetError());
            goto error;
        }

        explosion_textures->textures[i] = SDL_CreateTextureFromSurface(g_renderer, temp_surface_expl);
        if (explosion_textures->textures[i] == NULL ) {
            SDL_FreeSurface(temp_surface_expl);
            fprintf(stderr, "ERROR: couldn't create texture from explosion surface, %s", IMG_GetError());
            goto error;
        }
        SDL_free(temp_surface_expl);
    }

    return true;

    error:
        if (explosion_textures != NULL ) {
            if (explosion_textures->textures != NULL) {
                for (i32 i = 0; i < explosion_textures->quantity; i++) {
                    if (explosion_textures->textures[i] == NULL ) {
                        SDL_DestroyTexture(explosion_textures->textures[i]);
                    }
                }
                free(explosion_textures->textures);
            }
            free(explosion_textures);
        }
        fprintf(stderr, "ERROR: error on graphics_explosion_textures allocation");
        return false;
}

bool graphics_create_textures() {
    entity_textures = malloc(sizeof(Entity_textures));
    if (entity_textures == NULL) {
        fprintf(stderr, "ERROR: couldn't allocate memory to entity_textures\n");
        goto error;
    }

    SDL_Surface *temp_surface_player = IMG_Load(SOURCE_PATH_PLAYER);
    if (temp_surface_player == NULL) {
        fprintf(stderr, "ERROR: couldn't open SOURCE_PATH_PLAYER, %s\n", IMG_GetError());
        goto error;
    }

    entity_textures->main_player = SDL_CreateTextureFromSurface(g_renderer, temp_surface_player);
    SDL_FreeSurface(temp_surface_player);
    if (entity_textures->main_player == NULL) {
        fprintf(stderr, "ERROR: couldn't create texture from player surface, %s\n", IMG_GetError());
        goto error;
    }

    SDL_Surface *temp_surface_monster_green = IMG_Load(SOURCE_PATH_GREEN_MONSTER);
    if (temp_surface_monster_green == NULL) {
        fprintf(stderr, "ERROR: couldn't open SOURCE_PATH_GREEN_MONSTER, %s\n", IMG_GetError());
        goto error;
    }

    entity_textures->monster_green = SDL_CreateTextureFromSurface(g_renderer, temp_surface_monster_green);
    SDL_FreeSurface(temp_surface_monster_green);
    if (entity_textures->monster_green == NULL) {
        fprintf(stderr, "ERROR: couldn't create texture from green monster surface, %s\n", IMG_GetError());
        goto error;
    }

    SDL_Surface *temp_surface_background = IMG_Load(SOURCE_PATH_BACKGROUND);
    if (temp_surface_background == NULL) {
        fprintf(stderr, "ERROR: couldn't open SOURCE_PATH_BACKGROUND, %s\n", IMG_GetError());
        goto error;
    }
    SDL_SetSurfaceBlendMode(temp_surface_background, SDL_BLENDMODE_BLEND);
    SDL_SetSurfaceAlphaMod(temp_surface_background, 50);


    entity_textures->background = SDL_CreateTextureFromSurface(g_renderer, temp_surface_background);
    SDL_FreeSurface(temp_surface_background);
    if (entity_textures->background == NULL) {
        fprintf(stderr, "ERROR: couldn't create texture from background surface, %s\n", IMG_GetError());
        goto error;
    }

    return true;

    error:
        if (entity_textures != NULL) {
            if (entity_textures->main_player != NULL) {
                SDL_DestroyTexture(entity_textures->main_player);
            }
            if (entity_textures->monster_green != NULL) {
                SDL_DestroyTexture(entity_textures->monster_green);
            }
            if (entity_textures->background != NULL) {
                SDL_DestroyTexture(entity_textures->background);
            }
            free(entity_textures);
            entity_textures = NULL;
        }
    return false;
}

void graphics_free_textures() {
    if (entity_textures != NULL) {
        if (entity_textures->main_player != NULL) {
            SDL_DestroyTexture(entity_textures->main_player);
        }
        if (entity_textures->monster_green != NULL) {
            SDL_DestroyTexture(entity_textures->monster_green);
        }
        free(entity_textures);
        entity_textures = NULL;
    }

    if (explosion_textures != NULL) {
        if (explosion_textures->textures != NULL) {
            for (i32 i = 0; i < explosion_textures->quantity; i++) {
                if (explosion_textures->textures[i] != NULL) {
                    SDL_DestroyTexture(explosion_textures->textures[i]);
                }
            }
            free(explosion_textures->textures);
        }
        free(explosion_textures);
        explosion_textures = NULL;
    }
}

void graphics_close() {
    graphics_free_textures();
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

    if (!graphics_load_explosion_textures()) {
        success = false;
    }

    return success;
}

void graphics_draw_background() {
    SDL_SetRenderDrawColor(g_renderer, 0,0,0,255);
    SDL_RenderClear(g_renderer);
    SDL_RenderCopy(g_renderer, entity_textures->background, NULL, NULL);
}

void graphics_draw_player() {
    const Coordinates coordinates = game_get_main_player_coordinates();
    const SDL_Rect dst = {(i32) coordinates.x, (i32) coordinates.y, MAIN_PLAYER_WIDTH, MAIN_PLAYER_HEIGHT};

    SDL_RenderCopy( g_renderer, entity_textures->main_player, NULL, &dst );
}

void graphics_draw_player_bullets() {
    const Bullet_array *bullet_array = game_get_player_bullets_array();
    SDL_SetRenderDrawColor(g_renderer, 255,255,255,255);

    for (u32 i = 0; i<bullet_array->quantity; i++) {
        if (bullet_array->bullets[i].coordinates.y > 0) {
            SDL_RenderDrawLine(g_renderer, (i32) bullet_array->bullets[i].coordinates.x, (i32)bullet_array->bullets[i].coordinates.y,
               (i32) bullet_array->bullets[i].coordinates.x , ((i32) bullet_array->bullets[i].coordinates.y) - BULLET_LENGTH);
        }
    }
}

void graphics_draw_g_monster_bullets() {
    const Bullet_array *bullet_array = game_get_g_monster_bullets_array();
    SDL_SetRenderDrawColor(g_renderer, 255,255,255,255);

    for (u32 i = 0; i<bullet_array->quantity; i++) {
        if (bullet_array->bullets[i].coordinates.y > 0) {
            SDL_RenderDrawLine(g_renderer, (i32) bullet_array->bullets[i].coordinates.x, (i32)bullet_array->bullets[i].coordinates.y,
               (i32) bullet_array->bullets[i].coordinates.x , ((i32) bullet_array->bullets[i].coordinates.y) + BULLET_LENGTH);
        }
    }
}

void graphics_draw_bullets() {
    graphics_draw_player_bullets();
    graphics_draw_g_monster_bullets();
}