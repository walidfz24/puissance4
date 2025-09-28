#ifndef AI_H
#define AI_H

#include "board.h"

#define MAX_DEPTH 4
#define WIN_SCORE 1000000
#define LOSE_SCORE -1000000

int get_best_move(const Board* board, int player);
int minimax(Board* board, int depth, int maximizing_player, int alpha, int beta, int player);
int evaluate_board(const Board* board, int player);
int count_alignments(const Board* board, int player, int length);
int check_line(const Board* board, int row, int col, int delta_row, int delta_col, int player, int length);

#endif
