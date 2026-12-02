# Debugging strategy

We debug on Linux (Ubuntu).

## 1. Compiler

The Makefile uses `-Wall -Werror -g`:
- `-Wall` shows warnings, `-Werror` makes them errors so we fix them all.
- `-g` lets GDB show our variables and line numbers.

## 2. GDB

```
gdb ./dotsboxes
(gdb) break game_play_turn
(gdb) break bot_choose_move
(gdb) run
```

Then we play normally. GDB stops at every move and we check:
- `print move` → the move that was played
- `print *game` → the board, scores and whose turn it is
- `next` → run one line
- `finish` → in `bot_choose_move`, shows the move the bot chose
- `continue` → go to the next move

What we checked:
- a completed box gives the point to the right player, and the same player plays again
- a repeated or wrong move changes nothing
- the bot only chooses lines that are not drawn yet, and takes a box when it can

## 3. Valgrind

```
valgrind --leak-check=full ./dotsboxes
```

We played a full game against the bot. Result: `ERROR SUMMARY: 0 errors`, no memory leaks.
