#include "game_tools.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

// @copyright University of Bordeaux. All rights reserved, 2024.

/* ************************************************************************** */

/** @brief Hard-coding of pieces (shape & orientation) in an integer array.
 * @details The 4 least significant bits encode the presence of an half-edge in
 * the N-E-S-W directions (in that order). Thus, binary coding 1100 represents
 * the piece "└" (a corner in north orientation).
 */
static uint _code[NB_SHAPES][NB_DIRS] = {
    {0b0000, 0b0000, 0b0000, 0b0000},  // EMPTY {" ", " ", " ", " "}
    {0b1000, 0b0100, 0b0010, 0b0001},  // ENDPOINT {"^", ">", "v", "<"},
    {0b1010, 0b0101, 0b1010, 0b0101},  // SEGMENT {"|", "-", "|", "-"},
    {0b1100, 0b0110, 0b0011, 0b1001},  // CORNER {"└", "┌", "┐", "┘"}
    {0b1101, 0b1110, 0b0111, 0b1011},  // TEE {"┴", "├", "┬", "┤"}
    {0b1111, 0b1111, 0b1111, 0b1111}   // CROSS {"+", "+", "+", "+"}
};

/* ************************************************************************** */

/** encode a shape and an orientation into an integer code */
static uint _encode_shape(shape s, direction o) { return _code[s][o]; }

/* ************************************************************************** */

/** decode an integer code into a shape and an orientation */
static bool _decode_shape(uint code, shape* s, direction* o) {
  assert(code >= 0 && code < 16);
  assert(s);
  assert(o);
  for (int i = 0; i < NB_SHAPES; i++)
    for (int j = 0; j < NB_DIRS; j++)
      if (code == _code[i][j]) {
        *s = i;
        *o = j;
        return true;
      }
  return false;
}

/* ************************************************************************** */

/** add an half-edge in the direction d */
static void _add_half_edge(game g, uint i, uint j, direction d) {
  assert(g);
  assert(i < game_nb_rows(g));
  assert(j < game_nb_cols(g));
  assert(d < NB_DIRS);

  shape s = game_get_piece_shape(g, i, j);
  direction o = game_get_piece_orientation(g, i, j);
  uint code = _encode_shape(s, o);
  uint mask = 0b1000 >> d;     // mask with half-edge in the direction d
  assert((code & mask) == 0);  // check there is no half-edge in the direction d
  uint newcode = code | mask;  // add the half-edge in the direction d
  shape news;
  direction newo;
  bool ok = _decode_shape(newcode, &news, &newo);
  assert(ok);
  game_set_piece_shape(g, i, j, news);
  game_set_piece_orientation(g, i, j, newo);
}

/* ************************************************************************** */

#define OPPOSITE_DIR(d) ((d + 2) % NB_DIRS)

/* ************************************************************************** */

/**
 * @brief Add an edge between two adjacent squares.
 * @details This is done by modifying the pieces of the two adjacent squares.
 * More precisely, we add an half-edge to each adjacent square, so as to build
 * an edge between these two squares.
 * @param g the game
 * @param i row index
 * @param j column index
 * @param d the direction of the adjacent square
 * @pre @p g must be a valid pointer toward a game structure.
 * @pre @p i < game height
 * @pre @p j < game width
 * @return true if an edge can be added, false otherwise
 */
static bool _add_edge(game g, uint i, uint j, direction d) {
  assert(g);
  assert(i < game_nb_rows(g));
  assert(j < game_nb_cols(g));
  assert(d < NB_DIRS);

  uint nexti, nextj;
  bool next = game_get_ajacent_square(g, i, j, d, &nexti, &nextj);
  if (!next) return false;

  // check if the two half-edges are free
  bool he = game_has_half_edge(g, i, j, d);
  if (he) return false;
  bool next_he = game_has_half_edge(g, nexti, nextj, OPPOSITE_DIR(d));
  if (next_he) return false;

  _add_half_edge(g, i, j, d);
  _add_half_edge(g, nexti, nextj, OPPOSITE_DIR(d));

  return true;
}

/* ************************************************************************** */

