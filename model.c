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

  /* Chargement du fond */
  env->background = IMG_LoadTexture(ren, BACKGROUND);
  if (!env->background) ERROR("IMG_LoadTexture: %s\n", BACKGROUND);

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
  /* Récupérer la taille actuelle de la fenêtre */
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  /* Effacer l'écran */
  SDL_SetRenderDrawColor(ren, 255, 255, 255, SDL_ALPHA_OPAQUE);  // Fond blanc
  SDL_RenderClear(ren);

  /* Afficher l'image de fond si nécessaire */
  SDL_RenderCopy(ren, env->background, NULL, NULL);

  /* Définir les dimensions de la grille */
  int rows = 5, cols = 5;
  int grid_size = (w < h) ? w * 0.8 : h * 0.8;  // Taille max de la grille (80%
                                                // de la plus petite dimension)
  int cell_size = grid_size / rows;             // Chaque cellule est un carré

  /* Calculer la position pour centrer la grille */
  int grid_x = (w - grid_size) / 2;
  int grid_y = (h - grid_size) / 2;

  /* Définir la couleur de la grille */
  SDL_SetRenderDrawColor(ren, 50, 50, 50, SDL_ALPHA_OPAQUE);  // Gris foncé

  /* Dessiner les lignes horizontales */
  for (int i = 0; i <= rows; i++) {
    int y = grid_y + i * cell_size;
    SDL_RenderDrawLine(ren, grid_x, y, grid_x + grid_size, y);
  }

  /* Dessiner les lignes verticales */
  for (int j = 0; j <= cols; j++) {
    int x = grid_x + j * cell_size;
    SDL_RenderDrawLine(ren, x, grid_y, x, grid_y + grid_size);
  }

  /* Mettre à jour l'affichage */
  SDL_RenderPresent(ren);
}

/* **************************************************************** */

bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
  if (e->type == SDL_QUIT) {
    return true;
  }

  return false;
}

/* **************************************************************** */

void clean(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  /* PUT YOUR CODE HERE TO CLEAN MEMORY */
  SDL_DestroyTexture(env->background);

  free(env);
}

/* **************************************************************** */
