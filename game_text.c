#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

#define MAX_COMMAND_LENGTH 256

int main(int argc, char *argv[]) {
  game g;

  // Load game from a file if an argument is provided
  if (argc == 2) {
    g = game_load(argv[1]);
    if (g == NULL) {
      fprintf(stderr, "Unable to load game from file '%s'.\n", argv[1]);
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

  char command[MAX_COMMAND_LENGTH];

  while (!game_won(g)) {
    game_print(g);
    printf("> ? [h for help]\n");

    // Read user input safely
    if (!fgets(command, sizeof(command), stdin)) {
      fprintf(stderr, "Error reading input.\n");
      continue;
    }

    // Remove trailing newline
    command[strcspn(command, "\n")] = '\0';

    // Help command
    if (strcmp(command, "h") == 0) {
      printf("> action: help\n");
      printf("- press 'c <i> <j>' to rotate piece clockwise in square (i,j)\n");
      printf(
          "- press 'a <i> <j>' to rotate piece counterclockwise in square "
          "(i,j)\n");
      printf("- press 'r' to shuffle game\n");
      printf("- press 'z' to undo the last move\n");
      printf("- press 'y' to redo the last move\n");
      printf("- press 's <filename>' to save the game state to <filename>\n");
      printf("- press 'q' to quit\n");

    } else if (strcmp(command, "r") == 0) {
      printf("> action: restart\n");
      game_shuffle_orientation(g);

    } else if (strcmp(command, "q") == 0) {
      printf("> action: quit\n");
      printf("What a shame, you gave up :-(\n");
      break;

    } else if (command[0] == 'c' || command[0] == 'a') {
      int i, j;
      if (sscanf(command + 1, "%d %d", &i, &j) == 2) {
        if (command[0] == 'c') {
          printf("> action: play move 'c' into square (%d,%d)\n", i, j);
          game_play_move(g, i, j, 1);
        } else {
          printf("> action: play move 'a' into square (%d,%d)\n", i, j);
          game_play_move(g, i, j, -1);
        }
      } else {
        printf("Invalid format. Use: 'c <i> <j>' or 'a <i> <j>'\n");
      }

    } else if (strcmp(command, "z") == 0) {
      printf("> action: undo the last move\n");
      game_undo(g);

    } else if (strcmp(command, "y") == 0) {
      printf("> action: redo the last move\n");
      game_redo(g);

    } else if (command[0] == 's') {
      char filename[256];
      if (sscanf(command + 1, "%255s", filename) == 1) {
        game_save(g, filename);
        printf("> action: game saved to file '%s'\n", filename);
      } else {
        printf("Invalid format. Use: 's <filename>'\n");
      }

    } else {
      printf("> Unknown command '%s'. Type 'h' for help.\n", command);
    }
  }

  if (game_won(g)) {
    game_print(g);
    printf("Congratulations, you won! :)\n");
  }

  game_delete(g);
  return EXIT_SUCCESS;
}
