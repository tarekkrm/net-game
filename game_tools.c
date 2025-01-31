#include "game_tools.h"

#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

game game_load(char* filename) {
    if(filename == NULL){
        return (EXIT_FAILURE);
    }
    game g = game_new_empty();
    if (g == NULL)
    {
        return (EXIT_FAILURE);
    }
    FILE* f = fopen("default.txt","r");
    if (f == NULL)
    {
        return (EXIT_FAILURE);
    }
    
    fscanf(f,"%u %u %d\n" , g->nb_rows,g->nb_cols,g->wrapping);
    for (uint i = 0; i < g->nb_cols-1; i++)
    {
        for (uint j = 0; j < g->nb_rows ; j++)
        {
            char shape;
            char orientation;
            fcanf(f,"%c%c", shape ,orientation);
            if (shape == 'E')
            {
                game_set_piece_shape(g,i,j,EMPTY);
            }
            
            fcanf(f,"");
        }
        fscanf(f,"\n");
        
    }
    
    
 }

char shape_to_char(shape s){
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
            exit(EXIT_FAILURE);
    }
 }

char direction_to_char(direction d){ 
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
            exit(EXIT_FAILURE);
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
    fprintf(f, "%u %u %d\n", nb_rows, nb_cols, game_is_wrapping(g));

    // Iterate through the grid and write the shape and orientation of each piece
    for( uint i = 0; i < nb_rows; i++) {
        for (uint j = 0; j < nb_cols; j++) {
            shape s = game_get_piece_shape(g, i, j);
            direction d = game_get_piece_orientation(g, i, j);
            fprintf(f, "%c%c ", shape_to_char(s), direction_to_char(d)); // Print as characters
        }
        fprintf(f, "\n");
    }

    fclose(f);
}
