#include <stdio.h>
#include "game.h"
#include "game_struct.h"
#include <stdbool.h>
#include <stdlib.h>

game game_new_empty(void){

    return (game)calloc(1,sizeof(struct game_s));
}

game game_new(shape* shapes, direction* orientations){

    return NULL;
}

game game_copy(cgame g){

    return NULL;
}

bool game_equal(cgame g1, cgame g2, bool ignore_orientation){

    return true;
}

void game_delete(game g){

}

void game_set_piece_shape(game g, uint i, uint j, shape s){

}

void game_set_piece_orientation(game g, uint i, uint j, direction o){

}

shape game_get_piece_shape(cgame g, uint i, uint j){

    return EMPTY;
}

direction game_get_piece_orientation(cgame g, uint i, uint j){
    return NORTH;
}

void game_play_move(game g, uint i, uint j, int nb_quater_turns){

}

bool game_won(cgame g){

    return true;
}

void game_reset_orientation(game g){

}

void game_shuffle_orientation(game g){

}