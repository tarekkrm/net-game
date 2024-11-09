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


  bool test_equal(void){
    game g1 = game_new_empty();
    if (!g1) return false;
    game g2 = game_new_empty();
    if (!g2) return false;

  //Égalité parfaite
    for(uint i = 0; i < DEFAULT_SIZE; i++){
        for(uint j = 0; j < DEFAULT_SIZE; j++){
            game_set_piece_shape(g1, i, j, CORNER);
            game_set_piece_orientation(g1, i, j, SOUTH);
            game_set_piece_shape(g2, i, j, CORNER);
            game_set_piece_orientation(g2, i, j, SOUTH);
        }
    }
    if(!game_equal(g1, g2, false)){
          game_delete(g1);
          game_delete(g2);
          return false;  
    }

    //Égalité parfaite mais avec orientation ignorée
    game g3 = game_copy(g1);
    for(uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            game_set_piece_orientation(g3, i, j, EAST); //On change l'orientation
        }
    }
    if(!game_equal(g1, g3, true)){
          game_delete(g1);
          game_delete(g2);
          game_delete(g3);
          return false; 
    }

    //Inégalité des formes
    game g4 = game_copy(g1);
    game_set_piece_shape(g4, 0, 0, SEGMENT); //Changement de forme
    if(game_equal(g1, g4, true)){
          game_delete(g1);
          game_delete(g2);
          game_delete(g3);
          game_delete(g4);
          return false;  
    }

    //Inégalité des orientations
    game g5 = game_copy(g4);
    game_set_piece_orientation(g5, 0, 0, NORTH); //Changement d'orientation
    if(game_equal(g4, g5, false)){
          game_delete(g1);
          game_delete(g2);
          game_delete(g3);
          game_delete(g4);
          game_delete(g5);
      return false;
  }
    game_delete(g1);
    game_delete(g2);
    game_delete(g3);
    game_delete(g4);
    game_delete(g5);
    return true;
  }


bool test_won(void) {
    game g = game_default_solution();
    if (!g) return false;
    if (!game_won(g)) {
        game_delete(g);
        return false; 
    }
    game_delete(g);

    g = game_new_empty();
    if (!g) return false;
    for (uint i = 0; i < 2; i++) {
        for (uint j = 0; j < 2; j++) {
            game_set_piece_shape(g, i, j, CORNER);
            game_set_piece_orientation(g, i, j, SOUTH);
        }
    }
    for (uint i = 3; i < 5; i++) {
        for (uint j = 3; j < 5; j++) {
            game_set_piece_shape(g, i, j, CORNER);
            game_set_piece_orientation(g, i, j, NORTH);
        }
    }
    if (game_won(g)) { 
        game_delete(g);
        return false;
    }
    game_delete(g);

    g = game_new_empty();
    if (!g) return false;
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            game_set_piece_shape(g, i, j, SEGMENT);
            game_set_piece_orientation(g, i, j, (i + j) % 2 == 0 ? NORTH : SOUTH); 
        }
    }
    if (game_won(g)) {
        game_delete(g);
        return false;
    }
    game_delete(g);

    g = game_new_empty();
    if (!g) return false;
    game_set_piece_shape(g, 0, 0, CORNER);
    game_set_piece_orientation(g, 0, 0, NORTH); 
    if (game_won(g)) { 
        game_delete(g);
        return false;
    }
    game_delete(g);

    g = game_new_empty();
    if (!g) return false;
    game_set_piece_shape(g, 0, 0, CORNER);
    game_set_piece_orientation(g, 0, 0, NORTH); 
    if (!game_won(g)) {
        game_delete(g);
        return false;
    }
    game_delete(g);

    g = game_new_empty();
    if (!g) return false;
    game_set_piece_shape(g, 0, 0, SEGMENT);
    game_set_piece_orientation(g, 0, 0, NORTH);
    game_set_piece_shape(g, 1, 1, SEGMENT);
    game_set_piece_orientation(g, 1, 1, SOUTH);
    if (game_won(g)) {  /
        game_delete(g);
        return false;
    }
    game_delete(g);

    return true;
}


  bool test_shuffle_orientation(void){
      game g = game_new_empty();  
      if(!g) return false; 
      
      for(uint i = 0; i < DEFAULT_SIZE; i++){
          for (uint j = 0; j < DEFAULT_SIZE; j++){
              game_set_piece_shape(g, i, j, CORNER);  //Définit la forme de chaque pièce
              game_set_piece_orientation(g, i, j, SOUTH);  //Définit l'orientation de chaque pièce
          }
      }

    game g_copy = game_copy(g);
    if(!g_copy) return false;

    game_shuffle_orientation(g);
    uint cpt = 0;
    for(uint i = 0; i < DEFAULT_SIZE; i++){
      for(uint j = 0; j < DEFAULT_SIZE; j++){
          if(game_get_piece_orientation(g, i, j) != game_get_piece_orientation(g_copy, i, j)){
              cpt ++; 
          }
      }
  }

    game_delete(g);
    game_delete(g_copy);
    return cpt > 0;
  }


  bool test_get_piece_orientation(void){
      game g = game_new_empty();  
      if (!g) return false; 
      
      for(uint i = 0; i < DEFAULT_SIZE; i++){
          for(uint j = 0; j < DEFAULT_SIZE; j++){
              game_set_piece_shape(g, i, j, CORNER); 
              direction expected = (i + j) % NB_DIRS; 
              game_set_piece_orientation(g, i, j, expected); 
          }
      }
      for(uint i = 0; i < DEFAULT_SIZE; i++){
          for(uint j = 0; j < DEFAULT_SIZE; j++){
            direction expected = (i + j) % NB_DIRS;
              if(game_get_piece_orientation(g, i, j) != expected){
                game_delete(g);
                return false;
              }
          }
      }
      game_delete(g);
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
    else if (strcmp("equal", argv[1]) == 0)
      ok = test_equal();
    else if (strcmp("won", argv[1]) == 0)
      ok = test_won();
    else if (strcmp("shuffle_orientation", argv[1]) == 0)
      ok = test_shuffle_orientation();
    else if (strcmp("get_piece_orientation", argv[1]) == 0)
      ok = test_get_piece_orientation();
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