#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "queue.h"

bool test_new_ext(void) {
  // Cas 1 : Création d'un jeu avec des dimensions valides, shapes et
  // orientations non spécifiés
  game g1 = game_new_ext(5, 5, NULL, NULL, false);
  if (!g1) {
    fprintf(stderr,
            "Erreur : Impossible de créer un jeu valide avec shapes et "
            "orientations NULL.\n");
    return false;
  }

  // Vérification des dimensions
  if (game_nb_rows(g1) != 5 || game_nb_cols(g1) != 5) {
    fprintf(stderr,
            "Erreur : Dimensions incorrectes pour g1 (attendues 5x5).\n");
    game_delete(g1);
    return false;
  }

  // Vérification du wrapping
  if (game_is_wrapping(g1)) {
    fprintf(stderr, "Erreur : Wrapping incorrect pour g1 (attendu false).\n");
    game_delete(g1);
    return false;
  }

  game_delete(g1);

  // Cas 2 : Création d'un jeu avec shapes et orientations spécifiés
  shape shapes[6] = {CORNER, SEGMENT, TEE, ENDPOINT, EMPTY, CORNER};
  direction orientations[6] = {NORTH, EAST, SOUTH, WEST, NORTH, EAST};

  game g2 = game_new_ext(2, 3, shapes, orientations, true);
  if (!g2) {
    fprintf(stderr,
            "Erreur : Impossible de créer un jeu valide avec shapes et "
            "orientations spécifiés.\n");
    return false;
  }

  // Vérification des dimensions
  if (game_nb_rows(g2) != 2 || game_nb_cols(g2) != 3) {
    fprintf(stderr,
            "Erreur : Dimensions incorrectes pour g2 (attendues 2x3).\n");
    game_delete(g2);
    return false;
  }

  // Vérification du wrapping
  if (!game_is_wrapping(g2)) {
    fprintf(stderr, "Erreur : Wrapping incorrect pour g2 (attendu true).\n");
    game_delete(g2);
    return false;
  }

  // Vérification des shapes et orientations spécifiés
  for (uint i = 0; i < 2; i++) {
    for (uint j = 0; j < 3; j++) {
      uint index = i * 3 + j;
      if (game_get_piece_shape(g2, i, j) != shapes[index] ||
          game_get_piece_orientation(g2, i, j) != orientations[index]) {
        fprintf(stderr, "Erreur : Case incorrecte dans g2 à (%u, %u).\n", i, j);
        game_delete(g2);
        return false;
      }
    }
  }

  game_delete(g2);

  return true;
}

bool test_new_empty_ext() {
  game g;

  /* Test 1: Création d'un jeu valide */
  g = game_new_empty_ext(3, 3, false);
  if (!g) {
    fprintf(stderr,
            "Test échoué : game_new_empty_ext(3,3,false) retourne NULL.\n");
    return false;
  }
  assert(game_nb_rows(g) == 3);
  assert(game_nb_cols(g) == 3);
  assert(!game_is_wrapping(g));  // Vérifier que le wrapping est désactivé
  game_delete(g);

  /* Test 2: Création avec wrapping activé */
  g = game_new_empty_ext(4, 4, true);
  if (!g) {
    fprintf(stderr,
            "Test échoué : game_new_empty_ext(4,4,true) retourne NULL.\n");
    return false;
  }
  assert(game_nb_rows(g) == 4);
  assert(game_nb_cols(g) == 4);
  assert(game_is_wrapping(g));  // Vérifier que le wrapping est activé
  game_delete(g);

  /* Test 3: Création avec 0 lignes → doit échouer */
  g = game_new_empty_ext(0, 3, false);
  if (g) {
    fprintf(stderr,
            "Test échoué : game_new_empty_ext(0,3,false) devrait retourner "
            "NULL.\n");
    game_delete(g);
    return false;
  }

  /* Test 4: Création avec 0 colonnes → doit échouer */
  g = game_new_empty_ext(3, 0, false);
  if (g) {
    fprintf(stderr,
            "Test échoué : game_new_empty_ext(3,0,false) devrait retourner "
            "NULL.\n");
    game_delete(g);
    return false;
  }

  // /* Test 5: Vérification de l'allocation mémoire des stacks undo/redo */
  // g = game_new_empty_ext(5, 5, false);
  // if (!g || !g->undo_stack || !g->redo_stack) {
  //   fprintf(stderr,
  //           "Test échoué : Les stacks undo/redo ne sont pas initialisées "
  //           "correctement.\n");
  //   game_delete(g);
  //   return false;
  // }
  // game_delete(g);

  printf("Tous les tests de game_new_empty_ext() réussis.\n");
  return true;
}

