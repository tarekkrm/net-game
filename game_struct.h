  #ifndef GAME_STRUCT_H
  #define GAME_STRUCT_H
  #include <stdbool.h>

  #include "game.h"
  #include "queue.h"

  struct game_s {
    shape* shapes;
    direction* orientations;
    uint nb_rows;
    uint nb_cols;
    bool wrapping;
    queue* undo_stack;  // Pile des coups joués (pour undo)
    queue* redo_stack;  // Pile des coups annulés (pour redo)
  };

  #endif
