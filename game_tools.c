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

void game_save(cgame g, char* filename) {}
