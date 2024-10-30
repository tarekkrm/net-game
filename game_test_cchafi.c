#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "game_aux.h"

bool test_dummy() {
    return true; 
}

bool test_get_piece_shape() {
    game g = game_new_empty();
    if (!g) return false;

    // Vérifie que toutes les pièces sont vides
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            if (game_get_piece_shape(g, i, j) != EMPTY) {
                game_delete(g);
                return false;
            }
        }
    }

    game_delete(g);
    return true;
}

bool test_reset_orientation() {
    game g = game_new_empty();
    if (!g) return false;

    // Change certaines orientations
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            game_set_piece_orientation(g, i, j, (direction)(i + j) % NB_DIRS);
        }
    }

    // Réinitialise les orientations
    game_reset_orientation(g);

    // Vérifie que toutes les orientations sont à NORTH
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            if (game_get_piece_orientation(g, i, j) != NORTH) {
                game_delete(g);
                return false;
            }
        }
    }

    game_delete(g);
    return true;
}

bool test_check_edge() {
    game g = game_new_empty();
    if (!g) return false;

    // Test de la vérification des bords (implémenter selon la logique du jeu)
    // Ajoute ici des assertions pertinentes pour vérifier cette fonctionnalité

    game_delete(g);
    return true; 
}

bool test_print() {
    game g = game_new_empty();
    if (!g) return false;

    // Imprime le jeu (tu peux rediriger stdout pour capturer et vérifier la sortie)
    game_print(g); // Assure-toi que cette fonction imprime correctement

    game_delete(g);
    return true;
}

bool test_default_game() {
    game g = game_default();
    if (!g) {
        fprintf(stderr, "Error: game_default() returned NULL.\n");
        return false;
    }

    // Vérifie que toutes les pièces sont initialisées à EMPTY et orientation à NORTH
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            shape s = game_get_piece_shape(g, i, j);
            direction o = game_get_piece_orientation(g, i, j);

            // Imprime les valeurs pour le débogage
            printf("Shape at (%u, %u): %d, Orientation at (%u, %u): %d\n", i, j, s, i, j, o);

            // Vérifie si les valeurs sont correctes
            if (s != EMPTY) {
                printf("Error at (%u, %u): Expected Shape = EMPTY (%d), but got %d\n", 
                        i, j, EMPTY, s);
                game_delete(g);
                return false;
            }
            if (o != NORTH) {
                printf("Error at (%u, %u): Expected Orientation = NORTH (%d), but got %d\n", 
                        i, j, NORTH, o);
                game_delete(g);
                return false;
            }
        }
    }

    game_delete(g); // Libère la mémoire
    return true; // Retourne true si toutes les vérifications passent
}

bool test_default_solution() {
    game g = game_default_solution();
    if (!g) return false;

    // Vérifie que la solution par défaut est correctement initialisée (ajoute des vérifications spécifiques)
    // Par exemple, vérifie la forme et l'orientation des pièces

    game_delete(g);
    return true;
}

int main(int argc, char *argv[]) {
    if (argc == 1) {
        fprintf(stderr, "Error: aucun test spécifié!\n");
        exit(EXIT_FAILURE);
    }

    fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
    bool ok = false;

    if (strcmp("dummy", argv[1]) == 0) ok = test_dummy();
    else if (strcmp("get_piece_shape", argv[1]) == 0) ok = test_get_piece_shape();
    else if (strcmp("reset_orientation", argv[1]) == 0) ok = test_reset_orientation();
    else if (strcmp("check_edge", argv[1]) == 0) ok = test_check_edge();
    else if (strcmp("print", argv[1]) == 0) ok = test_print();
    else if (strcmp("default_game", argv[1]) == 0) ok = test_default_game();
    else if (strcmp("default_solution", argv[1]) == 0) ok = test_default_solution();
    else {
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