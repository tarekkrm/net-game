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

game game_new_ext(uint nb_rows, uint nb_cols, shape* shapes,
                  direction* orientations, bool wrapping) {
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
    fprintf(stderr, "Error: Nothing to undo or invalid game.\n");
    return;
  }

  // Pop the last saved state from the undo stack
  shape* previous_shapes = (shape*)queue_pop_head(g->undo_stack);
  direction* previous_orientations = (direction*)queue_pop_head(g->undo_stack);

  if (!previous_shapes || !previous_orientations) {
    fprintf(stderr, "Error: Invalid state in undo_stack.\n");
    free(previous_shapes);
    free(previous_orientations);
    return;
  }

  // Save current state to redo stack
  shape* current_shapes = malloc(g->nb_rows * g->nb_cols * sizeof(shape));
  direction* current_orientations =
      malloc(g->nb_rows * g->nb_cols * sizeof(direction));

  if (!current_shapes || !current_orientations) {
    fprintf(stderr, "Error: Memory allocation failed in undo.\n");
    free(previous_shapes);
    free(previous_orientations);
    free(current_shapes);
    free(current_orientations);
    return;
  }

  // Copy current state into redo stack using loops
  for (uint i = 0; i < g->nb_rows * g->nb_cols; i++) {
    current_shapes[i] = g->shapes[i];
    current_orientations[i] = g->orientations[i];
  }

  queue_push_head(g->redo_stack, current_shapes);
  queue_push_head(g->redo_stack, current_orientations);

  // Restore previous state using loops
  for (uint i = 0; i < g->nb_rows * g->nb_cols; i++) {
    g->shapes[i] = previous_shapes[i];
    g->orientations[i] = previous_orientations[i];
  }

  // Free the memory of the popped state
  free(previous_shapes);
  free(previous_orientations);
}

void game_redo(game g) {
  if (!g || queue_is_empty(g->redo_stack)) {
    fprintf(stderr, "Erreur : rien à refaire ou jeu invalide.\n");
    return;
  }

  direction* redo_orientations = (direction*)queue_pop_head(g->redo_stack);
  shape* redo_shapes = (shape*)queue_pop_head(g->redo_stack);

  if (!redo_orientations || !redo_shapes) {
    fprintf(stderr, "Erreur : état invalide récupéré dans redo_stack.\n");
    free(redo_shapes);
    free(redo_orientations);
    return;
  }

  shape* current_shapes = malloc(g->nb_rows * g->nb_cols * sizeof(shape));
  direction* current_orientations =
      malloc(g->nb_rows * g->nb_cols * sizeof(direction));

  if (!current_shapes || !current_orientations) {
    fprintf(stderr, "Erreur :allocation mémoire échouée dans redo.\n");
    free(redo_shapes);
    free(redo_orientations);
    free(current_shapes);
    free(current_orientations);
    return;
  }

  for (uint i = 0; i < g->nb_rows * g->nb_cols; i++) {
    current_shapes[i] = g->shapes[i];
    current_orientations[i] = g->orientations[i];
  }

  queue_push_head(g->undo_stack, current_shapes);
  queue_push_head(g->undo_stack, current_orientations);

  for (uint i = 0; i < g->nb_rows * g->nb_cols; i++) {
    g->shapes[i] = redo_shapes[i];
    g->orientations[i] = redo_orientations[i];
  }

  free(redo_shapes);
  free(redo_orientations);
}