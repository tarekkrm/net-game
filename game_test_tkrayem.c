#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "game.h"
#include "game_aux.h"


bool test_dummy(){
    return true;
    
}

bool test_set_piece_shape() {
    game g = game_new_empty();
    if (!g) return false;
    for (shape s = EMPTY; s < NB_SHAPES; s++) {
        for (int i = 0; i < DEFAULT_SIZE; i++) {
            for (int j = 0; j < DEFAULT_SIZE; j++) {
                game_set_piece_shape(g, i, j, s);
                if (game_get_piece_shape(g, i, j) != s) {
                    game_delete(g); 
                    return false;
                }
            }
        }
    }
    game_delete(g); 
    return true;
}

bool test_set_piece_orientation(){
    game g=game_new_empty();
    if (!g) return false;
   for (direction d = NORTH; d < NB_DIRS; d++) {
        for (int i = 0; i < DEFAULT_SIZE; i++) {
            for (int j = 0; j < DEFAULT_SIZE; j++) {
                game_set_piece_orientation(g, i, j, d);
                if (game_get_piece_orientation(g, i, j) != d) {
                    game_delete(g); 
                    return false;
                }
            }
        }
    }
    game_delete(g); 
    return true;
}

bool test_play_move() {
    game g = game_default();
    if (!g) return false;

    for (uint row = 0; row < DEFAULT_SIZE; row++) {
        for (uint col = 0; col < DEFAULT_SIZE; col++) {
            direction initial_orientation = game_get_piece_orientation(g, row, col);

            game_play_move(g, row, col, 1);
            direction expected_orientation = (initial_orientation + 1) % NB_DIRS;
            printf("Initial: %d, Expected: %d, Actual: %d\n", initial_orientation, expected_orientation, game_get_piece_orientation(g, row, col));

            if (game_get_piece_orientation(g, row, col) != expected_orientation) {
                game_delete(g);
                return false;
            }

            // Test rotation anti-horaire de trois quarts de tour
            initial_orientation = game_get_piece_orientation(g, row, col);
            game_play_move(g, row, col, -3);
            direction expected_negative_orientation = (initial_orientation+ NB_DIRS - 3) % NB_DIRS;
            printf("Initial: %d, Expected: %d, Actual: %d\n", initial_orientation, expected_negative_orientation, game_get_piece_orientation(g, row, col));


            if (game_get_piece_orientation(g, row, col) != expected_negative_orientation) {
                game_delete(g);
                return false;
            }
        }
    }


    game_delete(g); 
    return true;
}

bool test_is_well_paired(void) {
    // Test 1 : Jeu par défaut solution (doit être bien apparié)
    game g = game_default_solution();
    if (!g) return false;

    if (!game_is_well_paired(g)) {  // Doit renvoyer true
        game_delete(g);
        return false;
    }
    game_delete(g);

    // Test 2 : Jeu aléatoire par défaut (pas forcément bien apparié)
    g = game_default();
    if (!g) return false;

    // On ne sait pas si ce jeu est bien apparié, mais on peut vérifier
    // qu'il est correctement évalué par game_is_well_paired
    bool result = game_is_well_paired(g);
    // printf("Test 2 - Jeu aléatoire par défaut : %s\n", result ? "appairé" : "non appairé");
    game_delete(g);

    // Test 3 : Jeu avec des pièces intentionnellement non appariées
    g = game_new_empty();
    if (!g) return false;

    // Placer des pièces de manière incorrecte (coins sans appariement correct)
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            game_set_piece_shape(g, i, j, CORNER);
            game_set_piece_orientation(g, i, j, (i + j) % NB_DIRS);
        }
    }

    if (game_is_well_paired(g)) {  // Doit renvoyer false
        game_delete(g);
        return false;
    }
    game_delete(g);

    // Test 4 : Pièce isolée (non appariée, devrait être détectée)
    g = game_new_empty();
    if (!g) return false;

    game_set_piece_shape(g, 0, 0, SEGMENT);
    game_set_piece_orientation(g, 0, 0, EAST);
    if (game_is_well_paired(g)) {  // Doit renvoyer false
        game_delete(g);
        return false;
    }
    game_delete(g);

    // Test 5 : Deux pièces connectées bien appariées
    g = game_new_empty();
    if (!g) return false;

    game_set_piece_shape(g, 0, 0, SEGMENT);
    game_set_piece_orientation(g, 0, 0, EAST);
    game_set_piece_shape(g, 0, 1, SEGMENT);
    game_set_piece_orientation(g, 0, 1, WEST);

    if (!game_is_well_paired(g)) {  // Doit renvoyer true
        game_delete(g);
        return false;
    }
    game_delete(g);

    // Test 6 : Deux pièces connectées mal appariées
    g = game_new_empty();
    if (!g) return false;

    game_set_piece_shape(g, 0, 0, SEGMENT);
    game_set_piece_orientation(g, 0, 0, EAST);
    game_set_piece_shape(g, 0, 1, SEGMENT);
    game_set_piece_orientation(g, 0, 1, EAST);

    if (game_is_well_paired(g)) {  // Doit renvoyer false
        game_delete(g);
        return false;
    }
    game_delete(g);

    // Test 7 : Jeu vide (aucune pièce)
    g = game_new_empty();
    if (!g) return false;

    // Un jeu vide ne devrait pas être bien apparié (aucune connexion)
    if (game_is_well_paired(g)) {  // Doit renvoyer false
        game_delete(g);
        return false;
    }
    game_delete(g);

    return true;
}






bool test_is_connected() {
    // Test 1: Jeu par défaut (vérifier sans supposer la connexion)
    game g1 = game_default_solution();
    bool is_connected1 = game_is_connected(g1);
    assert(is_connected1 == true);  // Le jeu par défaut solution doit être connecté
    game_delete(g1);

    // Test 2: Jeu avec une seule pièce
    game g2 = game_new_empty();
    game_set_piece_shape(g2, 0, 0, SEGMENT);
    bool is_connected2 = game_is_connected(g2);
    assert(is_connected2 == false);
    game_delete(g2);

    // Test 3: Jeu non connecté (pièces séparées)
    game g3 = game_default();
    bool is_connected3 = game_is_connected(g3);
    assert(is_connected3 == false);  
    game_delete(g3);

    game g4 = game_new_empty();
    game_set_piece_shape(g4, 0, 0, SEGMENT);
    game_set_piece_shape(g4, 0, 1, SEGMENT); // Premier cluster
    game_set_piece_shape(g4, 2, 2, SEGMENT);
    game_set_piece_shape(g4, 2, 3, SEGMENT); // Deuxième cluster
    bool is_connected4 = game_is_connected(g4);
    assert(is_connected4 == false);  // Les deux clusters sont séparés
    game_delete(g4);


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
    if (argc == 1)
        usage(argc, argv);
    
    fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
    bool ok = false;

    if (strcmp("dummy", argv[1]) == 0) {
        ok = test_dummy();
    } else if (strcmp("set_piece_shape", argv[1]) == 0) {
        ok = test_set_piece_shape(); 
    }else if (strcmp("set_piece_orientation", argv[1]) == 0) {
        ok = test_set_piece_orientation();
    }else if (strcmp("play_move", argv[1]) == 0) {
        ok = test_play_move();
    }else if (strcmp("is_well_paired", argv[1]) == 0) {
        ok = test_is_well_paired();
    }else if (strcmp("is_connected", argv[1]) == 0) {
        ok = test_is_connected();
    }else {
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
