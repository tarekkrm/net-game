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
  if (nb_cols * nb_rows < 2 || nb_empty > (nb_cols * nb_rows - 2) ||
      nb_extra > nb_empty) {
    fprintf(stderr, "invalid arguments!\n");
    return NULL;
  }
  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
  if (g = NULL) {
    fprintf(stderr, "impossible to create the game.\n");
    return NULL;
  }
  srand(time(NULL));

  uint i = (((double)rand() * nb_rows) / RAND_MAX);
  uint j = (((double)rand() * nb_cols) / RAND_MAX);
  game_set_piece_shape(g, i, j, SEGMENT);
  game_set_piece_orientation(g, i, j, EAST);
  game_set_piece_shape(g, i, j + 1, SEGMENT);
  game_set_piece_orientation(g, i, j + 1, WEST);

  uint d = (((double)rand() * NB_DIRS) / RAND_MAX);
  uint pieces_count = 2;  // Nous avons déjà placé 2 pièces
  while (pieces_count < (nb_rows * nb_cols - nb_empty)) {
    // Sélectionner une pièce existante au hasard
    uint x = rand() % nb_rows;
    uint y = rand() % nb_cols;

    if (game_get_piece_shape(g, x, y) == EMPTY)
      continue;  // Ignorer les cases vides

    // Sélectionner une direction aléatoire
    uint d = rand() % NB_DIRS;
    uint next_x, next_y;
    if (game_get_ajacent_square(g, x, y, d, &next_x, &next_y) &&
        game_get_piece_shape(g, next_x, next_y) == EMPTY) {
      _add_edge(g, x, y, d);
      pieces_count++;
    }
  }
  return g;
}