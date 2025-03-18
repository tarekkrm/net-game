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
  env->background = IMG_LoadTexture(ren, BACKGROUND);
  if (!env->background) ERROR("IMG_LoadTexture: %s\n", BACKGROUND);

  return env;
}

/* **************************************************************** */

void render(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  /* PUT YOUR CODE HERE TO RENDER TEXTURES, ... */
  // SDL_Rect rect;
  int w, h;
  SDL_GetWindowSize(win, &w, &h);
  SDL_SetWindowResizable(win, SDL_TRUE);
  /* render background texture */
  SDL_RenderCopy(ren, env->background, NULL, NULL);         /* stretch it */
  SDL_SetRenderDrawColor(ren, 255, 0, 0, SDL_ALPHA_OPAQUE); /* red */
  int x1 = w / 8;
  int y1 = h / 4;
  int x2 = 510;
  int y2 = h / 4;

  for (int i = 0; i < 5; i++) {
    SDL_RenderDrawLine(ren, x1, y1, x2, y2);
    y1 += 100;
    y2 += 100;
  }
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
