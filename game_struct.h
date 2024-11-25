#ifndef GAME_STRUCT_H
#define GAME_STRUCT_H

#include <stdbool.h>

struct game_s {
  shape* shapes;
  direction* orientations;
};

#endif