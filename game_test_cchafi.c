#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "queue.h"

bool test_dummy() { return true; }

bool test_get_piece_shape() {
  game g = game_new_empty_ext(3, 3, false);
  if (!g) return false;

  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY) {
        game_delete(g);
        return false;
      }
    }
  }

  game_set_piece_shape(g, 0, 0, CROSS);
  game_set_piece_shape(g, 1, 1, CROSS);
  game_set_piece_shape(g, 2, 2, CROSS);

  if (game_get_piece_shape(g, 0, 0) != CROSS ||
      game_get_piece_shape(g, 1, 1) != CROSS ||
      game_get_piece_shape(g, 2, 2) != CROSS) {
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}

bool test_reset_orientation() {
  game g = game_new_empty_ext(3, 3, false);  // Jeu 3x3 sans wrapping
  if (!g) return false;

  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      game_set_piece_orientation(g, i, j, (direction)((i + j) % NB_DIRS));
    }
  }

  game_reset_orientation(g);

  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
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
  game g = game_new_empty_ext(3, 3, false);  // Jeu 3x3 sans wrapping
  if (!g) return false;

  // Placer deux pièces bien appariées
  game_set_piece_shape(g, 0, 0, SEGMENT);
  game_set_piece_orientation(g, 0, 0, EAST);
  game_set_piece_shape(g, 0, 1, SEGMENT);
  game_set_piece_orientation(g, 0, 1, WEST);

  if (game_check_edge(g, 0, 0, EAST) != MATCH) {
    game_delete(g);
    return false;
  }

  // Placer deux pièces mal appariées
  game_set_piece_shape(g, 0, 1, CORNER);
  game_set_piece_orientation(g, 0, 1, NORTH);

  if (game_check_edge(g, 0, 0, EAST) != MISMATCH) {
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}

bool test_has_half_edge() {
  game g = game_default();
  game_set_piece_shape(g, 0, 0, SEGMENT);
  game_set_piece_orientation(g, 0, 0, NORTH);
  if (!game_has_half_edge(g, 0, 0, NORTH) ||
      !game_has_half_edge(g, 0, 0, SOUTH)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, EAST) ||
             game_has_half_edge(g, 0, 0, WEST)) {
    return false;
  }
  game_set_piece_shape(g, 0, 0, SEGMENT);
  game_set_piece_orientation(g, 0, 0, EAST);
  if (game_has_half_edge(g, 0, 0, NORTH) ||
      game_has_half_edge(g, 0, 0, SOUTH)) {
    return false;
  } else if (!game_has_half_edge(g, 0, 0, EAST) ||
             !game_has_half_edge(g, 0, 0, WEST)) {
    return false;
  }

  game_set_piece_shape(g, 0, 0, ENDPOINT);
  game_set_piece_orientation(g, 0, 0, NORTH);
  if (!game_has_half_edge(g, 0, 0, NORTH)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, EAST)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, WEST)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, SOUTH)) {
    return false;
  }

  game_set_piece_orientation(g, 0, 0, SOUTH);
  if (!game_has_half_edge(g, 0, 0, SOUTH)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, EAST)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, WEST)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, NORTH)) {
    return false;
  }

  game_set_piece_orientation(g, 0, 0, WEST);
  if (!game_has_half_edge(g, 0, 0, WEST)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, EAST)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, NORTH)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, SOUTH)) {
    return false;
  }

  game_set_piece_orientation(g, 0, 0, EAST);
  if (!game_has_half_edge(g, 0, 0, EAST)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, NORTH)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, WEST)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, SOUTH)) {
    return false;
  }

  game_set_piece_shape(g, 0, 0, CORNER);
  game_set_piece_orientation(g, 0, 0, NORTH);
  if (!game_has_half_edge(g, 0, 0, NORTH)) {
    return false;
  } else if (!game_has_half_edge(g, 0, 0, EAST)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, WEST)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, SOUTH)) {
    return false;
  }

  game_set_piece_orientation(g, 0, 0, EAST);
  if (!game_has_half_edge(g, 0, 0, EAST)) {
    return false;
  } else if (!game_has_half_edge(g, 0, 0, SOUTH)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, WEST)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, NORTH)) {
    return false;
  }

  game_set_piece_orientation(g, 0, 0, SOUTH);
  if (!game_has_half_edge(g, 0, 0, SOUTH)) {
    return false;
  } else if (!game_has_half_edge(g, 0, 0, WEST)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, EAST)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, NORTH)) {
    return false;
  }

  game_set_piece_orientation(g, 0, 0, WEST);
  if (!game_has_half_edge(g, 0, 0, WEST)) {
    return false;
  } else if (!game_has_half_edge(g, 0, 0, NORTH)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, EAST)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, SOUTH)) {
    return false;
  }

  game_set_piece_shape(g, 0, 0, TEE);
  game_set_piece_orientation(g, 0, 0, NORTH);
  if (!game_has_half_edge(g, 0, 0, NORTH)) {
    return false;
  } else if (!game_has_half_edge(g, 0, 0, EAST)) {
    return false;
  } else if (!game_has_half_edge(g, 0, 0, WEST)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, SOUTH)) {
    return false;
  }

  game_set_piece_orientation(g, 0, 0, EAST);
  if (!game_has_half_edge(g, 0, 0, EAST)) {
    return false;
  } else if (!game_has_half_edge(g, 0, 0, NORTH)) {
    return false;
  } else if (!game_has_half_edge(g, 0, 0, SOUTH)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, WEST)) {
    return false;
  }

  game_set_piece_orientation(g, 0, 0, SOUTH);
  if (!game_has_half_edge(g, 0, 0, SOUTH)) {
    return false;
  } else if (!game_has_half_edge(g, 0, 0, EAST)) {
    return false;
  } else if (!game_has_half_edge(g, 0, 0, WEST)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, NORTH)) {
    return false;
  }

  game_set_piece_orientation(g, 0, 0, WEST);
  if (!game_has_half_edge(g, 0, 0, WEST)) {
    return false;
  } else if (!game_has_half_edge(g, 0, 0, NORTH)) {
    return false;
  } else if (!game_has_half_edge(g, 0, 0, SOUTH)) {
    return false;
  } else if (game_has_half_edge(g, 0, 0, EAST)) {
    return false;
  }

  game_set_piece_shape(g, 0, 0, CROSS);
  if (!game_has_half_edge(g, 0, 0, NORTH)) {
    return false;
  } else if (!game_has_half_edge(g, 0, 0, EAST)) {
    return false;
  } else if (!game_has_half_edge(g, 0, 0, SOUTH)) {
    return false;
  } else if (!game_has_half_edge(g, 0, 0, WEST)) {
    return false;
  }

  game_delete(g);
  return true;
}

