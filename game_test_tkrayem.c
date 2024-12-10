#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game_struct.h"
#include "game.h"
#include "game_aux.h"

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
    if (!g) return false;

    // Initialisation d'une pièce
    game_set_piece_orientation(g, 0, 0, NORTH);

    // Effectuer un mouvement
    game_play_move(g, 0, 0, 1);
    if (game_get_piece_orientation(g, 0, 0) != EAST) {
        fprintf(stderr, "Test échoué : Rotation incorrecte vers l'est\n");
        game_delete(g);
        return false;
    }

    // Vérification des piles
    if (queue_is_empty(g->undo_stack)) {
        fprintf(stderr, "Test échoué : undo_stack vide après mouvement\n");
        game_delete(g);
        return false;
    }

    // Vérification après un mouvement anti-horaire
    game_play_move(g, 0, 0, -2);
    if (game_get_piece_orientation(g, 0, 0) != WEST) {
        fprintf(stderr, "Test échoué : Rotation incorrecte vers l'ouest\n");
        game_delete(g);
        return false;
    }

    game_delete(g);
    return true;
}

bool test_is_well_paired() {
    game g = game_new_empty();
    if (!g) return false;

    // Placer des pièces bien appariées
    game_set_piece_shape(g, 0, 0, SEGMENT);
    game_set_piece_orientation(g, 0, 0, EAST);
    game_set_piece_shape(g, 0, 1, SEGMENT);
    game_set_piece_orientation(g, 0, 1, WEST);

    fprintf(stderr, "Testing well-paired pieces...\n");
    if (!game_is_well_paired(g)) {
        fprintf(stderr, "Test échoué : Les pièces bien appariées ne sont pas reconnues\n");
        game_delete(g);
        return false;
    }

    // Vérifier les pièces placées
    if (game_get_piece_shape(g, 0, 0) != SEGMENT || game_get_piece_orientation(g, 0, 0) != EAST) {
        fprintf(stderr, "Erreur: La pièce (0,0) n'est pas configurée correctement\n");
        game_delete(g);
        return false;
    }

    // Placer des pièces mal appariées
    fprintf(stderr, "Testing mismatched pieces...\n");
    game_set_piece_shape(g, 0, 1, CORNER);
    game_set_piece_orientation(g, 0, 1, NORTH);

    if (game_is_well_paired(g)) {
        fprintf(stderr, "Test échoué : Les pièces mal appariées sont reconnues comme bien appariées\n");
        game_delete(g);
        return false;
    }

    game_delete(g);
    return true;
}


bool test_is_connected() {
    game g = game_new_empty();
    if (!g) return false;

    // Test d'une grille vide (devrait être connectée)
    if (!game_is_connected(g)) {
        fprintf(stderr, "Test échoué : Une grille vide devrait être connectée\n");
        game_delete(g);
        return false;
    }

    // Placer des pièces connectées
    game_set_piece_shape(g, 0, 0, SEGMENT);
    game_set_piece_orientation(g, 0, 0, EAST);
    game_set_piece_shape(g, 0, 1, SEGMENT);
    game_set_piece_orientation(g, 0, 1, WEST);

    if (!game_is_connected(g)) {
        fprintf(stderr, "Test échoué : Les pièces connectées ne sont pas reconnues\n");
        game_delete(g);
        return false;
    }

    // Placer des pièces non connectées
    game_set_piece_shape(g, 1, 1, SEGMENT);
    game_set_piece_orientation(g, 1, 1, EAST);

    if (game_is_connected(g)) {
        fprintf(stderr, "Test échoué : Les pièces non connectées sont reconnues comme connectées\n");
        game_delete(g);
        return false;
    }

    game_delete(g);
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
