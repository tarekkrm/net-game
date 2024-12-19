#include "game_ext.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_struct.h"

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping) {
  if (nb_rows == 0 || nb_rows > 10 || nb_cols == 0 || nb_cols > 10) {
    fprintf(stderr, "Invalid dimensions!\n");
    return NULL;
  }

  game g = malloc(sizeof(struct game_s));  // Allouer la structure
  if (g == NULL) {
    fprintf(stderr, "Not enough memory\n");
    exit(EXIT_FAILURE);
  }
  // Allouer et initialiser les shapes
  g->shapes = malloc(nb_rows * nb_cols * sizeof(shape));
  if (g->shapes == NULL) {
    fprintf(stderr, "Not enough memory for shapes\n");
    free(g);
    exit(EXIT_FAILURE);
  }
  for (uint i = 0; i < nb_rows * nb_cols; i++) {
    g->shapes[i] = EMPTY;
  }

  // Allouer et initialiser les orientations
  g->orientations = malloc(nb_rows * nb_cols * sizeof(direction));
  if (g->orientations == NULL) {
    fprintf(stderr, "Not enough memory for orientations\n");
    free(g->shapes);
    free(g);
    exit(EXIT_FAILURE);
  }
  for (uint i = 0; i < nb_rows * nb_cols; i++) {
    g->orientations[i] = NORTH;
  }

  // Initialiser les piles undo/redo
  g->undo_stack = queue_new();
  if (g->undo_stack == NULL) {
    fprintf(stderr, "Not enough memory for undo_stack\n");
    free(g->shapes);
    free(g->orientations);
    free(g);
    exit(EXIT_FAILURE);
  }

  g->redo_stack = queue_new();
  if (g->redo_stack == NULL) {
    fprintf(stderr, "Not enough memory for redo_stack\n");
    queue_free(g->undo_stack);
    free(g->shapes);
    free(g->orientations);
    free(g);
    exit(EXIT_FAILURE);
  }

  // Initialiser les dimensions et le wrapping
  g->nb_rows = nb_rows;
  g->nb_cols = nb_cols;
  g->wrapping = wrapping;

  return g;
}

game game_new_ext(uint nb_rows, uint nb_cols, shape *shapes,
                  direction *orientations, bool wrapping) {
  if (nb_rows == 0 || nb_rows > 10 || nb_cols == 0 || nb_cols > 10) {
    fprintf(stderr, "Invalid dimensions!\n");
    return NULL;
  }

  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
  if (g == NULL) {
    fprintf(stderr, "Not enough memory\n");
    exit(EXIT_FAILURE);
  }

  if (shapes != NULL) {
    for (uint i = 0; i < nb_rows * nb_cols; i++) {
      g->shapes[i] = shapes[i];
    }
  }

  if (orientations != NULL) {
    for (uint i = 0; i < nb_rows * nb_cols; i++) {
      g->orientations[i] = orientations[i];
    }
  }

  return g;
}

uint game_nb_rows(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }
  return g->nb_rows;
}

uint game_nb_cols(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }
  return g->nb_cols;
}

bool game_is_wrapping(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }
  return g->wrapping;
}

void game_undo(game g) {
  if (!g || queue_is_empty(g->undo_stack)) {
    fprintf(stderr, "Erreur : rien à annuler ou jeu invalide.\n");
    return;
  }

  // Récupérer les informations depuis undo_stack
  uint *stored_j = queue_pop_head(g->undo_stack);
  uint *stored_i = queue_pop_head(g->undo_stack);
  direction *previous_orientation = queue_pop_head(g->undo_stack);

  if (!stored_i || !stored_j || !previous_orientation) {
    fprintf(stderr, "Erreur : données manquantes dans undo_stack.\n");
    exit(EXIT_FAILURE);
  }

  // Sauvegarder l'état actuel dans redo_stack
  uint *redo_i = malloc(sizeof(uint));
  uint *redo_j = malloc(sizeof(uint));
  direction *redo_orientation = malloc(sizeof(direction));

  if (!redo_i || !redo_j || !redo_orientation) {
    fprintf(stderr, "Erreur : allocation mémoire échouée dans undo.\n");
    exit(EXIT_FAILURE);
  }

  *redo_i = *stored_i;
  *redo_j = *stored_j;
  *redo_orientation = game_get_piece_orientation(g, *stored_i, *stored_j);

  queue_push_head(g->redo_stack, redo_j);
  queue_push_head(g->redo_stack, redo_i);
  queue_push_head(g->redo_stack, redo_orientation);

  // Restaurer l'état précédent
  game_set_piece_orientation(g, *stored_i, *stored_j, *previous_orientation);

  // Libérer les données récupérées depuis undo_stack
  free(stored_i);
  free(stored_j);
  free(previous_orientation);
}

void game_redo(game g) {
  if (!g || queue_is_empty(g->redo_stack)) {
    fprintf(stderr, "Erreur : rien à refaire ou jeu invalide.\n");
    return;
  }

  // Récupérer les informations depuis redo_stack
  uint *stored_j = queue_pop_head(g->redo_stack);
  uint *stored_i = queue_pop_head(g->redo_stack);
  direction *next_orientation = queue_pop_head(g->redo_stack);

  if (!stored_i || !stored_j || !next_orientation) {
    fprintf(stderr, "Erreur : données manquantes dans redo_stack.\n");
    exit(EXIT_FAILURE);
  }

  // Sauvegarder l'état actuel dans undo_stack
  uint *undo_i = malloc(sizeof(uint));
  uint *undo_j = malloc(sizeof(uint));
  direction *undo_orientation = malloc(sizeof(direction));

  if (!undo_i || !undo_j || !undo_orientation) {
    fprintf(stderr, "Erreur : allocation mémoire échouée dans redo.\n");
    exit(EXIT_FAILURE);
  }

  *undo_i = *stored_i;
  *undo_j = *stored_j;
  *undo_orientation = game_get_piece_orientation(g, *stored_i, *stored_j);

  queue_push_head(g->undo_stack, undo_j);
  queue_push_head(g->undo_stack, undo_i);
  queue_push_head(g->undo_stack, undo_orientation);

  // Restaurer l'état suivant
  game_set_piece_orientation(g, *stored_i, *stored_j, *next_orientation);

  // Libérer les données récupérées depuis redo_stack
  free(stored_i);
  free(stored_j);
  free(next_orientation);
}
