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




void game_save(cgame g, char* filename) {
    if (g == NULL || filename == NULL) {
        fprintf(stderr, "Invalid parameter!\n");
        exit(EXIT_FAILURE);
    }
    FILE* f = fopen(filename, ”w”);
    if (f == NULL) {
        fprintf(stderr, "File can't open!\n");
        exit(EXIT_FAILURE);
    }
    uint nb_rows = game_nb_rows(g);
    uint nb_cols = game_nb_cols(g);
    fprintf(f, "%d %d %d\n", g->nb_rows, g->nb_cols, g->wrapping);
    for( uint i = 0; i < nb_cols; i++) {
        for (uint j = 0; j < nb_rows; i++) {
                fprintf(f, "%c%c", g->);

        }
        fprintf(f, "\n");
    }

    closef(f);
}
