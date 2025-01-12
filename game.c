#include "game.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_aux.h"
#include "game_struct.h"

game game_new_empty(void) {
  // Allocation de la structure principale
  game g = malloc(sizeof(struct game_s));  // malloc de la structure
  if (g == NULL) {
    fprintf(stderr, "Not enough memory\n");
    exit(EXIT_FAILURE);
  }

  // Allocation pour la grille de shapes
  g->shapes = malloc(DEFAULT_SIZE * DEFAULT_SIZE * sizeof(shape));
  if (g->shapes == NULL) {
    fprintf(stderr, "Not enough memory\n");
    free(g);  // Libérer la mémoire déjà allouée
    exit(EXIT_FAILURE);
  }

  // Allocation pour la grille d'orientations
  g->orientations = malloc(DEFAULT_SIZE * DEFAULT_SIZE * sizeof(direction));
  if (g->orientations == NULL) {
    fprintf(stderr, "Not enough memory\n");
    free(g->shapes);
    free(g);
    exit(EXIT_FAILURE);
  }

  // Initialisation des cases de la grille
  for (uint i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++) {
    g->shapes[i] = EMPTY;
    g->orientations[i] = NORTH;
  }

  // Initialisation des dimensions par défaut
  g->nb_rows = DEFAULT_SIZE;
  g->nb_cols = DEFAULT_SIZE;

  // Initialisation du wrapping (par défaut : false)
  g->wrapping = false;

  // Initialisation des piles undo/redo
  g->undo_stack = queue_new();  // Allocation de la pile undo
  if (g->undo_stack == NULL) {
    fprintf(stderr, "Not enough memory for undo_stack\n");
    free(g->shapes);
    free(g->orientations);
    free(g);
    exit(EXIT_FAILURE);
  }

  g->redo_stack = queue_new();  // Allocation de la pile redo
  if (g->redo_stack == NULL) {
    fprintf(stderr, "Not enough memory for redo_stack\n");
    queue_free(g->undo_stack);
    free(g->shapes);
    free(g->orientations);
    free(g);
    exit(EXIT_FAILURE);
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
  uint size = g->nb_rows * g->nb_cols;

  for (uint i = 0; i < size; i++) {
    copy->shapes[i] = g->shapes[i];
    copy->orientations[i] = g->orientations[i];
  }

  copy->nb_rows = g->nb_rows;
  copy->nb_cols = g->nb_cols;
  copy->wrapping = g->wrapping;

  return copy;
}

bool game_equal(cgame g1, cgame g2, bool ignore_orientation) {
  if (g1 == NULL || g2 == NULL) {
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }

  if (g1->nb_rows != g2->nb_rows || g1->nb_cols != g2->nb_cols ||
      g1->wrapping != g2->wrapping) {
    return false;
  }

  uint size = g1->nb_rows * g1->nb_cols;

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
  if (!g) return;

  // Libérer les piles undo_stack et redo_stack
  while (!queue_is_empty(g->undo_stack)) {
    shape* shapes = queue_pop_head(g->undo_stack);
    direction* orientations = queue_pop_head(g->undo_stack);
    free(shapes);
    free(orientations);
  }

  while (!queue_is_empty(g->redo_stack)) {
    shape* shapes = queue_pop_head(g->redo_stack);
    direction* orientations = queue_pop_head(g->redo_stack);
    free(shapes);
    free(orientations);
  }

  queue_free(g->undo_stack);
  queue_free(g->redo_stack);

  free(g->shapes);
  free(g->orientations);
  free(g);
}

void game_set_piece_shape(game g, uint i, uint j, shape s) {
  if (g == NULL) {
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }

  if (g->wrapping) {
    i = (i + g->nb_rows) % g->nb_rows;
    j = (j + g->nb_cols) % g->nb_cols;
  } else if (i >= g->nb_rows || j >= g->nb_cols) {
    fprintf(stderr, "Index out of bounds!\n");
    exit(EXIT_FAILURE);
  }
  g->shapes[i * g->nb_cols + j] = s;
}

void game_set_piece_orientation(game g, uint i, uint j, direction o) {
  if (g == NULL) {
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }

  if (g->wrapping) {
    i = (i + g->nb_rows) % g->nb_rows;
    j = (j + g->nb_cols) % g->nb_cols;
  } else if (i >= g->nb_rows || j >= g->nb_cols) {
    fprintf(stderr, "Index out of bounds!\n");
    exit(EXIT_FAILURE);
  }
  g->orientations[i * g->nb_cols + j] = o;
}

shape game_get_piece_shape(cgame g, uint i, uint j) {
  if (g == NULL || g->shapes == NULL) {
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }

  if (g->wrapping) {
    i = (i + g->nb_rows) % g->nb_rows;
    j = (j + g->nb_cols) % g->nb_cols;
  } else if (i >= g->nb_rows || j >= g->nb_cols) {
    fprintf(stderr, "Index out of bounds!\n");
    exit(EXIT_FAILURE);
  }

  return g->shapes[i * g->nb_cols + j];
}

direction game_get_piece_orientation(cgame g, uint i, uint j) {
  if (g == NULL || g->orientations == NULL) {
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }

  if (g->wrapping) {
    i = (i + g->nb_rows) % g->nb_rows;
    j = (j + g->nb_cols) % g->nb_cols;
  } else if (i >= g->nb_rows || j >= g->nb_cols) {
    fprintf(stderr, "Index out of bounds!\n");
    exit(EXIT_FAILURE);
  }

  return g->orientations[i * g->nb_cols + j];
}

void game_play_move(game g, uint row, uint col, int rotations) {
  if (!g || row >= g->nb_rows || col >= g->nb_cols) {
    fprintf(stderr, "Erreur : Paramètres invalides pour game_play_move.\n");
    return;
  }

  // Sauvegarder l'état actuel dans undo_stack
  shape* saved_shapes = malloc(g->nb_rows * g->nb_cols * sizeof(shape));
  direction* saved_orientations =
      malloc(g->nb_rows * g->nb_cols * sizeof(direction));

  if (!saved_shapes || !saved_orientations) {
    fprintf(stderr,
            "Erreur : allocation mémoire échouée dans game_play_move.\n");
    free(saved_shapes);
    free(saved_orientations);
    return;
  }

  for (uint i = 0; i < g->nb_rows * g->nb_cols; i++) {
    saved_shapes[i] = g->shapes[i];
    saved_orientations[i] = g->orientations[i];
  }

  queue_push_head(g->undo_stack, saved_shapes);
  queue_push_head(g->undo_stack, saved_orientations);

  // Appliquer les rotations
  g->orientations[row * g->nb_cols + col] =
      (g->orientations[row * g->nb_cols + col] + rotations) % NB_DIRS;

  // Vider la redo_stack car un nouveau mouvement invalide les états redo
  while (!queue_is_empty(g->redo_stack)) {
    free(queue_pop_head(g->redo_stack));  // Libérer les orientations
    free(queue_pop_head(g->redo_stack));  // Libérer les shapes
  }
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
  int size = g->nb_cols * g->nb_rows;
  for (uint i = 0; i < size; i++) {
    uint ligne = i / g->nb_cols;
    uint colonne = i % g->nb_cols;
    game_set_piece_orientation(g, ligne, colonne, NORTH);
  }
}

void game_shuffle_orientation(game g) {
  if (g == NULL) {
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }

  int size = g->nb_cols * g->nb_rows;
  for (uint i = 0; i < size; i++) {
    direction random_orientation = (direction)(rand() % 4);
    uint ligne = i / g->nb_cols;
    uint colonne = i % g->nb_cols;
    game_set_piece_orientation(g, ligne, colonne, random_orientation);
  }
}