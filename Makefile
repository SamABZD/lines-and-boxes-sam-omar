# Makefile for Dots and Boxes
# make        -> build the game (dotsboxes)
# make static -> build the game for the Alpine VM
# make clean  -> delete everything that was built

CC = gcc
CFLAGS = -Wall -Werror -g -std=c11 -Iinclude -c
OUTPUT = dotsboxes

SOURCES = src/main.c src/board.c src/game.c src/input.c
OBJECTS = $(SOURCES:.c=.o)

# link all the .o files into the game
$(OUTPUT): $(OBJECTS)
	$(CC) -o $@ $^

src/main.o: src/main.c include/game.h include/board.h include/input.h
	$(CC) $(CFLAGS) -o $@ $<

src/board.o: src/board.c include/board.h
	$(CC) $(CFLAGS) -o $@ $<

src/game.o: src/game.c include/game.h include/board.h
	$(CC) $(CFLAGS) -o $@ $<

src/input.o: src/input.c include/input.h include/board.h
	$(CC) $(CFLAGS) -o $@ $<

# the Alpine VM has no C library to share, so we build one file with everything inside (-static)
dots_and_boxes: $(SOURCES) include/board.h include/game.h include/input.h
	$(CC) -Wall -Werror -std=c11 -Iinclude -static -o $@ $(SOURCES)

.PHONY: static clean

static: dots_and_boxes

clean:
	@rm -rf src/*.o $(OUTPUT) dots_and_boxes valgrind.txt
