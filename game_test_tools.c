#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_tools.h"

// Compare two games to check if they are identical
// return true if both games are identical, false otherwise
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

  // Create a game
  game g = game_new_empty_ext(5, 5, false);
  assert(g != NULL);

  // Define the test file
  const char *filename = "test_game_save.txt";

  // Save the game state
  game_save(g, (char *)filename);

  // Check if the file was successfully created
  FILE *file = fopen(filename, "r");
  if (!file) {
    fprintf(stderr, "Error: game_save() failed to create the file.\n");
    game_delete(g);
    return false;
  }
  fclose(file);

  printf("✅ game_save() test passed.\n");

  // Cleanup
  game_delete(g);
  remove(filename);
  return true;
}

// Test game_load
bool test_game_load() {
  printf("Running test: game_load()\n");

  // Create a sample game
  game g1 = game_new_empty_ext(5, 5, false);
  assert(g1 != NULL);

  // Save the game
  const char *filename = "test_game_load.txt";
  game_save(g1, (char *)filename);

  // Load the game back
  game g2 = game_load((char *)filename);
  if (!g2) {
    fprintf(stderr, "Error: game_load() failed.\n");
    game_delete(g1);
    return false;
  }

  // Compare both games
  if (!games_are_equal(g1, g2)) {
    fprintf(stderr, "Error: Loaded game does not match the saved one.\n");
    game_delete(g1);
    game_delete(g2);
    return false;
  }

  printf(" game_load() test passed.\n");

  // Cleanup
  game_delete(g1);
  game_delete(g2);
  remove(filename);
  return true;
}

// Test game_save and game_load together
bool test_game_save_load() {
  printf("Running test: game_save() and game_load()\n");

  // Create a game instance
  game g1 = game_new_empty_ext(5, 5, false);
  assert(g1 != NULL);

  // Save the game state
  const char *filename = "test_save_load.txt";
  game_save(g1, (char *)filename);

  // Load the game back
  game g2 = game_load((char *)filename);
  if (!g2) {
    fprintf(stderr, "Error: game_load() failed.\n");
    game_delete(g1);
    return false;
  }

  // Compare both games
  if (!games_are_equal(g1, g2)) {
    fprintf(stderr, "Error: Loaded game does not match saved game.\n");
    game_delete(g1);
    game_delete(g2);
    return false;
  }

  printf(" game_save() and game_load() test passed.\n");

  // Cleanup
  game_delete(g1);
  game_delete(g2);
  remove(filename);
  return true;
}

// Test invalid file handling in game_load()
bool test_invalid_game_load() {
  printf("Running test: invalid game_load()\n");

  game g = game_load("nonexistent_file.txt");
  if (g) {
    fprintf(stderr,
            "Error: game_load() should have failed for an invalid file.\n");
    game_delete(g);
    return false;
  }

  printf("Invalid game_load() test passed.\n");
  return true;
}

// Usage instructions
void usage(int argc, char *argv[]) {
  fprintf(stderr, "Usage: %s <testname>\n", argv[0]);
  fprintf(stderr, "Available tests:\n");
  fprintf(stderr, "  save\n");
  fprintf(stderr, "  load\n");
  fprintf(stderr, "  save_load\n");
  fprintf(stderr, "  invalid_load\n");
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
  } else if (strcmp("save_load", argv[1]) == 0) {
    ok = test_game_save_load();
  } else if (strcmp("invalid_load", argv[1]) == 0) {
    ok = test_invalid_game_load();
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
