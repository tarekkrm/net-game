#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"

bool test_new_ext(void) {
    return true;
}


bool test_new_empty_ext(void){
    return true;
}

bool test_nb_rows(void){
    return true;
}

bool test_nb_cols(void){
    return true;
}

bool test_is_wrapping(void){
    return true;
}

bool test_undo(void){
    return true;
}

bool test_redo(void){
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