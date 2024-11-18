#include "game.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_struct.h"

game game_new_empty(void) {
  game g = malloc(sizeof(game));  // malloc of the structure
  if (g == NULL) {                // test of malloc
    fprintf(stderr, "not enough memory");
    exit(EXIT_FAILURE);
  }
  // same as allocation of 2D table
  g->grille = malloc(DEFAULT_SIZE * sizeof(int*));  // table of pointers
  if (g->grille == NULL) {                          // test of malloc
    fprintf(stderr, "not enough memory");
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    g->grille[i] = malloc(DEFAULT_SIZE * sizeof(int));

    if (g->grille[i] == NULL) {  // test of malloc
      fprintf(stderr, "not enough memory");
      exit(EXIT_FAILURE);
    }
    g->direction[i] = NORTH;    // initialising directions on NORTH
    g->orientation[i] = EMPTY;  // initialising shapes on EMPTY
  }

  return g;
}

game game_new(shape* shapes, direction* orientations) { return NULL; }

game game_copy(cgame g) { return NULL; }

bool game_equal(cgame g1, cgame g2, bool ignore_orientation) { return true; }

void game_delete(game g) {}

void game_set_piece_shape(game g, uint i, uint j, shape s) {}

void game_set_piece_orientation(game g, uint i, uint j, direction o) {}

shape game_get_piece_shape(cgame g, uint i, uint j) { return EMPTY; }

direction game_get_piece_orientation(cgame g, uint i, uint j) { return NORTH; }

void game_play_move(game g, uint i, uint j, int nb_quater_turns) {}

bool game_won(cgame g) { return true; }

void game_reset_orientation(game g) {}

void game_shuffle_orientation(game g) {}