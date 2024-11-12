#include "game_aux.h"
#include "game_struct.h"
#include <stdbool.h>


void game_print(cgame g);

game game_default(void);

game game_default_solution(void);

bool game_get_ajacent_square(cgame g, uint i, uint j, direction d, uint* pi_next, uint* pj_next);

bool game_has_half_edge(cgame g, uint i, uint j, direction d);

edge_status game_check_edge(cgame g, uint i, uint j, direction d);

bool game_is_well_paired(cgame g);

bool game_is_connected(cgame g);
