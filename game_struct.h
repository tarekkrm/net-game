#ifndef GAME_STRUCT_H
#define GAME_STRUCT_H
#include <stdbool.h>

#include "game.h"

struct game_s {
  shape* shapes;
  direction* orientations;
  uint nb_rows;
  uint nb_cols;
  bool wrapping;
  deque_t* undo_stack;        // Pile des coups joués (pour undo)
  deque_t* redo_stack;        // Pile des coups annulés (pour redo)
};

#endif
