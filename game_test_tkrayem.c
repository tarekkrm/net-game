#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

bool test_dummy() { return true; }

bool test_set_piece_shape() {
  game g = game_new_empty();
  if (!g) return false;

  // Test sans wrapping
  g->wrapping = false;
  game_set_piece_shape(g, 0, 0, SEGMENT);
  if (game_get_piece_shape(g, 0, 0) != SEGMENT) {
    fprintf(stderr, "Test échoué : Forme incorrecte sans wrapping\n");
    game_delete(g);
    return false;
  }

  // Test avec wrapping
  g->wrapping = true;
  game_set_piece_shape(g, g->nb_rows, g->nb_cols, CORNER);
  if (game_get_piece_shape(g, 0, 0) != CORNER) {
    fprintf(stderr, "Test échoué : Forme incorrecte avec wrapping\n");
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}

bool test_set_piece_orientation() {
  game g = game_new_empty();
  if (!g) return false;

  // Test sans wrapping
  g->wrapping = false;
  game_set_piece_orientation(g, 0, 0, SOUTH);
  if (game_get_piece_orientation(g, 0, 0) != SOUTH) {
    fprintf(stderr, "Test échoué : Orientation incorrecte sans wrapping\n");
    game_delete(g);
    return false;
  }

  // Test avec wrapping
  g->wrapping = true;
  game_set_piece_orientation(g, g->nb_rows, g->nb_cols, EAST);
  if (game_get_piece_orientation(g, 0, 0) != EAST) {
    fprintf(stderr, "Test échoué : Orientation incorrecte avec wrapping\n");
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}

bool test_play_move() {
  game g = game_new_empty();
  if (!g) {
    fprintf(stderr, "Test échoué : Impossible de créer le jeu.\n");
    return false;
  }

  // Initialisation d'une pièce
  game_set_piece_orientation(g, 0, 0, NORTH);

  // Effectuer un mouvement (1 rotation horaire)
  game_play_move(g, 0, 0, 1);
  if (game_get_piece_orientation(g, 0, 0) != EAST) {
    fprintf(stderr, "Test échoué : Rotation incorrecte vers l'est.\n");
    game_delete(g);
    return false;
  }

  // Effectuer un mouvement anti-horaire (-2 rotations)
  game_play_move(g, 0, 0, -2);
  if (game_get_piece_orientation(g, 0, 0) != WEST) {
    fprintf(stderr, "Test échoué : Rotation incorrecte vers l'ouest.\n");
    game_delete(g);
    return false;
  }

  // Effectuer un autre mouvement (3 rotations horaires)
  game_play_move(g, 0, 0, 3);
  if (game_get_piece_orientation(g, 0, 0) != SOUTH) {
    fprintf(stderr, "Test échoué : Rotation incorrecte vers le sud.\n");
    game_delete(g);
    return false;
  }

  game_delete(g);
  printf("Test réussi : test_play_move.\n");
  return true;
}

bool test_is_well_paired(void) {
  // Test 1: Un jeu solution par défaut (doit être bien apparié)
  game g = game_default_solution();
  if (!g) {
    fprintf(stderr,
            "Test échoué : Impossible de créer le jeu solution par défaut.\n");
    return false;
  }

  if (!game_is_well_paired(g)) {
    fprintf(
        stderr,
        "Test échoué : Le jeu solution par défaut n'est pas bien apparié.\n");
    game_delete(g);
    return false;
  }
  game_delete(g);

  // Test 2: Un jeu avec des pièces non appariées
  g = game_new_empty();
  if (!g) {
    fprintf(stderr, "Test échoué : Impossible de créer un jeu vide.\n");
    return false;
  }

  // On place des pièces de manière incorrecte
  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      game_set_piece_shape(g, i, j, CORNER);
      game_set_piece_orientation(g, i, j, (i + j) % NB_DIRS);
    }
  }

  if (game_is_well_paired(g)) {
    fprintf(stderr,
            "Test échoué : Le jeu avec des pièces incorrectes est considéré "
            "comme bien apparié.\n");
    game_delete(g);
    return false;
  }
  game_delete(g);

  // Test 3: Jeu avec une seule pièce (ne doit pas être bien apparié)
  g = game_new_empty();
  if (!g) {
    fprintf(stderr, "Test échoué : Impossible de créer un jeu vide.\n");
    return false;
  }

  game_set_piece_shape(g, 0, 0, SEGMENT);
  if (game_is_well_paired(g)) {
    fprintf(stderr,
            "Test échoué : Un jeu avec une seule pièce est considéré comme "
            "bien apparié.\n");
    game_delete(g);
    return false;
  }
  game_delete(g);

  // Test 4: Jeu avec des pièces partiellement appariées
  g = game_new_empty();
  if (!g) {
    fprintf(stderr, "Test échoué : Impossible de créer un jeu vide.\n");
    return false;
  }

  game_set_piece_shape(g, 0, 0, CORNER);
  game_set_piece_orientation(g, 0, 0, NORTH);
  game_set_piece_shape(g, 1, 0, CORNER);
  game_set_piece_orientation(g, 1, 0, SOUTH);
  game_set_piece_shape(g, 2, 0, SEGMENT);
  game_set_piece_orientation(g, 2, 0, EAST);

  if (game_is_well_paired(g)) {
    fprintf(stderr,
            "Test échoué : Un jeu partiellement apparié est considéré comme "
            "bien apparié.\n");
    game_delete(g);
    return false;
  }
  game_delete(g);

  // Test 5: Jeu avec des pièces non appariées par défaut
  g = game_default();
  if (!g) {
    fprintf(stderr, "Test échoué : Impossible de créer le jeu par défaut.\n");
    return false;
  }

  if (game_is_well_paired(g)) {
    fprintf(
        stderr,
        "Test échoué : Le jeu par défaut est considéré comme bien apparié.\n");
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}
bool test_is_connected_wrapping_cases(void) {
  game g = game_new_empty_ext(3, 3, true);
  game_set_piece_shape(g, 0, 0, SEGMENT);
  game_set_piece_orientation(g, 0, 0, WEST);
  game_set_piece_shape(g, 0, 2, SEGMENT);
  game_set_piece_orientation(g, 0, 2, EAST);

  if (!game_is_connected(g)) {
    fprintf(stderr, "Erreur : Connexion horizontale avec wrapping échouée.\n");
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}

bool test_is_connected(void) {
  // Test 1: Grille vide
  game g = game_new_empty_ext(3, 3, false);
  if (!game_is_connected(g)) {
    fprintf(stderr, "Erreur : Une grille vide devrait être connectée.\n");
    game_delete(g);
    return false;
  }
  game_delete(g);

  // Test 2: Grille avec des pièces `CROSS`
  g = game_new_empty_ext(3, 3, false);
  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      game_set_piece_shape(g, i, j, CROSS);
    }
  }
  if (!game_is_connected(g)) {
    fprintf(stderr, "Erreur : Grille avec CROSS non connectée.\n");
    game_delete(g);
    return false;
  }
  game_delete(g);

  // Test 3: Grille avec wrapping activé
  g = game_new_empty_ext(3, 3, true);
  game_set_piece_shape(g, 0, 0, SEGMENT);
  game_set_piece_orientation(g, 0, 0, WEST);
  game_set_piece_shape(g, 0, 2, SEGMENT);
  game_set_piece_orientation(g, 0, 2, EAST);
  if (!game_is_connected(g)) {
    fprintf(stderr,
            "Erreur : Grille avec wrapping non détectée comme connectée.\n");
    game_delete(g);
    return false;
  }
  game_delete(g);

  // Test 4: Grille partiellement connectée
  g = game_new_empty_ext(3, 3, false);
  game_set_piece_shape(g, 0, 0, SEGMENT);
  game_set_piece_orientation(g, 0, 0, EAST);
  game_set_piece_shape(g, 0, 1, SEGMENT);
  game_set_piece_orientation(g, 0, 1, WEST);
  if (!game_is_connected(g)) {
    fprintf(stderr, "Erreur : Grille partiellement connectée non détectée.\n");
    game_delete(g);
    return false;
  }
  game_delete(g);

  return true;
}

