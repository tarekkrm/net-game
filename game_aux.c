#include "game_aux.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_struct.h"

#define UNVISITED 0
#define VISITED 1

void game_print(cgame g) {
  if (g == NULL) {
    fprintf(stderr, "Error: Invalid parameter in game_print.\n");
    exit(EXIT_FAILURE);
  }

  uint height = g->nb_rows;
  uint width = g->nb_cols;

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
    printf("%d |", row);
    for (uint col = 0; col < width; col++) {
      shape s = game_get_piece_shape(g, row, col);
      direction d = game_get_piece_orientation(g, row, col);

      // Utilisation de switch pour une meilleure lisibilité
      const char* c = "?";
      switch (s) {
        case EMPTY:
          c = " ";
          break;
        case ENDPOINT:
          c = (d == NORTH) ? "^" : (d == SOUTH) ? "v" : (d == EAST) ? ">" : "<";
          break;
        case SEGMENT:
          c = (d == NORTH || d == SOUTH) ? "|" : "-";
          break;
        case CORNER:
          c = (d == NORTH) ? "└" : (d == SOUTH) ? "┐" : (d == EAST) ? "┌" : "┘";
          break;
        case TEE:
          c = (d == NORTH) ? "┴" : (d == SOUTH) ? "┬" : (d == EAST) ? "├" : "┤";
          break;
        case CROSS:
          c = "┼";
          break;
        default:
          fprintf(stderr, "Warning: Unknown shape in game_print.\n");
          break;
      }

      printf("%s ", c);
    }
    printf("|\n");
  }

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

  g->wrapping = false;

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

  g->wrapping = false;

  return g;
}

bool game_get_ajacent_square(cgame g, uint i, uint j, direction d,
                             uint* pi_next, uint* pj_next) {
  if (!g || !pi_next || !pj_next || i >= g->nb_rows || j >= g->nb_cols) {
    fprintf(stderr, "Error: Invalid parameter in game_get_ajacent_square.\n");
    return false;
  }

  *pi_next = i;
  *pj_next = j;

  switch (d) {
    case NORTH:
      *pi_next = (g->wrapping && i == 0) ? g->nb_rows - 1 : i - 1;
      break;
    case SOUTH:
      *pi_next = (g->wrapping && i == g->nb_rows - 1) ? 0 : i + 1;
      break;
    case EAST:
      *pj_next = (g->wrapping && j == g->nb_cols - 1) ? 0 : j + 1;
      break;
    case WEST:
      *pj_next = (g->wrapping && j == 0) ? g->nb_cols - 1 : j - 1;
      break;
    default:
      fprintf(stderr, "Error: Invalid direction in game_get_ajacent_square.\n");
      return false;
  }

  return (g->wrapping || (*pi_next < g->nb_rows && *pj_next < g->nb_cols));
}

bool game_has_half_edge(cgame g, uint i, uint j, direction d) {
  if (!g || i >= g->nb_rows || j >= g->nb_cols) {
    fprintf(stderr, "Erreur : Paramètres invalides dans game_has_half_edge.\n");
    return false;
  }

  // Récupérer la forme et l'orientation de la pièce
  shape piece = g->shapes[i * g->nb_cols + j];
  direction orientation = g->orientations[i * g->nb_cols + j];

  switch (piece) {
    case EMPTY:
      return false;

    case CROSS:
      return true;

    case SEGMENT:
      return (d == orientation || d == (orientation + 2) % NB_DIRS);

    case ENDPOINT:
      return (d == orientation);

    case TEE:
      return (d != (orientation + 2) % NB_DIRS);

    case CORNER:
      return (d == orientation || d == (orientation + 1) % NB_DIRS);

    default:
      fprintf(stderr, "Erreur : Forme inconnue dans game_has_half_edge.\n");
      return false;
  }
}

