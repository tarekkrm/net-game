#include "game_tools.h"

#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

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
