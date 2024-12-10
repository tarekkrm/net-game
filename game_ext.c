#include "game_ext.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_struct.h"

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping) {
    if (nb_rows < 1 || nb_rows > 10 || nb_cols < 1 || nb_cols > 10) {
        fprintf(stderr, "Invalid dimensions!\n");
        exit(EXIT_FAILURE);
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

game game_new_ext(uint nb_rows, uint nb_cols, shape* shapes, direction* orientations, bool wrapping) {
    if (nb_rows < 1 || nb_rows > 10 || nb_cols < 1 || nb_cols > 10) {
        fprintf(stderr, "Invalid dimensions!\n");
        exit(EXIT_FAILURE);
    }

    game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
    if (g == NULL){
        fprintf(stderr, "Not enough memory\n");
        exit(EXIT_FAILURE);
    }

    if(shapes != NULL){
      for (uint i = 0; i < nb_rows * nb_cols; i++) {
          g->shapes[i] = shapes[i];
      }
    }

    if(orientations != NULL){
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

void game_undo(game g) {}

void game_redo(game g) {}
