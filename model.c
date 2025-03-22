// SDL2 Demo by aurelien.esnard@u-bordeaux.fr

#include "model.h"

#include <SDL.h>
#include <SDL_image.h>  // required to load transparent texture from PNG
#include <SDL_ttf.h>    // required to use TTF fonts
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/* **************************************************************** */

#define BACKGROUND "res/background.png"
#define EMPTY "res/empty.png"
#define ENDPOINT "res/endpoint.png"
#define SEGMENT "res/segment.png"
#define CORNER "res/corner.png"
#define TEE "res/tee.png"
#define CROSS "res/cross.png"

struct Env_t {
  SDL_Texture *background;
  SDL_Texture *grill;
  SDL_Texture *EMPTY;
  SDL_Texture *ENDPOINT;
  SDL_Texture *SEGMENT;
  SDL_Texture *CORNER;
  SDL_Texture *TEE;
  SDL_Texture *CROSS;
};

/* **************************************************************** */

Env *init(SDL_Window *win, SDL_Renderer *ren, int argc, char *argv[]) {
  Env *env = malloc(sizeof(struct Env_t));

  int w, h;
  SDL_GetWindowSize(win, &w, &h);

/* Chargement des textures */
env->background = IMG_LoadTexture(ren, BACKGROUND);
if (!env->background) ERROR("IMG_LoadTexture: %s\n", BACKGROUND);

env->EMPTY = IMG_LoadTexture(ren, EMPTY);
if (!env->EMPTY) ERROR("IMG_LoadTexture: %s\n", EMPTY);

env->ENDPOINT = IMG_LoadTexture(ren, ENDPOINT);
if (!env->ENDPOINT) ERROR("IMG_LoadTexture: %s\n", ENDPOINT);

env->SEGMENT = IMG_LoadTexture(ren, SEGMENT);
if (!env->SEGMENT) ERROR("IMG_LoadTexture: %s\n", SEGMENT);

env->CORNER = IMG_LoadTexture(ren, CORNER);
if (!env->CORNER) ERROR("IMG_LoadTexture: %s\n", CORNER);

env->TEE = IMG_LoadTexture(ren, TEE);
if (!env->TEE) ERROR("IMG_LoadTexture: %s\n", TEE);

env->CROSS = IMG_LoadTexture(ren, CROSS);
if (!env->CROSS) ERROR("IMG_LoadTexture: %s\n", CROSS);

  /* Définition des dimensions de la grille */
  int grid_size =
      (w < h) ? w * 0.8 : h * 0.8;  // 80% de la plus petite dimension
  int cell_size = grid_size / 5;    // 5x5 cases

  /* Centrage de la grille */
  int grid_x = (w - grid_size) / 2;
  int grid_y = (h - grid_size) / 2;

  /* Stockage des valeurs dans `Env_t` via `malloc` */
  int *values = malloc(5 * sizeof(int));
  values[0] = grid_x;
  values[1] = grid_y;
  values[2] = grid_size;
  values[3] = cell_size;
  values[4] = 2;  // Case sélectionnée par défaut (x = 2, y = 2)

  env->background = (SDL_Texture *)
      values;  // On stocke les valeurs dans `Env_t` sous forme de pointeur

  return env;
}

/* **************************************************************** */

void render(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  int *values = (int *)env->background;

  int grid_x = values[0];
  int grid_y = values[1];
  int grid_size = values[2];
  int cell_size = values[3];
  int selected_x = values[4] % 5;
  int selected_y = values[4] / 5;

  /* Dessiner le fond */
  SDL_RenderCopy(ren, env->background, NULL, NULL);

  /* Couleur de la grille */
  SDL_SetRenderDrawColor(ren, 255, 255, 255, SDL_ALPHA_OPAQUE);

  /* Dessiner les lignes horizontales */
  for (int i = 0; i <= 5; i++) {
    SDL_RenderDrawLine(ren, grid_x, grid_y + i * cell_size, grid_x + grid_size,
                       grid_y + i * cell_size);
  }

  /* Dessiner les lignes verticales */
  for (int j = 0; j <= 5; j++) {
    SDL_RenderDrawLine(ren, grid_x + j * cell_size, grid_y,
                       grid_x + j * cell_size, grid_y + grid_size);
  }

  /* Mettre en surbrillance la case sélectionnée */
  SDL_Rect highlight = {grid_x + selected_x * cell_size,
                        grid_y + selected_y * cell_size, cell_size, cell_size};

  SDL_SetRenderDrawColor(ren, 255, 0, 0, 128);  // Rouge transparent
  SDL_RenderFillRect(ren, &highlight);
}

/* **************************************************************** */

bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
  if (e->type == SDL_QUIT) {
    return true;
  }

  int *values = (int *)env->background;
  int grid_x = values[0];
  int grid_y = values[1];
  int grid_size = values[2];
  int cell_size = values[3];
  int selected_x = values[4] % 5;
  int selected_y = values[4] / 5;

  /* Gestion du clic souris */
  if (e->type == SDL_MOUSEBUTTONDOWN) {
    SDL_Point mouse;
    SDL_GetMouseState(&mouse.x, &mouse.y);

    if (mouse.x >= grid_x && mouse.x < grid_x + grid_size &&
        mouse.y >= grid_y && mouse.y < grid_y + grid_size) {
      int cell_x = (mouse.x - grid_x) / cell_size;
      int cell_y = (mouse.y - grid_y) / cell_size;

      values[4] = cell_x + cell_y * 5;  // Stockage dans `Env_t`
    }
  }

  /* Gestion des touches du clavier */
  if (e->type == SDL_KEYDOWN) {
    switch (e->key.keysym.sym) {
      case SDLK_LEFT:
        if (selected_x > 0) values[4]--;
        break;
      case SDLK_RIGHT:
        if (selected_x < 4) values[4]++;
        break;
      case SDLK_UP:
        if (selected_y > 0) values[4] -= 5;
        break;
      case SDLK_DOWN:
        if (selected_y < 4) values[4] += 5;
        break;
      case SDLK_RETURN:
      case SDLK_SPACE:
        printf("Action sur la case (%d, %d)\n", values[4] % 5, values[4] / 5);
        break;
      case SDLK_ESCAPE:
        return true;
    }
  }

  return false;
}

/* **************************************************************** */

void clean(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  SDL_DestroyTexture(env->background);
  SDL_DestroyTexture(env->EMPTY);
  SDL_DestroyTexture(env->ENDPOINT);
  SDL_DestroyTexture(env->SEGMENT);
  SDL_DestroyTexture(env->CORNER);
  SDL_DestroyTexture(env->TEE);
  SDL_DestroyTexture(env->CROSS);
  free(env);
}

/* **************************************************************** */
