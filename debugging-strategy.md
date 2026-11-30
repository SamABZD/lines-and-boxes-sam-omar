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

## 2. Test that the game follows the rules

```
make test
```

- `test_runner` checks the board, the score and whose turn it is.
- `tests/cli.sh` plays 7 full games from the files in `tests/fixtures/`:
  a draw, A wins, B wins, one box, two boxes with one line, invalid moves, and empty input.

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
| `run < tests/fixtures/scoring.in` | run the game with moves from a file |
| `next` / `step` | run one line (`step` also goes inside functions) |
| `print move` / `print *game` | show the move, or the whole game struct |
| `watch -l game->scores[1]` | stop when player B's score changes |
| `backtrace` | show which functions called this one |
| `finish` | run until the current function returns |

Example: does completing a box give the point to the right player?

1. `break game_play_turn if game->moves_played == 3`, then `run < tests/fixtures/scoring.in`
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
valgrind --leak-check=full ./dotsboxes < tests/fixtures/full-game.in
```

Valgrind looks for memory errors (invalid reads/writes, uninitialised values) and leaks.
Result for every game in `tests/fixtures/`: `ERROR SUMMARY: 0 errors`, and no leaks.
Our game uses no `malloc`: the board is a fixed-size array.
The output is saved in `evidence/valgrind-*.log`.

## 5. Bugs we found (scientific debugging)

For each bug: problem → hypothesis → experiment → fix → confirm.

**Bug 1: a test failed on a correct game.**
- Problem: the score test failed even though the game printed the right score.
- Hypothesis: the test files were saved on Windows, so each line ends with `\r\n` and the extra `\r` breaks the comparison.
- Experiment: look for `\r` at the end of the lines (`cat -A` shows it as `^M`).
- Fix: save the test files with Linux line endings (`.gitattributes`).
- Confirm: `make test` passes.

**Bug 2: GDB stopped with an error at the end of the game.**
- Problem: after the game ended, GDB stopped on our watchpoint and printed an error.
- Hypothesis: the watched variable no longer exists when `main` returns, so GDB can't watch it anymore.
- Experiment: `info breakpoints` after the last move: the watchpoint is still active.
- Fix: `delete breakpoints` before letting the game finish.
- Confirm: all 3 GDB scripts end with `PASS`.
