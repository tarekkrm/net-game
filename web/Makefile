# @file Makefile
# @brief Build web version of game project.

ALL: game.js

LIBSRC  := $(wildcard src/*.c)
LIBOBJ  := $(LIBSRC:.c=.o)

game.js: wrapper.o libgame.a
	emcc wrapper.o libgame.a -o game.js \
        -s ALLOW_MEMORY_GROWTH=1 \
        -s STANDALONE_WASM=1 \
		-s EXPORTED_RUNTIME_METHODS="['ccall','cwrap','allocateUTF8','UTF8ToString']" \
		-s EXPORTED_FUNCTIONS="['_malloc','_free','_game_export_to_string_noarg','_game_import_from_string','_set_current_game','_new_default','_delete','_copy','_get_piece_shape','_get_piece_orientation','_nb_rows','_nb_cols','_play_move','_solve','_undo','_redo','_new_random','_shuffle','_won']"

%.o: %.c
	emcc -I src -c $< -o $@

libgame.a: $(LIBOBJ)
	emar rcs libgame.a $^

clean:
	rm -f *.o src/*.o game.wasm game.js libgame.a

# EOF