bool test_game_copy(void) {
  // Créer un jeu avec des valeurs personnalisées
  uint rows = 3, cols = 3;
  game original = game_new_empty_ext(rows, cols, true);

  // Initialiser le jeu avec des valeurs spécifiques
  game_set_piece_shape(original, 0, 0, SEGMENT);
  game_set_piece_orientation(original, 0, 0, EAST);
  game_set_piece_shape(original, 1, 1, CORNER);
  game_set_piece_orientation(original, 1, 1, NORTH);

  // Copier le jeu
  game copy = game_copy(original);

  // Vérifier que les dimensions et options sont identiques
  if (game_nb_rows(copy) != game_nb_rows(original) ||
      game_nb_cols(copy) != game_nb_cols(original) ||
      game_is_wrapping(copy) != game_is_wrapping(original)) {
    fprintf(stderr,
            "Test échoué : Les dimensions ou options de la copie ne "
            "correspondent pas à l'original.\n");
    game_delete(original);
    game_delete(copy);
    return false;
  }

  // Vérifier que toutes les pièces sont identiques
  for (uint i = 0; i < rows; i++) {
    for (uint j = 0; j < cols; j++) {
      if (game_get_piece_shape(copy, i, j) !=
              game_get_piece_shape(original, i, j) ||
          game_get_piece_orientation(copy, i, j) !=
              game_get_piece_orientation(original, i, j)) {
        fprintf(stderr,
                "Test échoué : La copie ne correspond pas à l'original à la "
                "position (%u, %u).\n",
                i, j);
        game_delete(original);
        game_delete(copy);
        return false;
      }
    }
  }

  // Modifier l'original et vérifier que la copie n'est pas affectée
  game_set_piece_shape(original, 0, 0, CORNER);
  if (game_get_piece_shape(copy, 0, 0) ==
      game_get_piece_shape(original, 0, 0)) {
    fprintf(stderr,
            "Test échoué : La copie est affectée par des modifications de "
            "l'original.\n");
    game_delete(original);
    game_delete(copy);
    return false;
  }

  // Nettoyer
  game_delete(original);
  game_delete(copy);

  printf("Test réussi : game_copy fonctionne correctement.\n");
  return true;
}