edge_status game_check_edge(cgame g, uint i, uint j, direction d) {
  if (!g || i >= g->nb_rows || j >= g->nb_cols) {
    fprintf(stderr, "Error: Invalid parameter in game_check_edge.\n");
    return NOEDGE;
  }

  uint pi_next, pj_next;
  if (game_get_ajacent_square(g, i, j, d, &pi_next, &pj_next)) {
    bool has_edge = game_has_half_edge(g, i, j, d);
    bool has_next_edge =
        game_has_half_edge(g, pi_next, pj_next, (d + 2) % NB_DIRS);
    return (has_edge && has_next_edge)   ? MATCH
           : (has_edge || has_next_edge) ? MISMATCH
                                         : NOEDGE;
  }

  return game_has_half_edge(g, i, j, d) ? MISMATCH : NOEDGE;
}
bool game_is_well_paired(cgame g) {
  if (!g) {
    fprintf(stderr, "Error: Invalid parameter in game_is_well_paired.\n");
    return false;
  }

  for (uint i = 0; i < g->nb_rows; i++) {
    for (uint j = 0; j < g->nb_cols; j++) {
      for (direction d = 0; d < NB_DIRS; d++) {
        if (game_check_edge(g, i, j, d) == MISMATCH) return false;
      }
    }
  }
  return true;
}

/* ************************************************************************** */

/* square colors used in BFS algorithm */
typedef enum {
  WHITE, /* square not yet visited  */
  GRAY,  /* square partially visited */
  BLACK, /* square fully visited (included all its neighbors) */
} bfscolor;

bool game_is_connected(cgame g) {
  /* In this algorithm, we assume all pieces are well paired (no edge mismatch).
   */

  assert(g);
  uint nb_cols = g->nb_cols;
  uint nb_rows = g->nb_rows;

  // check precondition, but it should be already checked by the caller!
  if (!game_is_well_paired(g)) return false;

  /* initialize visited array */
  bfscolor visited[nb_rows][nb_cols];
  for (uint i = 0; i < nb_rows; i++)
    for (uint j = 0; j < nb_cols; j++) {
      shape s = game_get_piece_shape(g, i, j);
      visited[i][j] = WHITE;
      if (s == EMPTY) visited[i][j] = BLACK;
    }

  /* lookup for a first square to start BFS */
  bool start_found = false;
  for (uint i = 0; i < nb_rows; i++)
    for (uint j = 0; j < nb_cols; j++) {
      if (visited[i][j] == WHITE && !start_found) {
        visited[i][j] = GRAY;
        start_found = true;
      }
    }

  /* BFS Algorithm */
  bool new_visited = false;
  do {
    new_visited = false;
    for (uint i = 0; i < nb_rows; i++)
      for (uint j = 0; j < nb_cols; j++)
        /* if the square (i,j) has been already visited, then we mark all its
         * connected neighbors as visited...  */
        if (visited[i][j] == GRAY) {
          for (direction d = 0; d < NB_DIRS; d++) {
            if (!game_has_half_edge(g, i, j, d)) continue;
            uint nexti, nextj;
            bool next = game_get_ajacent_square(g, i, j, d, &nexti, &nextj);
            if (!next) {
              fprintf(stderr,
                      "Error: game_get_ajacent_square returned false.\n");
              exit(EXIT_FAILURE);
            }

            edge_status es = game_check_edge(g, i, j, d);
            if (es != MATCH) {
              fprintf(stderr, "Error: Edge mismatch detected.\n");
              exit(EXIT_FAILURE);
            }

            if (visited[nexti][nextj] == WHITE) {
              visited[nexti][nextj] = GRAY;
              new_visited = true;
            }
          }
          /* now, we will not come back to this square... */
          visited[i][j] = BLACK;
        }
  } while (new_visited == true);

  // check all squares have been visited
  for (uint i = 0; i < nb_rows; i++)
    for (uint j = 0; j < nb_cols; j++) {
      if (visited[i][j] != BLACK) {
        return false;
      }
    }

  return true;
}

/* ************************************************************************** */