bool test_print() {
  game g = game_new_empty_ext(5, 5, false);
  if (!g) return false;

  // Ajouter des pièces pour couvrir toutes les formes et orientations
  game_set_piece_shape(g, 0, 0, EMPTY);
  game_set_piece_shape(g, 0, 1, ENDPOINT);
  game_set_piece_orientation(g, 0, 1, NORTH);
  game_set_piece_shape(g, 0, 2, SEGMENT);
  game_set_piece_orientation(g, 0, 2, EAST);
  game_set_piece_shape(g, 0, 3, CORNER);
  game_set_piece_orientation(g, 0, 3, SOUTH);
  game_set_piece_shape(g, 0, 4, TEE);
  game_set_piece_orientation(g, 0, 4, WEST);

  // Appeler game_print pour exécuter le code
  game_print(g);

  game_delete(g);
  return true;
}

bool test_game_default() {
  game g = game_default();
  if (g == NULL) return false;

  if (game_nb_rows(g) != 5 || game_nb_cols(g) != 5) {
    game_delete(g);
    return false;
  }

  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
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

bool test_get_ajacent_square() {
  uint next_row, next_col;

  // Cas 1 : Jeu invalide
  if (game_get_ajacent_square(NULL, 0, 0, NORTH, &next_row, &next_col)) {
    fprintf(stderr, "Test échoué : NULL jeu accepté.\n");
    return false;
  }

  // Cas 2 : Indices hors limites
  game g = game_new_empty_ext(5, 5, false);
  if (game_get_ajacent_square(g, 6, 0, NORTH, &next_row, &next_col)) {
    fprintf(stderr, "Test échoué : Indices hors limites acceptés.\n");
    game_delete(g);
    return false;
  }

  // Cas 3 : Direction invalide
  if (game_get_ajacent_square(g, 0, 0, 999, &next_row, &next_col)) {
    fprintf(stderr, "Test échoué : Direction invalide acceptée.\n");
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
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