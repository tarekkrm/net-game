  #include <stdbool.h>
  #include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include "game.h"
  #include "game_aux.h"

  bool test_dummy(){
      return true;
  }


  bool test_new_empty(void){
    game g = game_new_empty();
    if(!g) return false;

    for(uint i = 0; i < DEFAULT_SIZE; i++){
      for(uint j = 0; j < DEFAULT_SIZE; j++) {
        if (game_get_piece_shape(g, i, j) != EMPTY || game_get_piece_orientation(g, i, j) != NORTH){
          game_delete(g);
          return false;
          }
        }
      }

    game_delete(g);
    return true;
  }
      

  bool test_new(void){
    shape* shapes = (shape*)malloc(DEFAULT_SIZE * DEFAULT_SIZE * sizeof(shape));
    if(!shapes) return false;
    direction* orientations = (direction*)malloc(DEFAULT_SIZE * DEFAULT_SIZE * sizeof(direction));
    if(!orientations) return false;

    for(uint i = 0; i < DEFAULT_SIZE*DEFAULT_SIZE; i++){
        shapes[i] = CORNER;           
        orientations[i] = SOUTH;      
    }

    game g = game_new(shapes, orientations);
    if(!g) return false;
    
    for(uint i = 0; i < DEFAULT_SIZE; i++){
      for(uint j = 0; j < DEFAULT_SIZE; j++){
          if (game_get_piece_shape(g, i, j) != CORNER || game_get_piece_orientation(g, i, j) != SOUTH) {
              game_delete(g);
              free(shapes);
              free(orientations);
              return false;
          }
      }
  }
    game_delete(g);
    free(shapes);
    free(orientations);


    g = game_new(NULL, NULL);
    for(uint i = 0; i < DEFAULT_SIZE; i++){
        for(uint j = 0; j < DEFAULT_SIZE; j++){
            if (game_get_piece_shape(g, i, j) != EMPTY || game_get_piece_orientation(g, i, j) != NORTH){
                game_delete(g);
                return false;  
            }
        }
    }
    game_delete(g);
    return true;
  }


  bool test_delete(void){
    game g = game_default();
    if(!g) return false;
    game_delete(g); //Il faut verifier avec valgrind
    return true;
  }


  int main(int argc, char *argv[])
  {
    if(argc == 1){
      fprintf(stderr, "Error: aucun test spécifié!\n");
    exit(EXIT_FAILURE);
    }
    // start test
    fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
    bool ok = false;

    if (strcmp("dummy", argv[1]) == 0)
      ok = test_dummy();
    else if (strcmp("new_empty", argv[1]) == 0)
      ok = test_new_empty();
    else if (strcmp("new", argv[1]) == 0)
      ok = test_new();
    else if (strcmp("delete", argv[1]) == 0)
      ok = test_delete();
    else
    {
      fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
      exit(EXIT_FAILURE);
    }
    
    // print test result
  if (ok)
    {
      fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
      return EXIT_SUCCESS;
    }
    else
    {
      fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
      return EXIT_FAILURE;
    }
  }