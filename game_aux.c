#include "game_aux.h"
#include "game.h"

#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

#include "game_struct.h"

#define UNVISITED 0
#define VISITED 1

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



game game_default(void) {
    game g = game_new_empty();
    // Initialisation de la grille avec les formes et orientations par dÃ©faut
    // Ligne 0
    game_set_piece_shape(g, 0, 0, CORNER);
    game_set_piece_orientation(g, 0, 0, WEST);
    game_set_piece_shape(g, 0, 1, ENDPOINT);
    game_set_piece_orientation(g, 0, 1, NORTH);
    game_set_piece_shape(g, 0, 2, ENDPOINT);
    game_set_piece_orientation(g, 0, 2, WEST);
    game_set_piece_shape(g, 0, 3, CORNER);
    game_set_piece_orientation(g, 0, 3, NORTH);
    game_set_piece_shape(g, 0, 4, ENDPOINT);
    game_set_piece_orientation(g, 0, 4, SOUTH);

    // Ligne 1
    game_set_piece_shape(g, 1, 4, TEE);
    game_set_piece_orientation(g, 1, 4, EAST);
    game_set_piece_shape(g, 1, 3, TEE);
    game_set_piece_orientation(g, 1, 3, EAST);
    game_set_piece_shape(g, 1, 2, TEE);
    game_set_piece_orientation(g, 1, 2, NORTH);
    game_set_piece_shape(g, 1, 1, TEE);
    game_set_piece_orientation(g, 1, 1, WEST);
    game_set_piece_shape(g, 1, 0, TEE);
    game_set_piece_orientation(g, 1, 0, SOUTH);

    // Ligne 2
    game_set_piece_shape(g, 2, 0, ENDPOINT);
    game_set_piece_orientation(g, 2, 0, EAST);
    game_set_piece_shape(g, 2, 1, ENDPOINT);
    game_set_piece_orientation(g, 2, 1, NORTH);
    game_set_piece_shape(g, 2, 2, TEE);
    game_set_piece_orientation(g, 2, 2, WEST);
    game_set_piece_shape(g, 2, 3, ENDPOINT);
    game_set_piece_orientation(g, 2, 3, WEST);
    game_set_piece_shape(g, 2, 4, SEGMENT);
    game_set_piece_orientation(g, 2, 4, WEST);

    // Ligne 3
    game_set_piece_shape(g, 3, 4, SEGMENT);
    game_set_piece_orientation(g, 3, 4, SOUTH);
    game_set_piece_shape(g, 3, 3, CORNER);
    game_set_piece_orientation(g, 3, 3, WEST);
    game_set_piece_shape(g, 3, 2, TEE);
    game_set_piece_orientation(g, 3, 2, NORTH);
    game_set_piece_shape(g, 3, 1, TEE);
    game_set_piece_orientation(g, 3, 1, SOUTH);
    game_set_piece_shape(g, 3, 0, ENDPOINT);
    game_set_piece_orientation(g, 3, 0, SOUTH);

    // Ligne 4
    game_set_piece_shape(g, 4, 0, ENDPOINT);
    game_set_piece_orientation(g, 4, 0, EAST);
    game_set_piece_shape(g, 4, 1, TEE);
    game_set_piece_orientation(g, 4, 1, WEST);
    game_set_piece_shape(g, 4, 2, ENDPOINT);
    game_set_piece_orientation(g, 4, 2, SOUTH);
    game_set_piece_shape(g, 4, 3, ENDPOINT);
    game_set_piece_orientation(g, 4, 3, EAST);
    game_set_piece_shape(g, 4, 4, ENDPOINT);
    game_set_piece_orientation(g, 4, 4, SOUTH);

    return g;
}


