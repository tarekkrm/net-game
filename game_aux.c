#include "game_aux.h"

#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

#include "game_struct.h"

void game_print(cgame g) { 
   if (g == NULL) {
    printf("Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }

  uint height = DEFAULT_SIZE;
  uint width = DEFAULT_SIZE;

 

    // Affichage des indices de colonnes
    printf("   ");
    for (uint col = 0; col < width; col++) {
        printf("%d ", col);
    }
    printf("\n   ");
    for (uint col = 0; col < width; col++) {
        printf("--");
    }
    printf("-\n");

    for (uint row = 0; row < height; row++) {
        printf("%d |", row); // Affichage des indices de lignes
        for (uint col = 0; col < width; col++) {
            shape s = game_get_piece_shape(g, row, col);
            direction d = game_get_piece_orientation(g, row, col);
            char c;

            // Correspondance des formes et orientations avec des caractères ASCII
            if (s == EMPTY) {
                c = '.'; // Case vide
            } else if (s == ENDPOINT) {
                if (d == NORTH) {
                    c = '^';
                } else if (d == SOUTH) {
                    c = 'v';
                } else if (d == EAST) {
                    c = '>';
                } else if (d == WEST) {
                    c = '<';
                } else {
                    c = '?';
                }
            } else if (s == SEGMENT) {
                if (d == NORTH || d == SOUTH) {
                    c = '|';
                } else if (d == EAST || d == WEST) {
                    c = '-';
                } else {
                    c = '?';
                }
            } else if (s == CORNER) {
                if (d == NORTH) {
                    c = 'L'; // Exemple: coin nord
                } else if (d == SOUTH) {
                    c = 'J'; // Exemple: coin sud
                } else if (d == EAST) {
                    c = 'r'; // Exemple: coin est
                } else if (d == WEST) {
                    c = 'l'; // Exemple: coin ouest
                } else {
                    c = '?';
                }
            } else if (s == TEE) {
                if (d == NORTH) {
                    c = 'T'; // Exemple: té vers le haut
                } else if (d == SOUTH) {
                    c = 'Y'; // Exemple: té vers le bas
                } else if (d == EAST) {
                    c = 'G'; // Exemple: té vers la droite
                } else if (d == WEST) {
                    c = 'F'; // Exemple: té vers la gauche
                } else {
                    c = '?';
                }
            } else {
                c = '?'; // Cas par défaut pour des formes inconnues
            }

            printf("%c ", c); // Affiche la pièce
        }
        printf("|\n");
    }

    // Affichage de la ligne inférieure
    printf("   ");
    for (uint col = 0; col < width; col++) {
        printf("--");
    }
    printf("-\n");
}

<<<<<<< Updated upstream


game game_default(void) {  // rani
=======
game game_default(void) {
>>>>>>> Stashed changes

    game g = game_new_empty();
    if (g == NULL)
      return NULL;

    game_set_piece(g, 0, 0, CORNER, S); // ┘
    game_set_piece(g, 0, 1, ENDPOINT, N); // ^
    game_set_piece(g, 0, 2, ENDPOINT, W); // <
    game_set_piece(g, 0, 3, CORNER, W); // └
    game_set_piece(g, 0, 4, ENDPOINT, S); // v

    game_set_piece(g, 1, 0, TEE, N); // ┬
    game_set_piece(g, 1, 1, TEE, E); // ┤
    game_set_piece(g, 1, 2, TEE, S); // ┴
    game_set_piece(g, 1, 3, TEE, W); // ├
    game_set_piece(g, 1, 4, TEE, W); // ├

    game_set_piece(g, 2, 0, ENDPOINT, E); // >
    game_set_piece(g, 2, 1, ENDPOINT, N); // ^
    game_set_piece(g, 2, 2, TEE, E); // ┤
    game_set_piece(g, 2, 3, ENDPOINT, W); // <
    game_set_piece(g, 2, 4, SEGMENT, E); // -

    game_set_piece(g, 3, 0, ENDPOINT, S); // v
    game_set_piece(g, 3, 1, TEE, N); // ┬
    game_set_piece(g, 3, 2, TEE, S); // ┴
    game_set_piece(g, 3, 3, CORNER, S); // ┘
    game_set_piece(g, 3, 4, SEGMENT, N); // |

    game_set_piece(g, 4, 0, ENDPOINT, E); // >
    game_set_piece(g, 4, 1, TEE, E); // ┤
    game_set_piece(g, 4, 2, ENDPOINT, S); // v
    game_set_piece(g, 4, 3, ENDPOINT, E); // >
    game_set_piece(g, 4, 4, ENDPOINT, S); // v

    return g; 
}

game game_default_solution(void) {  // chihab

  return NULL;
}

bool game_get_ajacent_square(cgame g, uint i, uint j, direction d,
                             uint* pi_next, uint* pj_next) {
  // chihab
  return false;
}

bool game_has_half_edge(cgame g, uint i, uint j, direction d) {
  // TAREK
  return false;
}

edge_status game_check_edge(cgame g, uint i, uint j, direction d) {
  return NOEDGE;
}
// chihab
bool game_is_well_paired(cgame g) { return true; }
// tarek & rani

bool game_is_connected(cgame g) {
  // rani
  return true;
}
int main(void){
  game g = game_new_empty();
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      game_set_piece_shape(g, i, j, CORNER);
      game_set_piece_orientation(g, i, j, NORTH);
    }
  }
  game_print(g);
  game_delete(g);
  return EXIT_SUCCESS;
}