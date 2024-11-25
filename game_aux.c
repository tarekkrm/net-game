#include "game_aux.h"

#include <stdbool.h>
#include <stdlib.h>

#include "game_struct.h"

void game_print(cgame g) {  // tarek
}

game game_default(void) {  // rani

  return NULL;
}

game game_default_solution(void) {  // chihab

  return NULL;
}

bool game_get_ajacent_square(cgame g, uint i, uint j, direction d,
                             uint* pi_next, uint* pj_next) {
  // chihab
  return false;
}

bool game_has_half_edge(cgame g, uint i, uint j, direction d) {
  // TAREK
  return false;
}

edge_status game_check_edge(cgame g, uint i, uint j, direction d) {
  return NOEDGE;
}
// chihab
bool game_is_well_paired(cgame g) { return true; }
// tarek & rani

bool game_is_connected(cgame g) {
  // rani
  return true;
}