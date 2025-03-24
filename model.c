// SDL2 Demo by aurelien.esnard@u-bordeaux.fr

#include "model.h"

#include <SDL.h>
#include <SDL_image.h>  // required to load transparent texture from PNG
#include <SDL_ttf.h>    // required to use TTF fonts
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

/* **************************************************************** */

#define BACKGROUND "res/background.png"
#define PATH_ENDPOINT "res/endpoint.png"
#define PATH_SEGMENT "res/segment.png"
#define PATH_CORNER "res/corner.png"
#define PATH_TEE "res/tee.png"
#define PATH_CROSS "res/cross.png"

struct Env_t {
  SDL_Texture *background;
  SDL_Texture *EMPTY;
  SDL_Texture *ENDPOINT;
  SDL_Texture *SEGMENT;
  SDL_Texture *CORNER;
  SDL_Texture *TEE;
  SDL_Texture *CROSS;
  game game;               // Instance du jeu
  SDL_Texture **textures;  // Tableau de textures
  int win_w, win_h;        // Dimensions de la fenêtre
  int cell_w, cell_h;      // Dimensions d'une cellule
  int grid_x, grid_y;      // position d'origine de la grille (en pixels)
};

/* **************************************************************** */

Env *init(SDL_Window *win, SDL_Renderer *ren, int argc, char *argv[]) {
  Env *env = malloc(sizeof(struct Env_t));
  if (!env) ERROR("Erreur allocation mémoire pour Env");

  // Charger la grille du jeu
  if (argc > 1)
    env->game = game_load(argv[1]);
  else
    env->game = game_default();

  // Dimensions fenêtre
  SDL_GetWindowSize(win, &env->win_w, &env->win_h);

  int cols = game_nb_cols(env->game);
  int rows = game_nb_rows(env->game);

  // Taille de chaque cellule
  env->cell_w = env->win_w / cols;
  env->cell_h = env->win_h / rows;

  // Calcul de la taille de la grille affichée
  int grid_width = env->cell_w * cols;
  int grid_height = env->cell_h * rows;

  // Centrage de la grille
  env->grid_x = (env->win_w - grid_width) / 2;
  env->grid_y = (env->win_h - grid_height) / 2;

  // Chargement des textures
  env->background = IMG_LoadTexture(ren, BACKGROUND);
  env->ENDPOINT = IMG_LoadTexture(ren, PATH_ENDPOINT);
  env->SEGMENT = IMG_LoadTexture(ren, PATH_SEGMENT);
  env->CORNER = IMG_LoadTexture(ren, PATH_CORNER);
  env->TEE = IMG_LoadTexture(ren, PATH_TEE);
  env->CROSS = IMG_LoadTexture(ren, PATH_CROSS);

  if (!env->ENDPOINT)
    fprintf(stderr, "Erreur chargement ENDPOINT: %s\n", SDL_GetError());
  if (!env->SEGMENT)
    fprintf(stderr, "Erreur chargement SEGMENT: %s\n", SDL_GetError());
  if (!env->CORNER)
    fprintf(stderr, "Erreur chargement CORNER: %s\n", SDL_GetError());
  if (!env->TEE) fprintf(stderr, "Erreur chargement TEE: %s\n", SDL_GetError());
  if (!env->CROSS)
    fprintf(stderr, "Erreur chargement CROSS: %s\n", SDL_GetError());

  if (!env->ENDPOINT || !env->SEGMENT || !env->CORNER || !env->TEE ||
      !env->CROSS) {
    ERROR("Erreur chargement des textures SDL");
  }

  return env;
}

/* **************************************************************** */

SDL_Texture *get_texture_from_shape(Env *env, shape s) {
  switch (s) {
    case ENDPOINT:
      return env->ENDPOINT;
    case SEGMENT:
      return env->SEGMENT;
    case CORNER:
      return env->CORNER;
    case TEE:
      return env->TEE;
    case CROSS:
      return env->CROSS;
    default:
      return NULL;
  }
}