// Convertir un caractère en shape
shape char_to_shape(char c) {
  switch (c) {
    case 'E':
      return EMPTY;
    case 'N':
      return ENDPOINT;
    case 'S':
      return SEGMENT;
    case 'C':
      return CORNER;
    case 'T':
      return TEE;
    case 'X':
      return CROSS;
    default:
      fprintf(stderr, "Erreur : Shape invalide '%c' dans game_load()\n", c);
      exit(EXIT_FAILURE);
  }
}

// Convertir un caractère en direction
direction char_to_orientation(char c) {
  switch (c) {
    case 'N':
      return NORTH;
    case 'E':
      return EAST;
    case 'S':
      return SOUTH;
    case 'W':
      return WEST;
    default:
      fprintf(stderr, "Erreur : Orientation invalide '%c' dans game_load()\n",
              c);
      return NORTH;
  }
}

// Fonction pour charger un jeu depuis un fichier
game game_load(char* filename) {
  if (filename == NULL) {
    fprintf(stderr, "Erreur : Nom de fichier invalide.\n");
    exit(EXIT_FAILURE);
  }

  FILE* f = fopen(filename, "r");
  if (f == NULL) {
    fprintf(stderr, "Erreur : Impossible d'ouvrir le fichier %s.\n", filename);
    exit(EXIT_FAILURE);
  }

  uint nb_rows, nb_cols;
  int wrapping;

  // Lire les dimensions et le wrapping
  if (fscanf(f, "%u %u %d\n", &nb_rows, &nb_cols, &wrapping) != 3) {
    fprintf(stderr, "Erreur : Format de fichier invalide dans game_load().\n");
    fclose(f);
    exit(EXIT_FAILURE);
  }

  // Créer un nouveau jeu avec les dimensions lues
  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
  if (g == NULL) {
    fprintf(stderr, "Erreur : Impossible de créer le jeu.\n");
    fclose(f);
    exit(EXIT_FAILURE);
  }

  // Lire les pièces une par une
  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      char shape_char, orientation_char;

      // Lire une paire de caractères
      if (fscanf(f, " %c%c", &shape_char, &orientation_char) != 2) {
        fprintf(stderr,
                "Erreur : Données manquantes ou corrompues dans le fichier.\n");
        game_delete(g);
        fclose(f);
        exit(EXIT_FAILURE);
      }

      // Affecter les valeurs au jeu
      game_set_piece_shape(g, i, j, char_to_shape(shape_char));
      game_set_piece_orientation(g, i, j,
                                 char_to_orientation(orientation_char));
    }
  }

  fclose(f);
  return g;
}

// Convert shape to character
char shape_to_char(shape s) {
  switch (s) {
    case EMPTY:
      return 'E';
    case ENDPOINT:
      return 'N';
    case SEGMENT:
      return 'S';
    case CORNER:
      return 'C';
    case TEE:
      return 'T';
    case CROSS:
      return 'X';
    default:
      fprintf(stderr, "Error: Unknown shape in shape_to_char().\n");
      return '?';
  }
}

// Convert direction to character
char direction_to_char(direction d) {
  switch (d) {
    case NORTH:
      return 'N';
    case EAST:
      return 'E';
    case SOUTH:
      return 'S';
    case WEST:
      return 'W';
    default:
      fprintf(stderr, "Error: Unknown direction in direction_to_char().\n");
      return '?';
  }
}

void game_save(cgame g, char* filename) {
  if (g == NULL || filename == NULL) {
    fprintf(stderr, "Invalid parameter!\n");
    exit(EXIT_FAILURE);
  }

  FILE* f = fopen(filename, "w");
  if (f == NULL) {
    fprintf(stderr, "File can't be opened!\n");
    exit(EXIT_FAILURE);
  }

  // Get the number of rows and columns in the game grid
  uint nb_rows = game_nb_rows(g);
  uint nb_cols = game_nb_cols(g);

  // Write the grid dimensions and wrapping mode to the file
  if (fprintf(f, "%u %u %d\n", nb_rows, nb_cols, game_is_wrapping(g)) < 0) {
    fprintf(stderr, "Error writing to file %s.\n", filename);
    fclose(f);
    return;
  }

  // Iterate through the grid and write the shape and orientation of each piece
  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      shape s = game_get_piece_shape(g, i, j);
      direction d = game_get_piece_orientation(g, i, j);
      if (fprintf(f, "%c%c ", shape_to_char(s), direction_to_char(d)) < 0) {
        fprintf(stderr, "Error writing game data to %s.\n", filename);
        fclose(f);
        return;
      }  // Print as characters
    }
    fprintf(f, "\n");
  }

  fclose(f);
}

