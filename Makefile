# Makefile for Dots and Boxes
# make        -> build the game (dotsboxes)
# make static -> build the game for the Alpine VM
# make clean  -> delete everything that was built

CC = gcc
CFLAGS = -Wall -Werror -g -std=c11 -c
OUTPUT = dotsboxes

SOURCES = src/main.c src/board.c src/game.c src/input.c
OBJECTS = $(SOURCES:.c=.o)

# link all the .o files into the game
$(OUTPUT): $(OBJECTS)
	$(CC) -o $@ $^

src/main.o: src/main.c src/game.h src/board.h src/input.h
	$(CC) $(CFLAGS) -o $@ $<

src/board.o: src/board.c src/board.h
	$(CC) $(CFLAGS) -o $@ $<

src/game.o: src/game.c src/game.h src/board.h
	$(CC) $(CFLAGS) -o $@ $<

src/input.o: src/input.c src/input.h src/board.h
	$(CC) $(CFLAGS) -o $@ $<

# the Alpine VM has no C library to share, so we build one file with everything inside (-static)
dots_and_boxes: $(SOURCES) src/board.h src/game.h src/input.h
	$(CC) -Wall -Werror -std=c11 -static -o $@ $(SOURCES)

.PHONY: static clean

static: dots_and_boxes

clean:
	@rm -rf src/*.o $(OUTPUT) dots_and_boxes valgrind.txt
