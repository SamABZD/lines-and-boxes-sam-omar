#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "bot.h"
#include "game.h"
#include "input.h"

static void display_game(const Game *game)
{
    board_render(&game->board, stdout);
    printf("Scores: A=%u B=%u | Claimed: %u/%d | Moves: %u/%d\n\n",
           game->scores[0], game->scores[1], game->claimed_boxes,
           TOTAL_BOXES, game->moves_played, TOTAL_EDGES);
}

/* Ask for the game mode: 1 = two players, 2 = against the bot. 0 = input ended. */
static int choose_mode(void)
{
    char line[MOVE_INPUT_CAPACITY];
    int mode;

    while (1) {
        printf("1) Two players\n2) Play against the bot\nChoose 1 or 2: ");
        fflush(stdout);
        if (fgets(line, sizeof line, stdin) == NULL) {
            return 0;
        }
        if (sscanf(line, "%d", &mode) == 1 && (mode == 1 || mode == 2)) {
            return mode;
        }
        puts("Please enter 1 or 2.");
    }
}

int main(void)
{
    Game game;
    int mode;

    srand((unsigned)time(NULL));  /* so the bot's safe lines change every game */
    game_init(&game);
    puts("DOTS AND BOXES - 4x5 boxes");
    mode = choose_mode();
    if (mode == 0) {
        return EXIT_SUCCESS;
    }
    if (mode == 2) {
        puts("You are Player A. The bot is Player B.");
    }
    puts("Enter r1 c1 r2 c2 to join adjacent dots (rows 0..4, columns 0..5).");
    puts("Complete a box to score and play again. EOF exits the game.\n");
    display_game(&game);
    while (!game_is_over(&game)) {
        Move move;
        unsigned claimed;
        Player player = game.current_player;
        InputStatus input_status;
        MoveStatus move_status;

        if (mode == 2 && player == PLAYER_B) {
            move = bot_choose_move(&game.board);
            printf("Bot plays %d %d %d %d\n", move.r1, move.c1, move.r2, move.c2);
        } else {
            printf("Player %c: enter r1 c1 r2 c2 > ", player_label(player));
            if (fflush(stdout) == EOF) {
                fputs("Unable to write output.\n", stderr);
                return EXIT_FAILURE;
            }
            input_status = input_read_move(stdin, &move);
            if (input_status == INPUT_EOF) {
                puts("\nInput ended. Game stopped before completion.");
                return EXIT_SUCCESS;
            }
            if (input_status == INPUT_ERROR) {
                fprintf(stderr, "\n%s\n", input_status_message(input_status));
                return EXIT_FAILURE;
            }
            if (input_status != INPUT_OK) {
                printf("Invalid input: %s Same player's turn.\n",
                       input_status_message(input_status));
                continue;
            }
        }
        move_status = game_play_turn(&game, move, &claimed);
        if (move_status != MOVE_OK) {
            printf("Invalid move: %s Same player's turn.\n",
                   move_status_message(move_status));
            continue;
        }
        if (claimed != 0U) {
            printf("Player %c claimed %u box%s.\n", player_label(player), claimed,
                   claimed == 1U ? "" : "es");
            if (!game_is_over(&game)) {
                printf("Player %c plays again.\n", player_label(player));
            }
        }
        display_game(&game);
    }
    printf("Final score: A=%u B=%u\n", game.scores[0], game.scores[1]);
    if (game_winner(&game) == PLAYER_NONE) {
        puts("It's a draw!");
    } else {
        printf("Player %c wins!\n", player_label(game_winner(&game)));
    }
    return ferror(stdout) ? EXIT_FAILURE : EXIT_SUCCESS;
}
