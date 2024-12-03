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

    // Cas MATCH : SEGMENT avec orientations correspondantes
    game_set_piece_shape(g, 0, 0, SEGMENT);
    game_set_piece_orientation(g, 0, 0, EAST);
    game_set_piece_shape(g, 0, 1, SEGMENT);
    game_set_piece_orientation(g, 0, 1, WEST);

    if (game_check_edge(g, 0, 0, EAST) != MATCH) {
        printf("Erreur: MATCH non détecté.\n");
        game_delete(g);
        return false;
    }

    // Cas MISMATCH : une demi-arête sans correspondance
    game_set_piece_shape(g, 1, 0, SEGMENT);
    game_set_piece_orientation(g, 1, 0, EAST);
    game_set_piece_shape(g, 1, 1, ENDPOINT);
    game_set_piece_orientation(g, 1, 1, NORTH);

    if (game_check_edge(g, 1, 0, EAST) != MISMATCH) {
        printf("Erreur: MISMATCH non détecté.\n");
        game_delete(g);
        return false;
    }

    // Cas NOEDGE : aucune demi-arête
    game_set_piece_shape(g, 2, 0, EMPTY);
    game_set_piece_shape(g, 2, 1, EMPTY);

    if (game_check_edge(g, 2, 0, EAST) != NOEDGE) {
        printf("Erreur: NOEDGE non détecté.\n");
        game_delete(g);
        return false;
    }

    game_delete(g);
    return true;
}
bool test_has_half_edge() {
    game g = game_default();
    if (g == NULL) return false;

    // Test toutes les pièces dans le jeu par défaut
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            shape s = game_get_piece_shape(g, i, j);
            direction o = game_get_piece_orientation(g, i, j);

            for (direction d = 0; d < NB_DIRS; d++) {
                bool has_edge = game_has_half_edge(g, i, j, d);

                if (s == EMPTY && has_edge) {
                    printf("Erreur: une case vide a une demi-arête.\n");
                    game_delete(g);
                    return false;
                }

                if (s != EMPTY) {
                    if (s == SEGMENT && !(d == o || d == (o + 2) % NB_DIRS) && has_edge) {
                        printf("Erreur: SEGMENT mal orienté pour (%u, %u).\n", i, j);
                        game_delete(g);
                        return false;
                    }
                }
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