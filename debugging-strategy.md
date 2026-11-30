# Debugging strategy

We debug on a normal Linux (Ubuntu), following Lecture 7. The Alpine VM only has the game, not GDB or Valgrind.

## 1. Compiler

The Makefile uses `-Wall -Werror -g`:
- `-Wall` shows warnings, `-Werror` makes them errors so we fix them all.
- `-g` lets GDB show our variables and line numbers.

## 2. GDB

```
gdb ./dotsboxes
(gdb) break game_play_turn
(gdb) run
```

Then we play normally. Every time a move is played, GDB stops and we check:
- `print move` → the move we typed
- `print *game` → the board, scores and whose turn it is
- `next` → run one line, then `print *game` again
- `continue` → go to the next move

What we checked: a completed box gives the point to the right player, the same player plays again,
and a repeated or wrong move changes nothing.

## 3. Valgrind

```
valgrind --leak-check=full ./dotsboxes
```

We played a full game. Result: `ERROR SUMMARY: 0 errors`, no memory leaks.
