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
        fprintf(stderr, "Erreur : rien à annuler ou jeu invalide.\n");
        return;
    }

    printf("Undo : Longueur undo_stack avant pop : %d\n", queue_length(g->undo_stack));

    // Récupérer l'état précédent
    direction* previous_orientations = (direction*)queue_pop_head(g->undo_stack);
    shape* previous_shapes = (shape*)queue_pop_head(g->undo_stack);

    if (!previous_orientations || !previous_shapes) {
        fprintf(stderr, "Erreur : état invalide récupéré dans undo_stack.\n");
        exit(EXIT_FAILURE);
    }

    // Sauvegarder l'état actuel dans redo_stack
    shape* current_shapes = malloc(g->nb_rows * g->nb_cols * sizeof(shape));
    direction* current_orientations = malloc(g->nb_rows * g->nb_cols * sizeof(direction));

    if (!current_shapes || !current_orientations) {
        fprintf(stderr, "Erreur : allocation mémoire échouée dans undo.\n");
        free(previous_shapes);
        free(previous_orientations);
        exit(EXIT_FAILURE);
    }

    memcpy(current_shapes, g->shapes, g->nb_rows * g->nb_cols * sizeof(shape));
    memcpy(current_orientations, g->orientations, g->nb_rows * g->nb_cols * sizeof(direction));

    queue_push_head(g->redo_stack, current_shapes);
    queue_push_head(g->redo_stack, current_orientations);

    printf("Undo : Longueur redo_stack après push : %d\n", queue_length(g->redo_stack));

    // Restaurer l'état précédent
    memcpy(g->shapes, previous_shapes, g->nb_rows * g->nb_cols * sizeof(shape));
    memcpy(g->orientations, previous_orientations, g->nb_rows * g->nb_cols * sizeof(direction));

    // Libérer la mémoire des états restaurés
    free(previous_shapes);
    free(previous_orientations);

    printf("Undo : Succès. Longueur undo_stack après pop : %d\n", queue_length(g->undo_stack));
}


void game_redo(game g) {
    if (!g || queue_is_empty(g->redo_stack)) {
        fprintf(stderr, "Erreur : rien à refaire ou jeu invalide.\n");
        return;
    }

    printf("Redo : Longueur redo_stack avant pop : %d\n", queue_length(g->redo_stack));

    // Récupérer l'état à restaurer
    direction* redo_orientations = (direction*)queue_pop_head(g->redo_stack);
    shape* redo_shapes = (shape*)queue_pop_head(g->redo_stack);

    if (!redo_orientations || !redo_shapes) {
        fprintf(stderr, "Erreur : état invalide récupéré dans redo_stack.\n");
        exit(EXIT_FAILURE);
    }

    // Sauvegarder l'état actuel dans undo_stack
    shape* current_shapes = malloc(g->nb_rows * g->nb_cols * sizeof(shape));
    direction* current_orientations = malloc(g->nb_rows * g->nb_cols * sizeof(direction));

    if (!current_shapes || !current_orientations) {
        fprintf(stderr, "Erreur : allocation mémoire échouée dans redo.\n");
        free(redo_shapes);
        free(redo_orientations);
        exit(EXIT_FAILURE);
    }

    memcpy(current_shapes, g->shapes, g->nb_rows * g->nb_cols * sizeof(shape));
    memcpy(current_orientations, g->orientations, g->nb_rows * g->nb_cols * sizeof(direction));

    queue_push_head(g->undo_stack, current_shapes);
    queue_push_head(g->undo_stack, current_orientations);

    printf("Redo : Longueur undo_stack après push : %d\n", queue_length(g->undo_stack));

    // Restaurer l'état depuis redo_stack
    memcpy(g->shapes, redo_shapes, g->nb_rows * g->nb_cols * sizeof(shape));
    memcpy(g->orientations, redo_orientations, g->nb_rows * g->nb_cols * sizeof(direction));

    // Libérer la mémoire des états restaurés
    free(redo_shapes);
    free(redo_orientations);

    printf("Redo : Succès. Longueur redo_stack après pop : %d\n", queue_length(g->redo_stack));
}