bool test_nb_rows(void) {
  // Cas 1 : Jeu avec 5 lignes
  game g = game_new_empty_ext(5, 5, false);
  if (!g) {
    fprintf(stderr, "Erreur: Impossible de créer un jeu\n");
    return false;
  }

  if (game_nb_rows(g) != 5) {
    fprintf(stderr, "Test échoué: game_nb_rows(g) retourne %u au lieu de 5\n",
            game_nb_rows(g));
    game_delete(g);
    return false;
  }
  game_delete(g);

  // Cas 2 : Jeu avec un nombre de lignes personnalisé
  game g2 = game_new_empty_ext(10, 8, false);
  if (!g2) {
    fprintf(stderr, "Erreur: Impossible de créer un jeu\n");
    return false;
  }

  if (game_nb_rows(g2) != 10) {
    fprintf(stderr, "Test échoué: game_nb_rows(g2) retourne %u au lieu de 10\n",
            game_nb_rows(g2));
    game_delete(g2);
    return false;
  }
  game_delete(g2);

  return true;
}

bool test_nb_cols(void) {
  // Cas 1 : Jeu avec 5 colonnes
  game g = game_new_empty_ext(5, 5, false);
  if (!g) {
    fprintf(stderr, "Erreur: Impossible de créer un jeu\n");
    return false;
  }

  if (game_nb_cols(g) != 5) {
    fprintf(stderr, "Test échoué: game_nb_cols(g) retourne %u au lieu de 5\n",
            game_nb_cols(g));
    game_delete(g);
    return false;
  }
  game_delete(g);

  // Cas 2 : Jeu avec un nombre de colonnes personnalisé
  game g2 = game_new_empty_ext(10, 8, false);
  if (!g2) {
    fprintf(stderr, "Erreur: Impossible de créer un jeu\n");
    return false;
  }

  if (game_nb_cols(g2) != 8) {
    fprintf(stderr, "Test échoué: game_nb_cols(g2) retourne %u au lieu de 8\n",
            game_nb_cols(g2));
    game_delete(g2);
    return false;
  }
  game_delete(g2);

  return true;
}

bool test_is_wrapping(void) {
  // Cas 1 : Jeu avec wrapping activé
  game g1 =
      game_new_empty_ext(5, 5, true);  // Crée un jeu 5x5 avec wrapping activé
  if (!g1) {
    fprintf(stderr,
            "Erreur: Impossible de créer un jeu avec wrapping activé\n");
    return false;
  }
  if (!game_is_wrapping(g1)) {
    fprintf(
        stderr,
        "Test échoué : game_is_wrapping(g1) retourne false au lieu de true\n");
    game_delete(g1);
    return false;
  }
  game_delete(g1);

  // Cas 2 : Jeu avec wrapping désactivé
  game g2 = game_new_empty_ext(
      5, 5, false);  // Crée un jeu 5x5 avec wrapping désactivé
  if (!g2) {
    fprintf(stderr,
            "Erreur: Impossible de créer un jeu avec wrapping désactivé\n");
    return false;
  }
  if (game_is_wrapping(g2)) {
    fprintf(
        stderr,
        "Test échoué : game_is_wrapping(g2) retourne true au lieu de false\n");
    game_delete(g2);
    return false;
  }
  game_delete(g2);

  return true;
}

