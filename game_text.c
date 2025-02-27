#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

int main(int argc, char *argv[]) {
  game g = NULL;  // Initialize to avoid undefined behavior

  // Load game from a file if an argument is provided
  if (argc == 2) {
    g = game_load(argv[1]);
    if (g == NULL) {
      fprintf(stderr, "Error: Unable to load game from file '%s'.\n", argv[1]);
      return EXIT_FAILURE;
    }
    printf("Game loaded from file: %s\n", argv[1]);
  } else {
    g = game_default();
    if (g == NULL) {
      fprintf(stderr, "Error: Unable to create the default game.\n");
      return EXIT_FAILURE;
    }
    printf("Default game loaded.\n");
  }

  while (!game_won(g)) {
    game_print(g);
    printf("> ? [h for help]\n");

    char c;
    if (scanf(" %c", &c) != 1) {
      fprintf(stderr, "Error: Failed to read input.\n");
      continue;  // Skip this iteration and prompt again
    }

    if (c == 'h') {
      printf("> Action: help\n");
      printf(
          "- Press 'c <i> <j>' to rotate the piece clockwise in square "
          "(i,j)\n");
      printf(
          "- Press 'a <i> <j>' to rotate the piece counterclockwise in square "
          "(i,j)\n");
      printf("- Press 'r' to shuffle the game\n");
      printf("- Press 'z' to undo the last move\n");
      printf("- Press 'y' to redo the last move\n");
      printf("- Press 's <filename>' to save the game state to <filename>\n");
      printf("- Press 'q' to quit\n");

    } else if (c == 'r') {
      printf("> Action: restart\n");
      game_shuffle_orientation(g);

    } else if (c == 'q') {
      printf("> Action: quit\n");
      printf("Too bad, you gave up :-(\n");
      game_delete(g);
      return EXIT_SUCCESS;

    } else if (c == 'c' || c == 'a') {
      int i, j;
      if (scanf("%d %d", &i, &j) != 2) {
        fprintf(stderr, "Error: Invalid input. Please enter two integers.\n");
        continue;
      }

      if (c == 'c') {
        printf("> Action: play move 'c' in square (%d,%d)\n", i, j);
        game_play_move(g, i, j, 1);
      } else {  // c == 'a'
        printf("> Action: play move 'a' in square (%d,%d)\n", i, j);
        game_play_move(g, i, j, -1);
      }

    } else if (c == 'z') {
      printf("> Action: undo the last move\n");
      game_undo(g);

    } else if (c == 'y') {
      printf("> Action: redo the last move\n");
      game_redo(g);

    } else if (c == 's') {
      char filename[256];
      if (scanf("%255s", filename) != 1) {
        fprintf(stderr, "Error: Invalid filename input.\n");
        continue;
      }
      game_save(g, filename);
      printf("> Action: game saved to file '%s'\n", filename);

    } else {
      printf("> Unknown command '%c'. Type 'h' for help.\n", c);
    }
  }

  game_print(g);
  printf("Congratulations, you won! :)\n");

  game_delete(g);
  return EXIT_SUCCESS;
}
