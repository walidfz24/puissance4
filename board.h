#ifndef BOARD_H
#define BOARD_H

#define ROWS 6
#define COLS 7
#define EMPTY 0
#define PLAYER1 1
#define PLAYER2 2

typedef struct {
    int grid[ROWS][COLS];
} Board;

void init_board(Board* board);
void display_board(const Board* board);
int is_valid_move(const Board* board, int col);
int make_move(Board* board, int col, int player);
int check_winner(const Board* board);
int is_board_full(const Board* board);
int count_pieces(const Board* board, int player);

#endif