bool test_undo(void) {
  printf("Début du test : test_game_undo_exact\n");

  // Créer un jeu vide 3x3 sans wrapping
  game g = game_new_empty_ext(3, 3, false);
  if (!g) {
    fprintf(stderr, "Test échoué : impossible de créer le jeu.\n");
    return false;
  }

  // Initialisation des pièces dans le jeu
  game_set_piece_shape(g, 0, 0, SEGMENT);
  game_set_piece_orientation(g, 0, 0, NORTH);

  game_set_piece_shape(g, 1, 1, CORNER);
  game_set_piece_orientation(g, 1, 1, SOUTH);

  // Sauvegarder l'état initial et effectuer des mouvements
  game_play_move(g, 0, 0, 1);  // Rotation de (0,0) vers EAST
  game_play_move(g, 1, 1, 2);  // Rotation de (1,1) vers NORTH

  // Undo du dernier mouvement
  game_undo(g);

  // Vérification après undo
  if (game_get_piece_orientation(g, 1, 1) != SOUTH) {
    fprintf(
        stderr,
        "Test échoué : undo n'a pas restauré l'état précédent pour (1,1).\n");
    game_delete(g);
    return false;
  }

  // Undo encore
  game_undo(g);

  if (game_get_piece_orientation(g, 0, 0) != NORTH) {
    fprintf(stderr,
            "Test échoué : undo n'a pas restauré l'état initial pour (0,0).\n");
    game_delete(g);
    return false;
  }

  // Vérifier qu'aucun undo supplémentaire n'est possible
  game_undo(g);  // Cet appel ne doit rien changer
  if (game_get_piece_orientation(g, 0, 0) != NORTH) {
    fprintf(stderr, "Test échoué : undo vide a modifié l'état.\n");
    game_delete(g);
    return false;
  }

  printf("Test réussi : game_undo fonctionne correctement.\n");
  game_delete(g);
  return true;
}

bool test_redo(void) {
  printf("Test Redo: Début du test.\n");

  game g = game_new_empty_ext(3, 3, false);
  if (!g) {
    fprintf(stderr, "Test Redo: Impossible de créer le jeu.\n");
    return false;
  }

  game_play_move(g, 0, 0, 1);
  game_play_move(g, 0, 1, 2);

  game_undo(g);
  if (game_get_piece_orientation(g, 0, 1) != NORTH) {
    fprintf(stderr, "Test Redo: Orientation incorrecte après undo.\n");
    game_delete(g);
    return false;
  }

  game_redo(g);
  if (game_get_piece_orientation(g, 0, 1) != SOUTH) {
    fprintf(stderr, "Test Redo: Orientation incorrecte après redo.\n");
    game_delete(g);
    return false;
  }

  if (game_get_piece_orientation(g, 0, 0) != EAST) {
    fprintf(stderr,
            "Test Redo: Orientation incorrecte après redo pour (0, 0).\n");
    game_delete(g);
    return false;
  }

  printf("Test Redo: Succès.\n");
  game_delete(g);
  return true;
}

void usage(int argc, char *argv[]) {
  fprintf(stderr, "Usage: %s <testname>\n", argv[0]);
  fprintf(stderr, "Available tests:\n");
  fprintf(stderr, "  new_ext\n");
  fprintf(stderr, "  new_empty_ext\n");
  fprintf(stderr, "  nb_rows\n");
  fprintf(stderr, "  nb_cols\n");
  fprintf(stderr, "  is_wrapping\n");
  fprintf(stderr, "  undo\n");
  fprintf(stderr, "  redo\n");
  exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
  if (argc == 1) usage(argc, argv);

  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;

  if (strcmp("new_ext", argv[1]) == 0) {
    ok = test_new_ext();
  } else if (strcmp("new_empty_ext", argv[1]) == 0) {
    ok = test_new_empty_ext();
  } else if (strcmp("nb_rows", argv[1]) == 0) {
    ok = test_nb_rows();
  } else if (strcmp("nb_cols", argv[1]) == 0) {
    ok = test_nb_cols();
  } else if (strcmp("is_wrapping", argv[1]) == 0) {
    ok = test_is_wrapping();
  } else if (strcmp("undo", argv[1]) == 0) {
    ok = test_undo();
  } else if (strcmp("redo", argv[1]) == 0) {
    ok = test_redo();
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