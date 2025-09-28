#include <stdio.h>
#include "board.h"
#include "utils.h"

void init_board(Board* board) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board->grid[i][j] = EMPTY;
        }
    }
}

void display_board(const Board* board) {
    clear_screen();
    
    printf("\n  ");
    for (int j = 0; j < COLS; j++) {
        printf(" %d ", j + 1);
    }
    printf("\n");
    
    for (int i = 0; i < ROWS; i++) {
        printf("  ");
        for (int j = 0; j < COLS; j++) {
            printf("|");
            if (board->grid[i][j] == EMPTY) {
                printf(" ");
            } else if (board->grid[i][j] == PLAYER1) {
                set_color(COLOR_RED);
                printf("X");
                reset_color();
            } else {
                set_color(COLOR_YELLOW);
                printf("O");
                reset_color();
            }
        }
        printf("|\n");
    }
    
    printf("  ");
    for (int j = 0; j < COLS; j++) {
        printf("---");
    }
    printf("-\n");
}

int is_valid_move(const Board* board, int col) {
    if (col < 0 || col >= COLS) {
        return 0;
    }
    return board->grid[0][col] == EMPTY;
}

int make_move(Board* board, int col, int player) {
    if (!is_valid_move(board, col)) {
        return -1;
    }
    
    for (int i = ROWS - 1; i >= 0; i--) {
        if (board->grid[i][col] == EMPTY) {
            board->grid[i][col] = player;
            return i;
        }
    }
    return -1;
}

int check_winner(const Board* board) {
    // Check horizontal
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS - 3; j++) {
            if (board->grid[i][j] != EMPTY &&
                board->grid[i][j] == board->grid[i][j+1] &&
                board->grid[i][j] == board->grid[i][j+2] &&
                board->grid[i][j] == board->grid[i][j+3]) {
                return board->grid[i][j];
            }
        }
    }
    
    // Check vertical
    for (int i = 0; i < ROWS - 3; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board->grid[i][j] != EMPTY &&
                board->grid[i][j] == board->grid[i+1][j] &&
                board->grid[i][j] == board->grid[i+2][j] &&
                board->grid[i][j] == board->grid[i+3][j]) {
                return board->grid[i][j];
            }
        }
    }
    
    // Check diagonal (top-left to bottom-right)
    for (int i = 0; i < ROWS - 3; i++) {
        for (int j = 0; j < COLS - 3; j++) {
            if (board->grid[i][j] != EMPTY &&
                board->grid[i][j] == board->grid[i+1][j+1] &&
                board->grid[i][j] == board->grid[i+2][j+2] &&
                board->grid[i][j] == board->grid[i+3][j+3]) {
                return board->grid[i][j];
            }
        }
    }
    
    // Check diagonal (top-right to bottom-left)
    for (int i = 0; i < ROWS - 3; i++) {
        for (int j = 3; j < COLS; j++) {
            if (board->grid[i][j] != EMPTY &&
                board->grid[i][j] == board->grid[i+1][j-1] &&
                board->grid[i][j] == board->grid[i+2][j-2] &&
                board->grid[i][j] == board->grid[i+3][j-3]) {
                return board->grid[i][j];
            }
        }
    }
    
    return EMPTY;
}

int is_board_full(const Board* board) {
    for (int j = 0; j < COLS; j++) {
        if (board->grid[0][j] == EMPTY) {
            return 0;
        }
    }
    return 1;
}

int count_pieces(const Board* board, int player) {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board->grid[i][j] == player) {
                count++;
            }
        }
    }
    return count;
}