game game_default_solution(void) {  // chihab
    game g = game_new_empty();

    // Initialisation de la grille avec la solution par dÃ©faut
    game_set_piece_shape(g, 0, 0, CORNER);
    game_set_piece_orientation(g, 0, 0, EAST);
    game_set_piece_shape(g, 0, 1, ENDPOINT);
    game_set_piece_orientation(g, 0, 1, WEST);
    game_set_piece_shape(g, 0, 2, ENDPOINT);
    game_set_piece_orientation(g, 0, 2, EAST);
    game_set_piece_shape(g, 0, 3, CORNER);
    game_set_piece_orientation(g, 0, 3, SOUTH);
    game_set_piece_shape(g, 0, 4, ENDPOINT);
    game_set_piece_orientation(g, 0, 4, SOUTH);

    game_set_piece_shape(g, 1, 0, TEE);
    game_set_piece_orientation(g, 1, 0, EAST);
    game_set_piece_shape(g, 1, 1, TEE);
    game_set_piece_orientation(g, 1, 1, SOUTH);
    game_set_piece_shape(g, 1, 2, TEE);
    game_set_piece_orientation(g, 1, 2, SOUTH);
    game_set_piece_shape(g, 1, 3, TEE);
    game_set_piece_orientation(g, 1, 3, NORTH);
    game_set_piece_shape(g, 1, 4, TEE);
    game_set_piece_orientation(g, 1, 4, WEST);

    game_set_piece_shape(g, 2, 0, ENDPOINT);
    game_set_piece_orientation(g, 2, 0, NORTH);
    game_set_piece_shape(g, 2, 1, ENDPOINT);
    game_set_piece_orientation(g, 2, 1, NORTH);
    game_set_piece_shape(g, 2, 2, TEE);
    game_set_piece_orientation(g, 2, 2, EAST);
    game_set_piece_shape(g, 2, 3, ENDPOINT);
    game_set_piece_orientation(g, 2, 3, WEST);
    game_set_piece_shape(g, 2, 4, SEGMENT);
    game_set_piece_orientation(g, 2, 4, NORTH);

    game_set_piece_shape(g, 3, 0, ENDPOINT);
    game_set_piece_orientation(g, 3, 0, EAST);
    game_set_piece_shape(g, 3, 1, TEE);
    game_set_piece_orientation(g, 3, 1, SOUTH);
    game_set_piece_shape(g, 3, 2, TEE);
    game_set_piece_orientation(g, 3, 2, NORTH);
    game_set_piece_shape(g, 3, 3, CORNER);
    game_set_piece_orientation(g, 3, 3, SOUTH);
    game_set_piece_shape(g, 3, 4, SEGMENT);
    game_set_piece_orientation(g, 3, 4, SOUTH);

    game_set_piece_shape(g, 4, 0, ENDPOINT);
    game_set_piece_orientation(g, 4, 0, EAST);
    game_set_piece_shape(g, 4, 1, TEE);
    game_set_piece_orientation(g, 4, 1, NORTH);
    game_set_piece_shape(g, 4, 2, ENDPOINT);
    game_set_piece_orientation(g, 4, 2, WEST);
    game_set_piece_shape(g, 4, 3, ENDPOINT);
    game_set_piece_orientation(g, 4, 3, NORTH);
    game_set_piece_shape(g, 4, 4, ENDPOINT);
    game_set_piece_orientation(g, 4, 4, NORTH);

    return g; 
}

bool game_get_ajacent_square(cgame g, uint i, uint j, direction d,
                             uint* pi_next, uint* pj_next) {
  // chihab
  if (g == NULL || pi_next == NULL || pj_next == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
        fprintf(stderr, "Invalid parameter!\n");
        return false;
    }

    *pi_next = i;
    *pj_next = j;

    // Calcul des coordonnées en fonction de la direction
    switch (d) {
        case NORTH:
            if (i == 0) return false; 
            *pi_next = i - 1;
            break;
        case SOUTH:
            if (i == DEFAULT_SIZE - 1) return false; 
            *pi_next = i + 1;
            break;
        case EAST:
            if (j == DEFAULT_SIZE - 1) return false; 
            *pj_next = j + 1;
            break;
        case WEST:
            if (j == 0) return false; 
            *pj_next = j - 1;
            break;
        default:
            fprintf(stderr, "direction invalide!\n");
            return false;
    }

    return true;
}

bool game_has_half_edge(cgame g, uint i, uint j, direction d) {
    // Tarek
    if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
        fprintf(stderr, "Invalid parameter!\n");
        return false;
    }

    // Retrieve the shape and orientation of the piece
    shape s = game_get_piece_shape(g, i, j);
    if (s == EMPTY) return false;

    direction o = game_get_piece_orientation(g, i, j);

    // Specific cases based on the type of piece
    if (s == SEGMENT) return true;                  // Half-edge always present for SEGMENT
    if (s == ENDPOINT) return (o == d);            // Half-edge present only in the orientation direction
    if (s == CORNER) return (o == d || o == (d + 1) % 4); // Half-edge in two adjacent directions
    if (s == TEE) return (o == d || (o + 1) % 4 == d || (o + 3) % 4 == d); // Half-edge in three directions

    return false; // By default, no half-edge for unsupported types
}


