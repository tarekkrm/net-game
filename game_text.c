#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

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
      fprintf(stderr, "Unable to create the default game.\n");
      return EXIT_FAILURE;
    }
    printf("Default game loaded.\n");
  }

  while (!game_won(g)) {
    game_print(g);
    printf("> ? [h for help]\n");
    
    char c;
    scanf(" %c", &c);

    if (c == 'h') {
      printf("> action: help\n");
      printf("- press 'c <i> <j>' to rotate piece clockwise in square (i,j)\n");
      printf("- press 'a <i> <j>' to rotate piece counterclockwise in square (i,j)\n");
      printf("- press 'r' to shuffle game\n");
      printf("- press 'z' to undo the last move\n");
      printf("- press 'y' to redo the last move\n");
      printf("- press 's <filename>' to save the game state to <filename>\n");
      printf("- press 'q' to quit\n");
      
    } else if (c == 'r') {
      printf("> action: restart\n");
      game_shuffle_orientation(g);
      
    } else if (c == 'q') {
      printf("> action: quit\n");
      printf("What a shame, you gave up :-(\n");
      return EXIT_SUCCESS;
      
    } else if (c == 'c' || c == 'a') {
      int i, j;
      scanf("%d %d", &i, &j);
      if (c == 'c') {
        printf("> action: play move 'c' into square (%d,%d)\n", i, j);
        game_play_move(g, i, j, 1);
      } else {  // c == 'a'
        printf("> action: play move 'a' into square (%d,%d)\n", i, j);
        game_play_move(g, i, j, -1);
      }
      
    } else if (c == 'z') {
      printf("> action: undo the last move\n");
      game_undo(g);
      
    } else if (c == 'y') {
      printf("> action: redo the last move\n");
      game_redo(g);
      
    } else if (c == 's') {
      char filename[256];
      scanf("%255s", filename);
      game_save(g, filename);
      printf("> action: game saved to file '%s'\n", filename);
      
    } else {
      printf("> Unknown command '%c'. Type 'h' for help.\n", c);
    }
  }

  if (game_won(g)) {
    game_print(g);
    printf("Congratulations, you won! :)\n");
  }
  game_delete(g);
  return EXIT_SUCCESS;
}