game game_random(uint nb_rows, uint nb_cols, bool wrapping, uint nb_empty,
                 uint nb_extra) {
  if (nb_rows * nb_cols < 2 || nb_empty > (nb_rows * nb_cols - 2)) {
    fprintf(stderr, "Invalid arguments!\n");
    return NULL;
  }
  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
  if (g == NULL) {
    fprintf(stderr, "Impossible to create the game.\n");
    return NULL;
  }

  // srand(time(NULL));

  // Total number of non-empty pieces to create
  uint total_pieces = nb_rows * nb_cols - nb_empty;

  // Place the initial two connected pieces (as endpoints)
  uint start_i, start_j, d;
  uint adj_i, adj_j;
  do {
    start_i = rand() % nb_rows;
    start_j = rand() % nb_cols;
    d = rand() % NB_DIRS;
  } while (!game_get_ajacent_square(g, start_i, start_j, d, &adj_i, &adj_j));
  // Instead of SEGMENT, use ENDPOINT so that the two-piece solution is as
  // described (> < or v ^).
  game_set_piece_shape(g, start_i, start_j, ENDPOINT);
  game_set_piece_orientation(g, start_i, start_j, d);
  game_set_piece_shape(g, adj_i, adj_j, ENDPOINT);
  game_set_piece_orientation(g, adj_i, adj_j, OPPOSITE_DIR(d));

  uint pieces_count = 2;  // Two pieces are already placed

  while (pieces_count < total_pieces) {
    // Build a list of candidate moves.
    // A candidate is any cell (i,j) that is non-empty and has at least one
    // adjacent empty cell. We store the candidate’s row, column, and the
    // direction toward the empty neighbor in parallel arrays.
    uint candidate_i[4 * nb_rows * nb_cols];
    uint candidate_j[4 * nb_rows * nb_cols];
    uint candidate_d[4 * nb_rows * nb_cols];
    uint nb_candidates = 0;

    for (uint i = 0; i < nb_rows; i++) {
      for (uint j = 0; j < nb_cols; j++) {
        if (game_get_piece_shape(g, i, j) != EMPTY) {  // any non-empty cell
          for (uint dir = 0; dir < NB_DIRS; dir++) {
            uint ni, nj;
            if (game_get_ajacent_square(g, i, j, dir, &ni, &nj)) {
              if (game_get_piece_shape(g, ni, nj) ==
                  EMPTY) {  // adjacent empty cell found
                candidate_i[nb_candidates] = i;
                candidate_j[nb_candidates] = j;
                candidate_d[nb_candidates] = dir;
                nb_candidates++;
              }
            }
          }
        }
      }
    }

    if (nb_candidates == 0) {
      fprintf(stderr,
              "No candidate found to add a new piece. This should not happen "
              "in a well-formed game.\n");
      break;
    }

    uint idx = rand() % nb_candidates;
    if (_add_edge(g, candidate_i[idx], candidate_j[idx], candidate_d[idx])) {
      pieces_count++;
    }
  }

  // Add extra edges if requested
  for (uint extra = 0; extra < nb_extra; extra++) {
    uint candidate_i[4 * nb_rows * nb_cols];
    uint candidate_j[4 * nb_rows * nb_cols];
    uint candidate_d[4 * nb_rows * nb_cols];
    uint nb_candidates = 0;
    // Here we search for candidate edges between two adjacent non-empty cells
    // that are not already connected.
    for (uint i = 0; i < nb_rows; i++) {
      for (uint j = 0; j < nb_cols; j++) {
        if (game_get_piece_shape(g, i, j) != EMPTY) {
          for (uint dir = 0; dir < NB_DIRS; dir++) {
            uint ni, nj;
            if (game_get_ajacent_square(g, i, j, dir, &ni, &nj)) {
              if (game_get_piece_shape(g, ni, nj) != EMPTY &&
                  !game_has_half_edge(g, i, j, dir) &&
                  !game_has_half_edge(g, ni, nj, OPPOSITE_DIR(dir))) {
                candidate_i[nb_candidates] = i;
                candidate_j[nb_candidates] = j;
                candidate_d[nb_candidates] = dir;
                nb_candidates++;
              }
            }
          }
        }
      }
    }
    if (nb_candidates == 0) break;
    uint idx = rand() % nb_candidates;
    _add_edge(g, candidate_i[idx], candidate_j[idx], candidate_d[idx]);
  }

  return g;
}

