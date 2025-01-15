#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"

int main(void) {
  game g = game_default();  // Initialiser le jeu par défaut

  while (!game_won(g)) {
    game_print(g);  // Afficher le jeu
    printf("> ? [h for help]\n");

    char c;
    scanf(" %c", &c);  // Lire le caractère d'entrée de l'utilisateur

    if (c == 'h') {
      printf("> action: help\n");
      printf("- press 'c <i> <j>' to rotate piece clockwise in square (i,j)\n");
      printf(
          "- press 'a <i> <j>' to rotate piece anti-clockwise in square "
          "(i,j)\n");
      printf("- press 'r' to shuffle game\n");
      printf("- press 'q' to quit\n");

    } else if (c == 'r') {
      printf("> action: restart\n");
      game_shuffle_orientation(g);  // Mélanger les orientations des pièces

    } else if (c == 'q') {
      printf("> action: quit\n");
      printf("What a shame, you gave up :-(\n");
      game_delete(g);
      return EXIT_SUCCESS;

    } else if (c == 'c' || c == 'a') {
      int i, j;
      if (scanf("%d %d", &i, &j) !=
          2) {  // Vérifier que les coordonnées sont lues correctement
        fprintf(stderr, "Invalid input format! Use: c <i> <j> or a <i> <j>\n");
        continue;
      }

      if (c == 'c') {
        printf("> action: play move 'c' into square (%d,%d)\n", i, j);
        game_play_move(g, i, j, 1);  // Rotation horaire

      } else if (c == 'a') {
        printf("> action: play move 'a' into square (%d,%d)\n", i, j);
        game_play_move(g, i, j, -1);  // Rotation antihoraire
      }
    } else {
      printf("Unknown command '%c'. Type 'h' for help.\n", c);
    }
  }

  // Si le jeu est gagné
  game_print(g);
  printf("Congratulation :)\n");
  game_delete(g);
  return EXIT_SUCCESS;
}
