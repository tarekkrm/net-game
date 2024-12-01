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
   if (g == NULL) {
        printf("Invalid parameter!\n");
        exit(EXIT_FAILURE);
  }

    game_set_piece_shape(g, 0, 0, CORNER);
    game_set_piece_orientation(g, 0, 0, SOUTH);

    game_set_piece_shape(g, 0, 1, ENDPOINT);
    game_set_piece_orientation(g, 0, 1, NORTH);

    game_set_piece_shape(g, 0, 2, ENDPOINT);
    game_set_piece_orientation(g, 0, 2, WEST);

    game_set_piece_shape(g, 0, 3, CORNER);
    game_set_piece_orientation(g, 0, 3, WEST);

    game_set_piece_shape(g, 0, 4, ENDPOINT);
    game_set_piece_orientation(g, 0, 4, SOUTH);

    game_set_piece_shape(g, 1, 0, TEE);
    game_set_piece_orientation(g, 1, 0, NORTH);

    game_set_piece_shape(g, 1, 1, TEE);
    game_set_piece_orientation(g, 1, 1, EAST);

    game_set_piece_shape(g, 1, 2, TEE);
    game_set_piece_orientation(g, 1, 2, SOUTH);

    game_set_piece_shape(g, 1, 3, TEE);
    game_set_piece_orientation(g, 1, 3, WEST);

    game_set_piece_shape(g, 1, 4, TEE);
    game_set_piece_orientation(g, 1, 4, WEST);

    game_set_piece_shape(g, 2, 0, ENDPOINT);
    game_set_piece_orientation(g, 2, 0, EAST);

    game_set_piece_shape(g, 2, 1, ENDPOINT);
    game_set_piece_orientation(g, 2, 1, NORTH);

    game_set_piece_shape(g, 2, 2, TEE);
    game_set_piece_orientation(g, 2, 2, EAST);

    game_set_piece_shape(g, 2, 3, ENDPOINT);
    game_set_piece_orientation(g, 2, 3, WEST);

    game_set_piece_shape(g, 2, 4, SEGMENT);
    game_set_piece_orientation(g, 2, 4, EAST);

    game_set_piece_shape(g, 3, 0, ENDPOINT);
    game_set_piece_orientation(g, 3, 0, SOUTH);

    game_set_piece_shape(g, 3, 1, TEE);
    game_set_piece_orientation(g, 3, 1, NORTH);

    game_set_piece_shape(g, 3, 2, TEE);
    game_set_piece_orientation(g, 3, 2, SOUTH);

    game_set_piece_shape(g, 3, 3, CORNER);
    game_set_piece_orientation(g, 3, 3, SOUTH);

    game_set_piece_shape(g, 3, 4, SEGMENT);
    game_set_piece_orientation(g, 3, 4, NORTH);

    game_set_piece_shape(g, 4, 0, ENDPOINT);
    game_set_piece_orientation(g, 4, 0, EAST);

    game_set_piece_shape(g, 4, 1, TEE);
    game_set_piece_orientation(g, 4, 1, EAST);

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
    if (g == NULL)
        return NULL;

    
    game_set_piece_shape(g, 0, 0, CORNER);
    game_set_piece_orientation(g, 0, 0, SOUTH); 
    game_set_piece_shape(g, 0, 1, ENDPOINT);
    game_set_piece_orientation(g, 0, 1, NORTH); 
    game_set_piece_shape(g, 0, 2, ENDPOINT);
    game_set_piece_orientation(g, 0, 2, WEST); 
    game_set_piece_shape(g, 0, 3, CORNER);
    game_set_piece_orientation(g, 0, 3, WEST);
    game_set_piece_shape(g, 0, 4, ENDPOINT);
    game_set_piece_orientation(g, 0, 4, SOUTH); 
    
    game_set_piece_shape(g, 1, 0, TEE);
    game_set_piece_orientation(g, 1, 0, NORTH); 
    game_set_piece_shape(g, 1, 1, TEE);
    game_set_piece_orientation(g, 1, 1, EAST); 
    game_set_piece_shape(g, 1, 2, TEE);
    game_set_piece_orientation(g, 1, 2, SOUTH);
    game_set_piece_shape(g, 1, 3, TEE);
    game_set_piece_orientation(g, 1, 3, WEST); 
    game_set_piece_shape(g, 1, 4, TEE);
    game_set_piece_orientation(g, 1, 4, WEST); 
    
    game_set_piece_shape(g, 2, 0, ENDPOINT);
    game_set_piece_orientation(g, 2, 0, EAST); 
    game_set_piece_shape(g, 2, 1, ENDPOINT);
    game_set_piece_orientation(g, 2, 1, NORTH); 
    game_set_piece_shape(g, 2, 2, TEE);
    game_set_piece_orientation(g, 2, 2, EAST); 
    game_set_piece_shape(g, 2, 3, ENDPOINT);
    game_set_piece_orientation(g, 2, 3, WEST); 
    game_set_piece_shape(g, 2, 4, SEGMENT);
    game_set_piece_orientation(g, 2, 4, EAST); 

    
    game_set_piece_shape(g, 3, 0, ENDPOINT);
    game_set_piece_orientation(g, 3, 0, SOUTH);
    game_set_piece_shape(g, 3, 1, TEE);
    game_set_piece_orientation(g, 3, 1, NORTH); 
    game_set_piece_shape(g, 3, 2, TEE);
    game_set_piece_orientation(g, 3, 2, SOUTH); 
    game_set_piece_shape(g, 3, 3, CORNER);
    game_set_piece_orientation(g, 3, 3, SOUTH); 
    game_set_piece_shape(g, 3, 4, SEGMENT);
    game_set_piece_orientation(g, 3, 4, NORTH); 

    game_set_piece_shape(g, 4, 0, ENDPOINT);
    game_set_piece_orientation(g, 4, 0, EAST); 
    game_set_piece_shape(g, 4, 1, TEE);
    game_set_piece_orientation(g, 4, 1, EAST); 
    game_set_piece_shape(g, 4, 2, ENDPOINT);
    game_set_piece_orientation(g, 4, 2, SOUTH); 
    game_set_piece_shape(g, 4, 3, ENDPOINT);
    game_set_piece_orientation(g, 4, 3, EAST); 
    game_set_piece_shape(g, 4, 4, ENDPOINT);
    game_set_piece_orientation(g, 4, 4, SOUTH); 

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
     // Only check EAST and SOUTH directions
    // because each edge is shared between two squares
    // ensures all edges are validated
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            if (game_check_edge(g, i, j, NORTH) == NOEDGE || game_check_edge(g, i, j, SOUTH) == NOEDGE || game_check_edge(g, i, j, EAST) == NOEDGE || game_check_edge(g, i, j, WEST) == NOEDGE) {
                return false;
            }
        }
    }
    return true;
}
// tarek & rani

