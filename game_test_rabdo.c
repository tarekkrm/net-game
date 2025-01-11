#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

bool test_dummy() { return true; }

bool test_new_empty(void) {
  // Créer un jeu vide
  game g = game_new_empty();
  if (!g) {
    return false;
  }

  // Vérification des dimensions par défaut
  if (game_nb_rows(g) != DEFAULT_SIZE || game_nb_cols(g) != DEFAULT_SIZE) {
    game_delete(g);
    return false;
  }

  // Vérification du wrapping (devrait être désactivé)
  if (game_is_wrapping(g)) {
    game_delete(g);
    return false;
  }

  // Vérification des shapes et orientations
  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY ||
          game_get_piece_orientation(g, i, j) != NORTH) {
        game_delete(g);
        return false;
      }
    }
  }

  game_delete(g);
  return true;
}

bool test_new(void) {
  shape* shapes = malloc(DEFAULT_SIZE * DEFAULT_SIZE * sizeof(shape));
  direction* orientations =
      malloc(DEFAULT_SIZE * DEFAULT_SIZE * sizeof(direction));
  if (!shapes || !orientations) {
    free(shapes);
    free(orientations);
    return false;
  }

  // Initialisation des shapes et orientations
  for (uint i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++) {
    shapes[i] = CORNER;
    orientations[i] = SOUTH;
  }

  // Création d'un jeu avec données fournies
  game g = game_new(shapes, orientations);
  if (!g) {
    free(shapes);
    free(orientations);
    return false;
  }

  // Vérification des dimensions
  if (game_nb_rows(g) != DEFAULT_SIZE || game_nb_cols(g) != DEFAULT_SIZE) {
    game_delete(g);
    free(shapes);
    free(orientations);
    return false;
  }

  // Vérification du wrapping (doit être désactivé)
  if (game_is_wrapping(g)) {
    game_delete(g);
    free(shapes);
    free(orientations);
    return false;
  }

  // Vérification des shapes et orientations
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(g, i, j) != CORNER ||
          game_get_piece_orientation(g, i, j) != SOUTH) {
        game_delete(g);
        free(shapes);
        free(orientations);
        return false;
      }
    }
  }

  // Création d'un jeu avec valeurs par défaut
  game g_default = game_new(NULL, NULL);
  if (!g_default) {
    game_delete(g);
    free(shapes);
    free(orientations);
    return false;
  }

  // Vérification des valeurs par défaut
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(g_default, i, j) != EMPTY ||
          game_get_piece_orientation(g_default, i, j) != NORTH) {
        game_delete(g_default);
        game_delete(g);
        free(shapes);
        free(orientations);
        return false;
      }
    }
  }

  // Nettoyage de la mémoire
  game_delete(g);
  game_delete(g_default);
  free(shapes);
  free(orientations);
  return true;
}

bool test_delete(void) {
  game g = game_default();
  if (!g) {
    fprintf(stderr, "Test échoué : Impossible de créer le jeu par défaut.\n");
    return false;
  }

  game_delete(g);

  return true;
}

bool test_equal(void) {
  // Créer deux jeux vides identiques
  game g1 = game_new_empty();
  game g2 = game_new_empty();
  if (!g1 || !g2) {
    if (g1) game_delete(g1);
    if (g2) game_delete(g2);
    return false;
  }

  // Vérifier que deux jeux vides sont égaux
  if (!game_equal(g1, g2, false)) {
    game_delete(g1);
    game_delete(g2);
    return false;
  }

  // Modifier l'un des jeux (changer la forme d'une pièce)
  game_set_piece_shape(g2, 0, 0, SEGMENT);
  if (game_equal(g1, g2, false)) {
    game_delete(g1);
    game_delete(g2);
    return false;
  }

  // Réinitialiser les jeux
  game_set_piece_shape(g2, 0, 0, EMPTY);

  // Tester avec l'option ignore_orientation
  game_set_piece_orientation(g1, 0, 0, EAST);
  if (!game_equal(g1, g2, true)) {
    game_delete(g1);
    game_delete(g2);
    return false;
  }

  game_delete(g1);
  game_delete(g2);
  return true;
}