void usage(int argc, char *argv[]) {
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  fprintf(stderr, "Available tests:\n");
  fprintf(stderr, "  dummy\n");
  fprintf(stderr, "  set_piece_shape\n");
  fprintf(stderr, "  set_piece_orientation\n");
  fprintf(stderr, "  play_move\n");
  fprintf(stderr, "  is_well_paired\n");
  fprintf(stderr, "  is_connected\n");
  fprintf(stderr, "  copy\n");
  fprintf(stderr, "  test_is_connected_wrapping_cases\n");
  exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
  if (argc == 1) usage(argc, argv);

  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;

  if (strcmp("dummy", argv[1]) == 0) {
    ok = test_dummy();
  } else if (strcmp("set_piece_shape", argv[1]) == 0) {
    ok = test_set_piece_shape();
  } else if (strcmp("set_piece_orientation", argv[1]) == 0) {
    ok = test_set_piece_orientation();
  } else if (strcmp("play_move", argv[1]) == 0) {
    ok = test_play_move();
  } else if (strcmp("is_well_paired", argv[1]) == 0) {
    ok = test_is_well_paired();
  } else if (strcmp("is_connected", argv[1]) == 0) {
    ok = test_is_connected();
  } else if (strcmp("copy", argv[1]) == 0) {
    ok = test_game_copy();
  } else if (strcmp("test_is_connected_wrapping_cases", argv[1]) == 0) {
    ok = test_is_connected_wrapping_cases();
  } else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}