edge_status game_check_edge(cgame g, uint i, uint j, direction d) {
  if (g == NULL) {
        fprintf(stderr, "paramètre invalide!\n");
        exit(EXIT_FAILURE);
    }

    
    uint i_next, j_next;
    if (!game_get_ajacent_square(g, i, j, d, &i_next, &j_next)) {
        return NOEDGE; // Pas de case adjacente dans cette direction
    }

    bool current_has_half_edge = game_has_half_edge(g, i, j, d);
    if (!current_has_half_edge) {
        return NOEDGE; // Pas de demi-arête sur cette pièce
    }

    // Vérifier la demi-arête opposée sur la pièce adjacente
    direction opposite_direction = (d + 2) % 4;
    bool adjacent_has_half_edge = game_has_half_edge(g, i_next, j_next, opposite_direction);

    if (!adjacent_has_half_edge) {
        return MISMATCH; // Demi-arête manquante dans la pièce adjacente
    }

    // Si les deux pièces ont des demi-arêtes correspondantes
    return MATCH;
}
// chihab
bool game_is_well_paired(cgame g){
 if (g == NULL) {
        fprintf(stderr, "Invalid parameter!\n");
        exit(EXIT_FAILURE);
    }

    uint size = DEFAULT_SIZE;

    // Parcourir chaque pièce de la grille
    for (uint i = 0; i < size; i++) {
        for (uint j = 0; j < size; j++) {
            // Vérifier les demi-arêtes dans les 4 directions
            for (direction d = 0; d < NB_DIRS; d++) {
                edge_status status = game_check_edge(g, i, j, d);

                if (status == MISMATCH) {
                    return false; // Arête mal appariée trouvée
                }
            }
        }
    }

    return true;
}


bool game_is_connected(cgame g) {
    if (g == NULL) {
        fprintf(stderr, "Invalid parameter!\n");
        exit(EXIT_FAILURE);
    }

    uint size = DEFAULT_SIZE;

    // Tableau de suivi des cases visitées
    int visited[size][size];
    for (uint i = 0; i < size; i++) {
        for (uint j = 0; j < size; j++) {
            visited[i][j] = UNVISITED;
        }
    }

    // Trouver une pièce de départ non vide
    uint start_i = 0, start_j = 0;
    bool found_start = false;

    for (uint i = 0; i < size; i++) {
        for (uint j = 0; j < size; j++) {
            if (game_get_piece_shape(g, i, j) != EMPTY) {
                start_i = i;
                start_j = j;
                found_start = true;
                break;
            }
        }
        if (found_start) break;
    }

    if (!found_start) return true; // Aucun élément non vide, donc connecté

    // Pile pour exploration
    uint stack[size * size][2];
    uint stack_size = 0;

    stack[stack_size][0] = start_i;
    stack[stack_size][1] = start_j;
    stack_size++;

    while (stack_size > 0) {
        stack_size--;
        uint current_i = stack[stack_size][0];
        uint current_j = stack[stack_size][1];

        if (visited[current_i][current_j] == VISITED) continue;

        visited[current_i][current_j] = VISITED;

        for (direction d = 0; d < NB_DIRS; d++) {
            uint i_next, j_next;

            if (game_get_ajacent_square(g, current_i, current_j, d, &i_next, &j_next)) {
                if (game_check_edge(g, current_i, current_j, d) == MATCH) {
                    if (visited[i_next][j_next] == UNVISITED) {
                        stack[stack_size][0] = i_next;
                        stack[stack_size][1] = j_next;
                        stack_size++;
                    }
                }
            }
        }
    }

    for (uint i = 0; i < size; i++) {
        for (uint j = 0; j < size; j++) {
            if (game_get_piece_shape(g, i, j) != EMPTY && visited[i][j] == UNVISITED) {
                return false;
            }
        }
    }

    return true;
}