void render(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  // Obtenir dimensions actuelles de la fenêtre
  SDL_GetWindowSize(win, &env->win_w, &env->win_h);

  int cols = game_nb_cols(env->game);
  int rows = game_nb_rows(env->game);

  // Taille max possible pour une cellule, en gardant la grille entière visible
  int max_cell_w = env->win_w / cols;
  int max_cell_h = env->win_h / rows;

  // On choisit la taille carrée la plus petite pour éviter le débordement
  int cell_size = (max_cell_w < max_cell_h) ? max_cell_w : max_cell_h;

  env->cell_w = cell_size;
  env->cell_h = cell_size;

  // Taille réelle de la grille
  int grid_width = env->cell_w * cols;
  int grid_height = env->cell_h * rows;

  // Calcul du centrage
  env->grid_x = (env->win_w - grid_width) / 2;
  env->grid_y = (env->win_h - grid_height) / 2;

  (void)win;  // On ignore win si on ne l'utilise pas directement

  SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);  // fond noir
  SDL_RenderClear(ren);

  // Affichage du fond
  if (env->background) {
    SDL_RenderCopy(ren, env->background, NULL, NULL);
  }

  // Affichage des pièces
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < cols; ++j) {
      shape s = game_get_piece_shape(env->game, i, j);

      if (s == EMPTY) continue;

      SDL_Texture *tex = get_texture_from_shape(env, s);

      SDL_Rect dst = {env->grid_x + j * env->cell_w,
                      env->grid_y + i * env->cell_h, env->cell_w, env->cell_h};

      if (tex) SDL_RenderCopy(ren, tex, NULL, &dst);
    }
  }

  // Quadrillage
  SDL_SetRenderDrawColor(ren, 200, 200, 200, 255);  // gris clair
  int thickness = 6;                                // Épaisseur désirée

  for (int x = 0; x <= cols; ++x) {
    int x_pos = env->grid_x + x * env->cell_w;
    SDL_Rect line = {x_pos - thickness / 2, env->grid_y, thickness,
                     rows * env->cell_h};
    SDL_RenderFillRect(ren, &line);
  }

  for (int y = 0; y <= rows; ++y) {
    int y_pos = env->grid_y + y * env->cell_h;
    SDL_Rect line = {env->grid_x, y_pos - thickness / 2, cols * env->cell_w,
                     thickness};
    SDL_RenderFillRect(ren, &line);
  }

  SDL_RenderPresent(ren);
}

/* **************************************************************** */

bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
  (void)win;
  (void)ren;

  if (e->type == SDL_QUIT) {
    return true;
  }

  int cols = game_nb_cols(env->game);
  int rows = game_nb_rows(env->game);

  static int selected_x = 0;
  static int selected_y = 0;

  /* Gestion du clic souris */
  if (e->type == SDL_MOUSEBUTTONDOWN) {
    SDL_Point mouse;
    SDL_GetMouseState(&mouse.x, &mouse.y);

    if (mouse.x >= env->grid_x && mouse.x < env->grid_x + cols * env->cell_w &&
        mouse.y >= env->grid_y && mouse.y < env->grid_y + rows * env->cell_h) {
      selected_x = (mouse.x - env->grid_x) / env->cell_w;
      selected_y = (mouse.y - env->grid_y) / env->cell_h;

      printf("Clic sur la case (%d, %d)\n", selected_x, selected_y);
    }
  }

  /* Gestion des touches du clavier */
  if (e->type == SDL_KEYDOWN) {
    switch (e->key.keysym.sym) {
      case SDLK_LEFT:
        if (selected_x > 0) selected_x--;
        break;
      case SDLK_RIGHT:
        if (selected_x < cols - 1) selected_x++;
        break;
      case SDLK_UP:
        if (selected_y > 0) selected_y--;
        break;
      case SDLK_DOWN:
        if (selected_y < rows - 1) selected_y++;
        break;
      case SDLK_RETURN:
      case SDLK_SPACE:
        printf("Action sur la case (%d, %d)\n", selected_x, selected_y);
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
  SDL_DestroyTexture(env->ENDPOINT);
  SDL_DestroyTexture(env->SEGMENT);
  SDL_DestroyTexture(env->CORNER);
  SDL_DestroyTexture(env->TEE);
  SDL_DestroyTexture(env->CROSS);
  game_delete(env->game);
  free(env);
}

/* **************************************************************** */