void mark_connected(cgame g, int** visited, uint i, uint j) {
    if (g == NULL || visited == NULL){
        fprintf(stderr, "Invalid parameter!\n");
        exit(EXIT_FAILURE);
    }
    if (visited[i][j] == VISITED) {
        return;
    }

    visited[i][j] = VISITED; 
    // On verifie les 4 directions
    for (direction d = NORTH; d <= WEST; ++d) {
        uint ni, nj;
        if (game_get_ajacent_square(g, i, j, d, &ni, &nj)) {
            if (game_check_edge(g, i, j, d) == MATCH && game_get_piece_shape(g, ni, nj) != EMPTY) {
                mark_connected(g, visited, ni, nj);
            }
        }
    }
}

bool game_is_connected(cgame g) {
  if (g == NULL){
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }

    uint width = DEFAULT_SIZE;  
    uint height = DEFAULT_SIZE;

    int** visited = calloc(height, sizeof(int*));
    if (visited == NULL) {
        fprintf(stderr, "Not enough memory!\n");
        exit(EXIT_FAILURE);
    }

    for (uint i = 0; i < height; ++i) {
        visited[i] = calloc(width, sizeof(int));
        if (visited[i] == NULL) {
            fprintf(stderr, "Not enough memory!\n");
            free(visited);
            exit(EXIT_FAILURE);
        }
    }

    uint start_i = 0, start_j = 0;
    bool found_start = false;
    for(uint i = 0; i < height && !found_start; ++i) {
        for (uint j = 0; j <width; ++j) {
            if (game_get_piece_shape(g, i, j)!= EMPTY) {
                start_i = i;
                start_j = j;
                found_start = true;
                break;
            }
        }
    }

    if (!found_start) {
        for (uint i = 0; i < height; ++i) {
            free(visited[i]);
        }
        free(visited);
        return false; //the board is not connected if there are no non-empty pieces
    }

    mark_connected(g, visited, start_i, start_j);

    for (uint i = 0; i < height; ++i) {
        for (uint j = 0; j < width; ++j) {
            if (game_get_piece_shape(g, i, j) != EMPTY && visited[i][j] != VISITED) {
                for (uint k = 0; k < height; ++k) {
                    free(visited[k]);
                }
                free(visited);
                return false; // Found a non-empty piece that is not connected
            }
        }
    }

    for (uint i = 0; i < height; ++i) {
        free(visited[i]);
    }
    free(visited);

    return true; // All non-empty pieces are connected
}