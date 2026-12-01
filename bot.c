#include <stdlib.h>

#include "bot.h"

/* Put every line that is not drawn yet in moves[]. Returns how many there are. */
static int free_moves(const Board *board, Move moves[])
{
    int count = 0;

    for (int r = 0; r < DOT_ROWS; r++) {
        for (int c = 0; c < BOX_COLS; c++) {
            if (!board->horizontal[r][c]) {
                moves[count++] = (Move){r, c, r, c + 1};
            }
        }
    }
    for (int r = 0; r < BOX_ROWS; r++) {
        for (int c = 0; c < DOT_COLS; c++) {
            if (!board->vertical[r][c]) {
                moves[count++] = (Move){r, c, r + 1, c};
            }
        }
    }
    return count;
}

/* How many sides of box (r, c) are drawn: 0 to 4. */
static int count_sides(const Board *board, int r, int c)
{
    return board->horizontal[r][c] + board->horizontal[r + 1][c] +
           board->vertical[r][c] + board->vertical[r][c + 1];
}

/* True if an empty box has 3 sides, so the next player can take it. */
static bool gives_a_box(const Board *board)
{
    for (int r = 0; r < BOX_ROWS; r++) {
        for (int c = 0; c < BOX_COLS; c++) {
            if (board->owners[r][c] == PLAYER_NONE && count_sides(board, r, c) == 3) {
                return true;
            }
        }
    }
    return false;
}

Move bot_choose_move(const Board *board)
{
    Move moves[TOTAL_EDGES];
    Move safe[TOTAL_EDGES];
    int count = free_moves(board, moves);
    int safe_count = 0;

    for (int i = 0; i < count; i++) {
        Board copy = *board;  /* try the move on a copy, never on the real board */
        unsigned claimed;

        board_apply_move(&copy, moves[i], PLAYER_B, &claimed);
        /* Rule 1: this line completes a box, so take it. */
        if (claimed > 0) {
            return moves[i];
        }
        /* Rule 2: remember the lines that give nothing to the other player. */
        if (!gives_a_box(&copy)) {
            safe[safe_count++] = moves[i];
        }
    }
    /* Pick a random safe line, so the bot does not always play the same game. */
    if (safe_count > 0) {
        return safe[rand() % safe_count];
    }
    return moves[0];
}
