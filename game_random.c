#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game.h"
#include "game_aux.h"
#include "game_tools.h"

int main(int argc, char *argv[]) {
  if (argc < 7) {
    fprintf(stderr,
            "Usage: %s <nb_rows> <nb_cols> <wrapping> <nb_empty> <nb_extra> "
            "<shuffle> [<filename>]\n"
            "Example: ./game_random 4 4 0 0 0 0 random.sol\n",
            argv[0]);
    return EXIT_FAILURE;
  }

  uint nb_rows = atoi(argv[1]);
  uint nb_cols = atoi(argv[2]);
  bool wrapping = atoi(argv[3]);
  uint nb_empty = atoi(argv[4]);
  uint nb_extra = atoi(argv[5]);
  bool shuffle = atoi(argv[6]);

  srand(time(NULL));

  // Generate a random game
  game g = game_random(nb_rows, nb_cols, wrapping, nb_empty, nb_extra);
  if (!g) {
    fprintf(stderr, "Impossible to create a random game\n");
    return EXIT_FAILURE;
  }

  // Shuffle if needed
  // if (shuffle) {
    game_shuffle_orientation(g);
  //}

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
