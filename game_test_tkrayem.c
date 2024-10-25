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






void usage(int argc, char *argv[]) {
    fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
    fprintf(stderr, "Available tests:\n");
    fprintf(stderr, "  dummy\n");
    fprintf(stderr, "  set_piece_shape\n");
    fprintf(stderr, "  set_piece_orientation\n");
    fprintf(stderr, "  play_move\n");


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
    }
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