bool test_won(void) {
  game g;

  // Cas 1: Well-paired but not connected
  g = game_new_empty();
  if (!g) return false;
  game_set_piece_shape(g, 0, 0, SEGMENT);
  game_set_piece_orientation(g, 0, 0, EAST);
  game_set_piece_shape(g, 0, 1, SEGMENT);
  game_set_piece_orientation(g, 0, 1, WEST);
  game_set_piece_shape(g, 4, 4, SEGMENT);
  game_set_piece_orientation(g, 4, 4, WEST);
  game_set_piece_shape(g, 4, 3, SEGMENT);
  game_set_piece_orientation(g, 4, 3, EAST);

  if (game_won(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);

  // Cas 2: Not well-paired but connected
  g = game_default_solution();
  if (!g) return false;
  game_set_piece_orientation(g, 0, 1, NORTH);
  if (game_won(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);

  // Cas 3: Not well-paired and not connected
  g = game_new_empty();
  if (!g) return false;
  game_set_piece_shape(g, 0, 0, ENDPOINT);
  game_set_piece_orientation(g, 0, 0, EAST);
  game_set_piece_shape(g, 4, 4, ENDPOINT);
  game_set_piece_orientation(g, 4, 4, WEST);
  if (game_won(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);

  // Cas 4: Well-paired and connected
  g = game_default_solution();
  if (!g) return false;
  if (!game_won(g)) {
    game_delete(g);
    return false;
  }
  game_delete(g);

  return true;
}

bool test_shuffle_orientation(void) {
  game g = game_new_empty();
  if (!g) return false;

  uint rows = game_nb_rows(g);
  uint cols = game_nb_cols(g);

  for (uint i = 0; i < rows; i++) {
    for (uint j = 0; j < cols; j++) {
      game_set_piece_shape(g, i, j, SEGMENT);
      game_set_piece_orientation(g, i, j, NORTH);
    }
  }

  g->wrapping = true;
  game g_copy = game_copy(g);
  if (!g_copy) {
    game_delete(g);
    return false;
  }

  game_shuffle_orientation(g);

  uint different_count = 0;
  for (uint i = 0; i < rows; i++) {
    for (uint j = 0; j < cols; j++) {
      if (game_get_piece_orientation(g, i, j) !=
          game_get_piece_orientation(g_copy, i, j)) {
        different_count++;
      }
    }
  }

  game_delete(g);
  game_delete(g_copy);
  return different_count > 0;
}

bool test_get_piece_orientation(void) {
  game g = game_new_empty_ext(3, 3, false);
  if (!g) return false;

  uint rows = game_nb_rows(g);
  uint cols = game_nb_cols(g);

  // Initialiser avec des formes et orientations
  for (uint i = 0; i < rows; i++) {
    for (uint j = 0; j < cols; j++) {
      game_set_piece_shape(g, i, j, CORNER);
      direction expected = (i + j) % NB_DIRS;
      game_set_piece_orientation(g, i, j, expected);
    }
  }

  // Vérifier les orientations dans les limites normales
  for (uint i = 0; i < rows; i++) {
    for (uint j = 0; j < cols; j++) {
      direction expected = (i + j) % NB_DIRS;
      if (game_get_piece_orientation(g, i, j) != expected) {
        game_delete(g);
        return false;
      }
    }
  }

  // Test du wrapping avec des indices valides
  game g_wrapped = game_new_empty_ext(3, 3, true);
  if (!g_wrapped) {
    game_delete(g);
    return false;
  }

  // Initialiser le jeu avec wrapping
  for (uint i = 0; i < rows; i++) {
    for (uint j = 0; j < cols; j++) {
      direction expected = (i + j) % NB_DIRS;
      game_set_piece_orientation(g_wrapped, i, j, expected);
    }
  }

  // Vérifier les indices avec wrapping en utilisant game_get_adjacent_square
  for (uint i = 0; i < rows; i++) {
    for (uint j = 0; j < cols; j++) {
      uint adj_i, adj_j;
      if (game_get_ajacent_square(g_wrapped, i, j, NORTH, &adj_i, &adj_j)) {
        direction expected = (adj_i + adj_j) % NB_DIRS;
        if (game_get_piece_orientation(g_wrapped, adj_i, adj_j) != expected) {
          game_delete(g);
          game_delete(g_wrapped);
          return false;
        }
      }
    }
  }

  game_delete(g);
  game_delete(g_wrapped);
  return true;
}

int main(int argc, char* argv[]) {
  if (argc == 1) {
    fprintf(stderr, "Error: aucun test spécifié!\n");
    exit(EXIT_FAILURE);
  }
  // start test
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;

  if (strcmp("dummy", argv[1]) == 0)
    ok = test_dummy();
  else if (strcmp("new_empty", argv[1]) == 0)
    ok = test_new_empty();
  else if (strcmp("new", argv[1]) == 0)
    ok = test_new();
  else if (strcmp("delete", argv[1]) == 0)
    ok = test_delete();
  else if (strcmp("equal", argv[1]) == 0)
    ok = test_equal();
  else if (strcmp("won", argv[1]) == 0)
    ok = test_won();
  else if (strcmp("shuffle_orientation", argv[1]) == 0)
    ok = test_shuffle_orientation();
  else if (strcmp("get_piece_orientation", argv[1]) == 0)
    ok = test_get_piece_orientation();
  else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  // print test result
  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}