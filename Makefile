CC = gcc
CFLAGS = -Wall -std=c99
LDFLAGS = -L .
LDLIBS = -lgame


ALL : game_text

game_text : game_text.o libgame.a
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o  $(@) $(LDLIBS)

game_text.o : game_text.c  game.h game_aux.h

.PHONY : clean
clean : 
	rm -f *.o  game_text
