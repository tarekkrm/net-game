#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"

bool test_dummy() { return true; }

bool test_set_piece_shape() {
  game g = game_new_empty();
  if (!g) return false;
  for (shape s = EMPTY; s < NB_SHAPES; s++) {
    for (int i = 0; i < DEFAULT_SIZE; i++) {
      for (int j = 0; j < DEFAULT_SIZE; j++) {
        game_set_piece_shape(g, i, j, s);
        if (game_get_piece_shape(g, i, j) != s) {
          game_delete(g);
          return false;
        }
      }
    }
  }
  game_delete(g);
  return true;
}

bool test_set_piece_orientation() {
  game g = game_new_empty();
  if (!g) return false;
  for (direction d = NORTH; d < NB_DIRS; d++) {
    for (int i = 0; i < DEFAULT_SIZE; i++) {
      for (int j = 0; j < DEFAULT_SIZE; j++) {
        game_set_piece_orientation(g, i, j, d);
        if (game_get_piece_orientation(g, i, j) != d) {
          game_delete(g);
          return false;
        }
      }
    }
  }
  game_delete(g);
  return true;
}

bool test_play_move() {
  game g = game_default();
  if (!g) return false;

  for (uint row = 0; row < DEFAULT_SIZE; row++) {
    for (uint col = 0; col < DEFAULT_SIZE; col++) {
      direction initial_orientation = game_get_piece_orientation(g, row, col);

      game_play_move(g, row, col, 1);
      direction expected_orientation = (initial_orientation + 1) % NB_DIRS;
      printf("Initial: %d, Expected: %d, Actual: %d\n", initial_orientation,
             expected_orientation, game_get_piece_orientation(g, row, col));

      if (game_get_piece_orientation(g, row, col) != expected_orientation) {
        game_delete(g);
        return false;
      }

      // Test rotation anti-horaire de trois quarts de tour
      initial_orientation = game_get_piece_orientation(g, row, col);
      game_play_move(g, row, col, -3);
      direction expected_negative_orientation =
          (initial_orientation + NB_DIRS - 3) % NB_DIRS;
      printf("Initial: %d, Expected: %d, Actual: %d\n", initial_orientation,
             expected_negative_orientation,
             game_get_piece_orientation(g, row, col));

      if (game_get_piece_orientation(g, row, col) !=
          expected_negative_orientation) {
        game_delete(g);
        return false;
      }
    }
  }

  game_delete(g);
  return true;
}

bool test_is_well_paired(void) {
  // Test 1: Un jeu solution par défaut (doit être bien apparié)
  game g = game_default_solution();
  if (!g) return false;

  if (!game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);

  // Test 2: Un jeu avec des pièces non appariées
  g = game_new_empty();
  if (!g) return false;

  // On place des pièces de manière incorrecte
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_shape(g, i, j, CORNER);
      game_set_piece_orientation(g, i, j,
                                 (i + j) % NB_DIRS);  // Orientation aléatoire
    }
  }

  if (game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);

  // Test 3: Jeu avec une seule pièce (ne doit pas être bien apparié)
  g = game_new_empty();
  if (!g) return false;
  game_set_piece_shape(g, 0, 0, SEGMENT);  // Une seule pièce
  if (game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);

  // Test 4: Jeu avec des pièces partiellement appariées (certaines pièces bien
  // appariées, d'autres non)
  g = game_new_empty();
  if (!g) return false;

  // Placer une pièce bien appariée et une mal appariée
  game_set_piece_shape(g, 0, 0, CORNER);
  game_set_piece_orientation(g, 0, 0, NORTH);
  game_set_piece_shape(g, 1, 0, CORNER);
  game_set_piece_orientation(g, 1, 0, SOUTH);  // Bien appariée
  game_set_piece_shape(g, 2, 0, SEGMENT);
  game_set_piece_orientation(g, 2, 0, EAST);  // Non appariée

  if (game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);

  // Test 5: Jeu avec des pièces non appariées (cas par défaut, pas de solution)
  g = game_default();
  if (!g) return false;
  if (game_is_well_paired(g)) {
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}

bool test_is_connected() {
    game game_solution = game_default_solution();
    game empty_game = game_new_empty();
    game default_game = game_default();

    if (game_solution == NULL || empty_game == NULL || default_game == NULL) {
        return EXIT_FAILURE;
    }

    // Test jeu vide (doit être connecté)
    if (!game_is_connected(empty_game)) {
        fprintf(stderr, "Test échoué : jeu vide non connecté\n");
        game_delete(game_solution);
        game_delete(empty_game);
        game_delete(default_game);
        return EXIT_FAILURE;
    }

    // Test solution par défaut (doit être connecté)
    if (!game_is_connected(game_solution)) {
        fprintf(stderr, "Test échoué : solution par défaut non connectée\n");
        game_delete(game_solution);
        game_delete(empty_game);
        game_delete(default_game);
        return EXIT_FAILURE;
    }

    // Test jeu par défaut (ne doit pas être connecté)
    if (game_is_connected(default_game)) {
        fprintf(stderr, "Test échoué : jeu par défaut connecté de manière inattendue\n");
        game_delete(game_solution);
        game_delete(empty_game);
        game_delete(default_game);
        return EXIT_FAILURE;
    }

    // Test modification partielle (doit rester connecté)
    game_set_piece_shape(game_solution, 1, 2, CORNER);
    game_set_piece_orientation(game_solution, 1, 2, SOUTH);
    if (!game_is_connected(game_solution)) {
        fprintf(stderr, "Test échoué : jeu solution modifié non connecté\n");
        game_delete(game_solution);
        game_delete(empty_game);
        game_delete(default_game);
        return EXIT_FAILURE;
    }

    // Libération mémoire et succès
    game_delete(game_solution);
    game_delete(empty_game);
    game_delete(default_game);
    return EXIT_SUCCESS;
}

void usage(int argc, char *argv[]) {
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  fprintf(stderr, "Available tests:\n");
  fprintf(stderr, "  dummy\n");
  fprintf(stderr, "  set_piece_shape\n");
  fprintf(stderr, "  set_piece_orientation\n");
  fprintf(stderr, "  play_move\n");
  fprintf(stderr, "  is_well_paired\n");
  fprintf(stderr, "  is_connected\n");
  exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
  if (argc == 1) usage(argc, argv);

  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;

  if (strcmp("dummy", argv[1]) == 0) {
    ok = test_dummy();
  } else if (strcmp("set_piece_shape", argv[1]) == 0) {
    ok = test_set_piece_shape();
  } else if (strcmp("set_piece_orientation", argv[1]) == 0) {
    ok = test_set_piece_orientation();
  } else if (strcmp("play_move", argv[1]) == 0) {
    ok = test_play_move();
  } else if (strcmp("is_well_paired", argv[1]) == 0) {
    ok = test_is_well_paired();
  } else if (strcmp("is_connected", argv[1]) == 0) {
    ok = test_is_connected();
  } else {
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
