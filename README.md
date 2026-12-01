# Dots and Boxes

Sam and Omar. A Dots and Boxes game in C, on a board of 4x5 boxes.

## Play

```sh
make
./dotsboxes
```

Choose `1` for two players, or `2` to play against the bot (you are A, the bot is B).

To draw a line, type the two dots: `row1 col1 row2 col2`.
Example: `0 0 0 1` draws the top-left line.

Complete a box to get a point and play again. The player with the most boxes wins.

## The bot

On its turn the bot:
1. takes a box if it can,
2. otherwise draws a line that does not give us a box,
3. if every line gives boxes away, draws the one that gives the fewest.

## Debugging

See [debugging-strategy.md](debugging-strategy.md).
