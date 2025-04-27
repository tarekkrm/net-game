#include <emscripten.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

shape shape_to_char(shape s);
direction direction_to_char(direction d);
shape char_to_shape(char c);
direction char_to_orientation(char c);

static game current_game = NULL;

EMSCRIPTEN_KEEPALIVE void set_current_game(game g) { current_game = g; }

EMSCRIPTEN_KEEPALIVE
char* game_export_to_string_noarg() {
  if (!current_game) return NULL;
  uint r = game_nb_rows(current_game), c = game_nb_cols(current_game);
  bool w = game_is_wrapping(current_game);
  size_t buf_size = 32 + r * c * 4;
  char* buf = malloc(buf_size);
  if (!buf) return NULL;
  int o = snprintf(buf, buf_size, "%u %u %d\n", r, c, w);
  for (uint i = 0; i < r; i++) {
    for (uint j = 0; j < c; j++) {
      shape s = game_get_piece_shape(current_game, i, j);
      direction d = game_get_piece_orientation(current_game, i, j);
      o += snprintf(buf + o, buf_size - o, "%c%c ", shape_to_char(s),
                    direction_to_char(d));
    }
    o += snprintf(buf + o, buf_size - o, "\n");
  }
  return buf;
}

EMSCRIPTEN_KEEPALIVE
game game_import_from_string(const char* str) {
  if (!str) return NULL;
  uint r, c;
  int w;
  if (sscanf(str, "%u %u %d\n", &r, &c, &w) != 3) return NULL;
  game g = game_new_empty_ext(r, c, w);
  if (!g) return NULL;
  str = strchr(str, '\n') + 1;
  for (uint i = 0; i < r; i++) {
    for (uint j = 0; j < c; j++) {
      char s = *str;
      char d = *(str + 1);
      game_set_piece_shape(g, i, j, char_to_shape(s));
      game_set_piece_orientation(g, i, j, char_to_orientation(d));
      str += 2;
      if (*str == ' ')
        str++;  // Avance d'un caractère supplémentaire si c'est un espace
    }
    if (*str == '\n') str++;
  }
  return g;
}

int main() { return 0; }

EMSCRIPTEN_KEEPALIVE game new_default(void) { return game_default(); }
EMSCRIPTEN_KEEPALIVE void delete (game g) { game_delete(g); }
EMSCRIPTEN_KEEPALIVE void play_move(game g, uint i, uint j,
                                    int nb_quarter_turns) {
  game_play_move(g, i, j, nb_quarter_turns);
}
EMSCRIPTEN_KEEPALIVE void restart(game g) { game_shuffle_orientation(g); }
EMSCRIPTEN_KEEPALIVE bool won(game g) { return game_won(g); }
EMSCRIPTEN_KEEPALIVE shape get_piece_shape(cgame g, uint i, uint j) {
  return game_get_piece_shape(g, i, j);
}
EMSCRIPTEN_KEEPALIVE direction get_piece_orientation(cgame g, uint i, uint j) {
  return game_get_piece_orientation(g, i, j);
}
EMSCRIPTEN_KEEPALIVE uint nb_rows(cgame g) { return game_nb_rows(g); }
EMSCRIPTEN_KEEPALIVE uint nb_cols(cgame g) { return game_nb_cols(g); }
EMSCRIPTEN_KEEPALIVE edge_status check_edge(cgame g, uint i, uint j,
                                            direction d) {
  return game_check_edge(g, i, j, d);
}
EMSCRIPTEN_KEEPALIVE void undo(game g) { game_undo(g); }
EMSCRIPTEN_KEEPALIVE void redo(game g) { game_redo(g); }
EMSCRIPTEN_KEEPALIVE bool solve(game g) { return game_solve(g); }
EMSCRIPTEN_KEEPALIVE game new_random(uint r, uint c, bool w, uint e, uint x) {
  return game_random(r, c, w, e, x);
}
EMSCRIPTEN_KEEPALIVE void shuffle(game g) { game_shuffle_orientation(g); }
EMSCRIPTEN_KEEPALIVE game copy(game g) { return game_copy(g); }
