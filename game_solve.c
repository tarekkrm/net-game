#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_tools.h"

int main(int argc, char *argv[]) {
  if (argc < 3 || argc > 4) {
    fprintf(stderr, "Usage: %s -s|-c <input_file> [<output_file>]\n", argv[0]);
    return EXIT_FAILURE;
  }

  bool solve_mode = (strcmp(argv[1], "-s") == 0);
  bool count_mode = (strcmp(argv[1], "-c") == 0);

  if (!solve_mode && !count_mode) {
    fprintf(
        stderr,
        "Invalid option. Use -s to find a solution or -c to count solutions\n");
    return EXIT_FAILURE;
  }

  char *input_file = (char *)argv[2];
  const char *output_file = (argc == 4) ? argv[3] : NULL;

  game g = game_load(input_file);
  if (!g) {
    fprintf(stderr, "Error loading game from file %s\n", input_file);
    return EXIT_FAILURE;
  }

  if (solve_mode) {
    if (game_solve(g)) {
      if (output_file) {
        game_save(g, (char *)output_file);
      } else {
        game_print(g);
      }
    } else {
      fprintf(stderr, "No solution found\n");
      game_delete(g);
      return EXIT_FAILURE;
    }
  } else if (count_mode) {
    uint num_solutions = game_nb_solutions(g);
    if (output_file) {
      FILE *f = fopen(output_file, "w");
      if (!f) {
        fprintf(stderr, "Error opening output file %s\n", output_file);
        game_delete(g);
        return EXIT_FAILURE;
      }
      fprintf(f, "Number of solutions: %u\n", num_solutions);
      fclose(f);
    } else {
      printf("Number of solutions: %u\n", num_solutions);
    }
  }

  game_delete(g);
  return EXIT_SUCCESS;
}