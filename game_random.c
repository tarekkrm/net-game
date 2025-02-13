#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "game.h"
#include "game_aux.h"
#include "game_tools.h"

bool str_to_uint(const char *str, uint *result) {
  if (str == NULL || *str == '\0') {
    return false;
  }
  char *endptr;
  long val = strtol(str, &endptr, 10);
  if (*endptr != '\0' || val < 0) {
    return false;
  }
  *result = (uint)val;
  return true;
}

bool str_to_bool(const char *str, bool *result) {
  if (strcmp(str, "0") == 0) {
    *result = false;
    return true;
  }
  if (strcmp(str, "1") == 0) {
    *result = true;
    return true;
  }
  return false;
}

int main(int argc, char *argv[]) {
  if (argc < 7) {
    fprintf(stderr,
            "Usage: %s <nb_rows> <nb_cols> <wrapping> <nb_empty> <nb_extra> "
            "<shuffle> [<filename>]\n"
            "Example: ./game_random 4 4 0 0 0 0 random.sol\n",
            argv[0]);
    return EXIT_FAILURE;
  }

  uint nb_rows, nb_cols, nb_empty, nb_extra;
  bool wrapping, shuffle;

  // Validate each argument
  if (!str_to_uint(argv[1], &nb_rows) || nb_rows == 0) {
    fprintf(stderr, "Invalid number of rows.\n");
    return EXIT_FAILURE;
  }
  if (!str_to_uint(argv[2], &nb_cols) || nb_cols == 0) {
    fprintf(stderr, "Invalid number of columns.\n");
    return EXIT_FAILURE;
  }
  if (!str_to_bool(argv[3], &wrapping)) {
    fprintf(stderr, "Invalid wrapping value (must be 0 or 1).\n");
    return EXIT_FAILURE;
  }
  if (!str_to_uint(argv[4], &nb_empty)) {
    fprintf(stderr, "Invalid number of empty squares.\n");
    return EXIT_FAILURE;
  }
  if (!str_to_uint(argv[5], &nb_extra)) {
    fprintf(stderr, "Invalid number of extra edges.\n");
    return EXIT_FAILURE;
  }
  if (!str_to_bool(argv[6], &shuffle)) {
    fprintf(stderr, "Invalid shuffle value (must be 0 or 1).\n");
    return EXIT_FAILURE;
  }

  srand(time(NULL));

  // Generate a random game
  game g = game_random(nb_rows, nb_cols, wrapping, nb_empty, nb_extra);
  if (!g) {
    fprintf(stderr, "Impossible to create a random game\n");
    return EXIT_FAILURE;
  }

  // Shuffle if needed
  if (shuffle) {
    game_shuffle_orientation(g);
  }

  printf(
      "nb_rows=%u nb_cols=%u wrapping=%d\nnb_empty=%u nb_extra=%u shuffle=%d\n",
      nb_rows, nb_cols, wrapping, nb_empty, nb_extra, shuffle);
  game_print(g);

  if (argc == 8) {
    game_save(g, argv[7]);
    printf("Game saved in %s\n", argv[7]);
  }

  game_delete(g);
  return EXIT_SUCCESS;
}
