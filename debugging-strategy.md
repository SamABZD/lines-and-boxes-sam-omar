# Debugging strategy

We followed the steps from Lecture 7 (Design and Debugging).
Run everything on Linux (for example the Alpine VM), because GDB and Valgrind need Linux.

## 1. Let the compiler find bugs first

Our Makefile compiles with:

```
-Wall -Werror -g
```

- `-Wall` turns on the common warnings.
- `-Werror` turns every warning into an error, so we can't ignore one.
- `-g` adds debug info, so GDB can show our variables and line numbers.

The code compiles with no warnings.

## 2. Saved games

The folder `inputs/` has 7 games saved as lists of moves, so we can replay the same game
in GDB and Valgrind instead of typing the moves every time:

| File | What happens |
|---|---|
| `scoring.in` | B completes one box and plays again |
| `double-box.in` | one line closes two boxes |
| `invalid.in` | wrong input and repeated lines |
| `full-game.in` | a full game that ends in a draw |
| `a-win.in` / `b-win.in` | full games that A / B wins |
| `empty.in` | no input at all |

Example: `./dotsboxes < inputs/scoring.in`

## 3. GDB

Start the game in GDB:

```
gdb ./dotsboxes
```

The commands we used:

| Command | What it does |
|---|---|
| `break game_play_turn` | stop every time a move is played |
| `break game_play_turn if game->moves_played == 3` | stop only at the 4th move (conditional breakpoint) |
| `run < inputs/scoring.in` | run the game with moves from a file |
| `next` / `step` | run one line (`step` also goes inside functions) |
| `print move` / `print *game` | show the move, or the whole game struct |
| `watch -l game->scores[1]` | stop when player B's score changes |
| `backtrace` | show which functions called this one |
| `finish` | run until the current function returns |

Example: does completing a box give the point to the right player?

1. `break game_play_turn if game->moves_played == 3`, then `run < inputs/scoring.in`
2. `print *game`: B's score is 0 before the move.
3. `watch -l game->scores[1]`, then `continue`: GDB stops when B's score becomes 1.
4. `finish`, then `print *game`: B owns box (0,0) and it is still B's turn. Correct.

We saved this check in `debug/scoring.gdb`, so it can be run again in one command:

```
gdb -q -batch -x debug/scoring.gdb ./dotsboxes
```

`debug/double-box.gdb` checks one line closing two boxes.
`debug/invalid.gdb` checks that a repeated line changes nothing.

## 4. Valgrind

```
valgrind --leak-check=full ./dotsboxes < inputs/full-game.in
```

Valgrind looks for memory errors (invalid reads/writes, uninitialised values) and leaks.
Result for every game in `inputs/`: `ERROR SUMMARY: 0 errors`, and no leaks.
Our game uses no `malloc`: the board is a fixed-size array.
The output is saved in `evidence/valgrind-*.log`.

## 5. Bugs we found (scientific debugging)

For each bug: problem → hypothesis → experiment → fix → confirm.

**Bug 1 (Sprint 1): a score check failed on a correct game.**
- Problem: the check said the score was wrong, even though the game printed the right score.
- Hypothesis: the saved files were made on Windows, so each line ends with `\r\n` and the extra `\r` breaks the comparison.
- Experiment: look for `\r` at the end of the lines (`cat -A` shows it as `^M`).
- Fix: save the files with Linux line endings (`.gitattributes`).
- Confirm: the check passes.

**Bug 2: GDB stopped with an error at the end of the game.**
- Problem: after the game ended, GDB stopped on our watchpoint and printed an error.
- Hypothesis: the watched variable no longer exists when `main` returns, so GDB can't watch it anymore.
- Experiment: `info breakpoints` after the last move: the watchpoint is still active.
- Fix: `delete breakpoints` before letting the game finish.
- Confirm: all 3 GDB scripts end with `PASS`.
