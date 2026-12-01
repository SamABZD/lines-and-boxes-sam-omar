#ifndef DOTS_BOT_H
#define DOTS_BOT_H

#include "board.h"

/* Choose the bot's next line. The board must have at least one free line. */
Move bot_choose_move(const Board *board);

#endif
