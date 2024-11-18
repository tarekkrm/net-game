#ifndef GAME_STRUCT_H
#define GAME_STRUCT_H

#include <stdbool.h>

struct game_s {
  int** grille;
  shape* orientation;
  direction* direction;
};

typedef struct game_s* game;
typedef const struct game_s* cgame;

#endif