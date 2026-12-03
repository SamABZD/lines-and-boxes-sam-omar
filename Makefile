# Makefile for Dots and Boxes
# make        -> build the game (dotsboxes)
# make clean  -> delete everything that was built

CC = gcc
CFLAGS = -Wall -Werror -g -std=c11 -c
OUTPUT = dotsboxes

SOURCES = main.c board.c game.c input.c bot.c
OBJECTS = $(SOURCES:.c=.o)

# link all the .o files into the game
$(OUTPUT): $(OBJECTS)
	$(CC) -o $@ $^

main.o: main.c game.h board.h input.h bot.h
	$(CC) $(CFLAGS) -o $@ $<

board.o: board.c board.h
	$(CC) $(CFLAGS) -o $@ $<

game.o: game.c game.h board.h
	$(CC) $(CFLAGS) -o $@ $<

input.o: input.c input.h board.h
	$(CC) $(CFLAGS) -o $@ $<

bot.o: bot.c bot.h board.h
	$(CC) $(CFLAGS) -o $@ $<

.PHONY: clean
clean:
	@rm -rf *.o $(OUTPUT)
