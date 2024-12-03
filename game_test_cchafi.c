#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"

bool test_dummy() { return true; }

bool test_get_piece_shape() {
  game g = game_new_empty();
  if (!g) return false;

  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY) {
        game_delete(g);
        return false;
      }
    }
  }

  game_delete(g);
  return true;
}

bool test_reset_orientation() {
  game g = game_new_empty();
  if (!g) return false;

  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_orientation(g, i, j, (direction)(i + j) % NB_DIRS);
    }
  }

  game_reset_orientation(g);

  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_orientation(g, i, j) != NORTH) {
        game_delete(g);
        return false;
      }
    }
  }

  game_delete(g);
  return true;
}
bool test_check_edge() {
   game g = game_new_empty();
    if (!g) return false;

    // Cas 1 : Deux pièces adjacentes avec des demi-arêtes correspondantes
    game_set_piece_shape(g, 0, 0, SEGMENT);
    game_set_piece_orientation(g, 0, 0, EAST);
    game_set_piece_shape(g, 0, 1, SEGMENT);
    game_set_piece_orientation(g, 0, 1, WEST);

    if (game_check_edge(g, 0, 0, EAST) != MATCH) {
        printf("Erreur : Cas 1, arêtes correspondantes non détectées.\n");
        game_delete(g);
        return false;
    }

    // Cas 2 : Deux pièces adjacentes avec des demi-arêtes non correspondantes
    game_set_piece_shape(g, 1, 0, SEGMENT);
    game_set_piece_orientation(g, 1, 0, EAST);
    game_set_piece_shape(g, 1, 1, ENDPOINT);
    game_set_piece_orientation(g, 1, 1, SOUTH);

    if (game_check_edge(g, 1, 0, EAST) != MISMATCH) {
        printf("Erreur : Cas 2, mismatch non détecté.\n");
        game_delete(g);
        return false;
    }

    // Cas 3 : Une case sans demi-arête dans la direction donnée
    if (game_check_edge(g, 2, 2, NORTH) != NOEDGE) {
        printf("Erreur : Cas 3, NOEDGE non détecté pour une case vide.\n");
        game_delete(g);
        return false;
    }

    // Cas 4 : Vérifier une direction sans case adjacente (bord du plateau)
    if (game_check_edge(g, 0, 0, NORTH) != NOEDGE) {
        printf("Erreur : Cas 4, NOEDGE non détecté pour une case sans voisin.\n");
        game_delete(g);
        return false;
    }

    game_delete(g);
    return true;
}
bool test_has_half_edge() {
  game g = game_default();

  if (g == NULL) {
    return false;
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      bool has_any_edge = game_has_half_edge(g, i, j, NORTH) ||
                          game_has_half_edge(g, i, j, EAST) ||
                          game_has_half_edge(g, i, j, SOUTH) ||
                          game_has_half_edge(g, i, j, WEST);

      shape s = game_get_piece_shape(g, i, j);
      if (s == EMPTY && has_any_edge) {
        game_delete(g);
        return false;
      }
      if (s != EMPTY && !has_any_edge) {
        game_delete(g);
        return false;
      }
    }
  }
  game_delete(g);
  return true;
}
bool test_print() {
  game g = game_new_empty();
  if (!g) return false;

  game_print(g);

  game_delete(g);
  return true;
}
bool test_game_default(void) {
  game g = game_default();
  if (g == NULL) return false;

  if (DEFAULT_SIZE != 5) {
    game_delete(g);
    return false;
  }

  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(g, i, j) == EMPTY) {
        game_delete(g);
        return false;
      }
    }
  }

  game_delete(g);
  return true;
}
bool test_default_solution() {
  game g = game_default_solution();
  if (!g) return false;

  if (!game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }

  if (!game_is_connected(g)) {
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}
bool test_get_ajacent_square(void) {
  game g = game_new_empty();
  if (g == NULL) return false;

  uint i_next, j_next;

  bool test1 = game_get_ajacent_square(g, 0, 0, EAST, &i_next, &j_next) &&
               (i_next == 0 && j_next == 1);
  bool test2 = game_get_ajacent_square(g, 1, 1, SOUTH, &i_next, &j_next) &&
               (i_next == 2 && j_next == 1);
  bool test3 = !game_get_ajacent_square(g, 0, 0, NORTH, &i_next,
                                        &j_next);  // Hors de la grille

  game_delete(g);
  return test1 && test2 && test3;
}

int main(int argc, char *argv[]) {
  if (argc == 1) {
    fprintf(stderr, "Error: aucun test spécifié!\n");
    exit(EXIT_FAILURE);
  }

  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;

  if (strcmp("dummy", argv[1]) == 0)
    ok = test_dummy();
  else if (strcmp("get_piece_shape", argv[1]) == 0)
    ok = test_get_piece_shape();
  else if (strcmp("reset_orientation", argv[1]) == 0)
    ok = test_reset_orientation();
  else if (strcmp("check_edge", argv[1]) == 0)
    ok = test_check_edge();
  else if (strcmp("print", argv[1]) == 0)
    ok = test_print();
  else if (strcmp("game_default", argv[1]) == 0)
    ok = test_game_default();
  else if (strcmp("default_solution", argv[1]) == 0)
    ok = test_default_solution();
  else if (strcmp("get_ajacent_square", argv[1]) == 0)
    ok = test_get_ajacent_square();
  else if (strcmp("has_half_edge", argv[1]) == 0)
    ok = test_has_half_edge();
  else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  } else {  
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}