static bool is_locally_valid(game g, uint i, uint j, int current_pos) {
    for (direction d = NORTH; d <= WEST; d++) {
        uint next_i, next_j;
        if (game_get_ajacent_square(g, i, j, d, &next_i, &next_j)) {
            int neighbor_pos = next_i * game_nb_cols(g) + next_j;
            if (neighbor_pos < current_pos) {  // Vérifie seulement les cases déjà placées
                if (game_check_edge(g, i, j, d) == MISMATCH) {
                    return false;  // Conflit avec un voisin déjà placé
                }
            }
        } else if (game_has_half_edge(g, i, j, d)) {
            // Ne pas rejeter si le voisin n’est pas encore placé
            continue;
        }
    }
    return true;
}

static bool solve_recursive(game g, int pos, bool find_one, uint* count) {
    uint nb_rows = game_nb_rows(g);
    uint nb_cols = game_nb_cols(g);

    if (pos == nb_rows * nb_cols) {
        if (game_won(g)) {
            game_print(g);  // Pour debug
            printf("Solution trouvée !\n");
            if (find_one) return true;
            (*count)++;
        }
        return false;
    }

    uint i = pos / nb_cols;
    uint j = pos % nb_cols;
    shape s = game_get_piece_shape(g, i, j);

    if (s == EMPTY) {
        game_set_piece_orientation(g, i, j, NORTH);
        return solve_recursive(g, pos + 1, find_one, count);
    } else if (s == CROSS) {
        game_set_piece_orientation(g, i, j, NORTH);
        if (is_locally_valid(g, i, j, pos)) {
            return solve_recursive(g, pos + 1, find_one, count);
        }
        return false;
    } else if (s == SEGMENT) {
        bool found = false;
        direction dirs[2] = {NORTH, EAST};
        for (int k = 0; k < 2; k++) {
            game_set_piece_orientation(g, i, j, dirs[k]);
            if (is_locally_valid(g, i, j, pos) && solve_recursive(g, pos + 1, find_one, count)) {
                if (find_one) return true;
                found = true;
            }
        }
        return found;
    } else {  // ENDPOINT, CORNER, TEE
        bool found = false;
        for (direction d = NORTH; d <= WEST; d++) {
            game_set_piece_orientation(g, i, j, d);
            if (is_locally_valid(g, i, j, pos) && solve_recursive(g, pos + 1, find_one, count)) {
                if (find_one) return true;
                found = true;
            }
        }
        return found;
    }
}

bool game_solve(game g) {
    game g_copy = game_copy(g);
    printf("Grille initiale :\n");
    game_print(g_copy);  // Vérifie la grille chargée
    uint count = 0;
    bool found = solve_recursive(g_copy, 0, true, &count);
    if (found) {
        for (uint i = 0; i < game_nb_rows(g); i++) {
            for (uint j = 0; j < game_nb_cols(g); j++) {
                game_set_piece_orientation(g, i, j, game_get_piece_orientation(g_copy, i, j));
            }
        }
    }
    game_delete(g_copy);
    return found;
}

uint game_nb_solutions(cgame g) {
    if (g == NULL) {
        return 0;  // Cas d'erreur
    }

    game g_copy = game_copy(g);  // Travaille sur une copie pour ne pas modifier l'original
    if (g_copy == NULL) {
        return 0;  // Échec de la copie
    }

    uint count = 0;
    solve_recursive(g_copy, 0, false, &count);  // find_one = false pour compter toutes les solutions
    game_delete(g_copy);
    return count;
}