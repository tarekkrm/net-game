#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_tools.h"

// Compare two games to check if they are identical
bool games_are_equal(cgame g1, cgame g2) {
  if (!g1 || !g2) return false;

  if (game_nb_rows(g1) != game_nb_rows(g2) ||
      game_nb_cols(g1) != game_nb_cols(g2) ||
      game_is_wrapping(g1) != game_is_wrapping(g2)) {
    return false;
  }

  for (uint i = 0; i < game_nb_rows(g1); i++) {
    for (uint j = 0; j < game_nb_cols(g1); j++) {
      if (game_get_piece_shape(g1, i, j) != game_get_piece_shape(g2, i, j) ||
          game_get_piece_orientation(g1, i, j) !=
              game_get_piece_orientation(g2, i, j)) {
        return false;
      }
    }
  }
  return true;
}

// Test game_save
bool test_game_save() {
  printf("Running test: game_save()\n");

  game g = game_new_empty_ext(5, 5, false);
  assert(g);

  const char *filename = "test_game_save.txt";
  game_save(g, (char *)filename);

  FILE *file = fopen(filename, "r");
  if (!file) {
    fprintf(stderr, "Error: game_save() failed to create the file.\n");
    game_delete(g);
    return false;
  }
  fclose(file);
  remove(filename);
  game_delete(g);

  printf("game_save() test passed.\n");
  return true;
}

// Test game_load
bool test_game_load() {
  printf("Running test: game_load()\n");

  game g1 = game_new_empty_ext(5, 5, false);
  assert(g1);

  const char *filename = "test_game_load.txt";
  game_save(g1, (char *)filename);

  game g2 = game_load((char *)filename);
  if (!g2 || !games_are_equal(g1, g2)) {
    fprintf(stderr, "Error: Loaded game does not match saved game.\n");
    game_delete(g1);
    game_delete(g2);
    return false;
  }

  remove(filename);
  game_delete(g1);
  game_delete(g2);

  printf("game_load() test passed.\n");
  return true;
}
// Test de game_solve
bool test_game_solve() {
  printf("Running test: game_solve()\n");

  game g = game_load("game11.txt");
  assert(g != NULL);
  bool solved = false;
  solved = game_solve(g);
  if (solved) {
    printf("Le jeu est résolu !\n");
  }
  printf("game_solve() test passed.\n");
  game_delete(g);
  return true;
}

// Test de game_nb_solutions
bool test_game_nb_solutions() {
  printf("Running test: game_nb_solutions()\n");

  game g = game_load("game11.txt");
  assert(g != NULL);

  uint nb_solutions = game_nb_solutions(g);
  assert(nb_solutions == 2);  // Vérifier si le nombre de solutions est correct

  printf("game_nb_solutions() test passed. Found %u solutions.\n",
         nb_solutions);
  game_delete(g);
  return true;
}

// Usage instructions
void usage(int argc, char *argv[]) {
  fprintf(stderr, "Usage: %s <testname>\n", argv[0]);
  fprintf(stderr, "Available tests:\n");
  fprintf(stderr, "  save\n");
  fprintf(stderr, "  load\n");
  fprintf(stderr, "  solve\n");
  fprintf(stderr, "  nb_solutions\n");
  exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
  if (argc == 1) usage(argc, argv);

  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;

  if (strcmp("save", argv[1]) == 0) {
    ok = test_game_save();
  } else if (strcmp("load", argv[1]) == 0) {
    ok = test_game_load();
  } else if (strcmp("solve", argv[1]) == 0) {
    ok = test_game_solve();
  } else if (strcmp("nb_solutions", argv[1]) == 0) {
    ok = test_game_nb_solutions();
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
