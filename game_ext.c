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
        fprintf(stderr, "Nothing to undo or invalid game state.\n");
        return;
    }

    // Récupérer l'état précédent depuis undo_stack
    uint* stored_j = queue_pop_head(g->undo_stack);
    uint* stored_i = queue_pop_head(g->undo_stack);
    direction* stored_orientation = queue_pop_head(g->undo_stack);

    if (!stored_i || !stored_j || !stored_orientation) {
        fprintf(stderr, "Error: Corrupted undo_stack state.\n");
        exit(EXIT_FAILURE);
    }

    // Sauvegarder l'état actuel dans redo_stack
    direction* current_orientation = malloc(sizeof(direction));
    uint* current_i = malloc(sizeof(uint));
    uint* current_j = malloc(sizeof(uint));

    if (!current_orientation || !current_i || !current_j) {
        fprintf(stderr, "Memory allocation failed in game_undo!\n");
        exit(EXIT_FAILURE);
    }

    *current_orientation = game_get_piece_orientation(g, *stored_i, *stored_j);
    *current_i = *stored_i;
    *current_j = *stored_j;

    queue_push_head(g->redo_stack, current_orientation);
    queue_push_head(g->redo_stack, current_i);
    queue_push_head(g->redo_stack, current_j);

    // Appliquer l'état précédent
    game_set_piece_orientation(g, *stored_i, *stored_j, *stored_orientation);

    printf("DEBUG: Undo move (%u, %u) -> Restored orientation: %d\n", *stored_i, *stored_j, *stored_orientation);
    printf("DEBUG: Undo stack size: %d\n", queue_length(g->undo_stack));
    printf("DEBUG: Redo stack size: %d\n", queue_length(g->redo_stack));

    // Libérer la mémoire des éléments récupérés
    free(stored_orientation);
    free(stored_i);
    free(stored_j);
}

void game_redo(game g) {
    if (!g || queue_is_empty(g->redo_stack)) {
        fprintf(stderr, "Nothing to redo or invalid game state.\n");
        return;
    }

    // Récupérer l'état précédent depuis redo_stack
    uint* stored_j = queue_pop_head(g->redo_stack);
    uint* stored_i = queue_pop_head(g->redo_stack);
    direction* stored_orientation = queue_pop_head(g->redo_stack);

    if (!stored_i || !stored_j || !stored_orientation) {
        fprintf(stderr, "Error: Corrupted redo_stack state.\n");
        exit(EXIT_FAILURE);
    }

    // Sauvegarder l'état actuel dans undo_stack
    direction* current_orientation = malloc(sizeof(direction));
    uint* current_i = malloc(sizeof(uint));
    uint* current_j = malloc(sizeof(uint));

    if (!current_orientation || !current_i || !current_j) {
        fprintf(stderr, "Memory allocation failed in game_redo!\n");
        exit(EXIT_FAILURE);
    }

    *current_orientation = game_get_piece_orientation(g, *stored_i, *stored_j);
    *current_i = *stored_i;
    *current_j = *stored_j;

    queue_push_head(g->undo_stack, current_orientation);
    queue_push_head(g->undo_stack, current_i);
    queue_push_head(g->undo_stack, current_j);

    // Appliquer l'état restauré
    game_set_piece_orientation(g, *stored_i, *stored_j, *stored_orientation);

    printf("DEBUG: Redo move (%u, %u) -> Restored orientation: %d\n", *stored_i, *stored_j, *stored_orientation);
    printf("DEBUG: Undo stack size: %d\n", queue_length(g->undo_stack));
    printf("DEBUG: Redo stack size: %d\n", queue_length(g->redo_stack));

    // Libérer la mémoire des éléments récupérés
    free(stored_orientation);
    free(stored_i);
    free(stored_j);
}

