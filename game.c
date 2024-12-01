#include "game.h"
#include "game_aux.h"


#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_struct.h"

game game_new_empty(void) {
  game g = malloc(sizeof(struct game_s));  // malloc of the structure
  if (g == NULL) {                         // test of malloc
    fprintf(stderr, "not enough memory");
    exit(EXIT_FAILURE);
  }
  // same as allocation of 2D table
  g->shapes = malloc(DEFAULT_SIZE * DEFAULT_SIZE *
                     sizeof(shape));  // table of pointers of shape
  if (g->shapes == NULL) {            // test of malloc
    fprintf(stderr, "not enough memory");
    exit(EXIT_FAILURE);
  }
  g->orientations = malloc(DEFAULT_SIZE * DEFAULT_SIZE * sizeof(direction));
  if (g->orientations == NULL) {  // test of malloc
    fprintf(stderr, "not enough memory");
  }

  for (uint i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++) {
    g->orientations[i] = NORTH;  // initialising directions on NORTH
    g->shapes[i] = EMPTY;        // initialising shapes on EMPTY
  }
  return g;
}

game game_new(shape* shapes, direction* orientations) {
  game g = game_new_empty();
  if (g == NULL) {
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }
  if (shapes == NULL) {
    for (uint i = 0; i < (DEFAULT_SIZE * DEFAULT_SIZE); i++) {
      g->shapes[i] = EMPTY;
    }
  } else {
    for (uint i = 0; i < (DEFAULT_SIZE * DEFAULT_SIZE); i++) {
      g->shapes[i] = shapes[i];
    }
  }
  if (orientations == NULL) {
    for (uint i = 0; i < (DEFAULT_SIZE * DEFAULT_SIZE); i++) {
      g->orientations[i] = NORTH;
    }
  } else {
    for (uint i = 0; i < (DEFAULT_SIZE * DEFAULT_SIZE); i++) {
      g->orientations[i] = orientations[i];
    }
  }
  return g;
}

game game_copy(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }
  game copy = game_new(NULL, NULL);
  for (uint i = 0; i < (DEFAULT_SIZE * DEFAULT_SIZE); i++) {
    copy->shapes[i] = g->shapes[i];
    copy->orientations[i] = g->orientations[i];
  }
  return copy;
}

bool game_equal(cgame g1, cgame g2, bool ignore_orientation) {
  if (g1 == NULL || g2 == NULL) {
    fprintf(stderr, "Invalid parameter  game g = game_new_empty();!\n");
    exit(EXIT_FAILURE);
  }

  uint size = DEFAULT_SIZE * DEFAULT_SIZE;

  if (ignore_orientation) {
    for (uint i = 0; i < size; i++) {
      if (g1->shapes[i] != g2->shapes[i]) {
        return false;
      }
    }
  } else {
    for (uint i = 0; i < size; i++) {
      if (g1->shapes[i] != g2->shapes[i] ||
          g1->orientations[i] != g2->orientations[i]) {
        return false;
      }
    }
  }
  return true;
}

void game_delete(game g) {
  if (g != NULL) {
    free(g->shapes);        // Free the array of shape pointers
    free(g->orientations);  // same thing^
    free(g);                // Free the game structure
  }
}

void game_set_piece_shape(game g, uint i, uint j, shape s) {
  if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }
  g->shapes[i * DEFAULT_SIZE + j] = s;
}

void game_set_piece_orientation(game g, uint i, uint j, direction o) {
  if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }
  g->orientations[i * DEFAULT_SIZE + j] = o;
}

shape game_get_piece_shape(cgame g, uint i, uint j) {
  if (g == NULL || g->shapes == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }
  return g->shapes[i * DEFAULT_SIZE + j];
}

direction game_get_piece_orientation(cgame g, uint i, uint j) {
if (g == NULL) {
        fprintf(stderr, "Error: game pointer is NULL!\n");
        exit(EXIT_FAILURE);
    }

    if (i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
        fprintf(stderr, "Error: Indices out of bounds (i=%u, j=%u) for DEFAULT_SIZE=%u.\n", i, j, DEFAULT_SIZE);
        exit(EXIT_FAILURE);
    }

    // Vérifie si le tableau des orientations est correctement initialisé
    if (g->orientations == NULL) {
        fprintf(stderr, "Error: Orientations array is NULL!\n");
        exit(EXIT_FAILURE);
    }

    // Renvoie l'orientation stockée
    return g->orientations[i * DEFAULT_SIZE + j];
}


void game_play_move(game g, uint i, uint j, int nb_quater_turns) {
  if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    fprintf(stderr, "Invalid parameter in game_play_move!\n");
    exit(EXIT_FAILURE);
  }
  direction current_orientation = game_get_piece_orientation(g, i, j);
  direction new_orientation = (current_orientation + nb_quater_turns) % 4;

  if (new_orientation < 0) {
    new_orientation += 4;
  }
  // Mettre à jour l'orientation de la pièce
  game_set_piece_orientation(g, i, j, new_orientation);
}


bool game_won(cgame g) { 
  if (g == NULL) {
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }
  return (game_is_well_paired(g) && game_is_connected(g)); 
}

void game_reset_orientation(game g) {
  if (g == NULL) {
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }
  int size = DEFAULT_SIZE * DEFAULT_SIZE;
  for (uint i = 0; i < size; i++) {
    uint ligne = i / DEFAULT_SIZE;
    uint colonne = i % DEFAULT_SIZE;
    game_set_piece_orientation(g, ligne, colonne, NORTH);
  }
}

void game_shuffle_orientation(game g) {
  if (g == NULL) {
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }

  int size = DEFAULT_SIZE * DEFAULT_SIZE;
  for (uint i = 0; i < size; i++) {
    direction random_orientation = (direction)(rand() % 4);
    uint ligne = i / DEFAULT_SIZE;
    uint colonne = i % DEFAULT_SIZE;
    game_set_piece_orientation(g, ligne, colonne, random_orientation);
  }
}