#ifndef GAME_STRUCT_H
#define GAME_STRUCT_H
#include <stdbool.h>

#include "game.h"

struct game_s {
  shape* shapes;
  direction* orientations;
};

#endif
