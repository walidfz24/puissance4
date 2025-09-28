#include <stdio.h>
#include <limits.h>
#include "ai.h"
#include "board.h"

int get_best_move(const Board* board, int player) {
    int best_move = 0;
    int best_score = INT_MIN;
    
    for (int col = 0; col < COLS; col++) {
        if (is_valid_move(board, col)) {
            Board temp_board = *board;
            make_move(&temp_board, col, player);
            
            int score = minimax(&temp_board, MAX_DEPTH - 1, 0, INT_MIN, INT_MAX, player);
            
            if (score > best_score) {
                best_score = score;
                best_move = col;
            }
        }
    }
    
    return best_move;
}

int minimax(Board* board, int depth, int maximizing_player, int alpha, int beta, int player) {
    int winner = check_winner(board);
    
    // Terminal conditions
    if (winner == player) {
        return WIN_SCORE + depth;
    } else if (winner != EMPTY) {
        return LOSE_SCORE - depth;
    } else if (depth == 0 || is_board_full(board)) {
        return evaluate_board(board, player);
    }
    
    if (maximizing_player) {
        int max_eval = INT_MIN;
        
        for (int col = 0; col < COLS; col++) {
            if (is_valid_move(board, col)) {
                make_move(board, col, player);
                int eval = minimax(board, depth - 1, 0, alpha, beta, player);
                
                // Undo move
                for (int row = 0; row < ROWS; row++) {
                    if (board->grid[row][col] == player) {
                        board->grid[row][col] = EMPTY;
                        break;
                    }
                }
                
                max_eval = (eval > max_eval) ? eval : max_eval;
                alpha = (alpha > eval) ? alpha : eval;
                
                if (beta <= alpha) {
                    break; // Alpha-beta pruning
                }
            }
        }
        return max_eval;
    } else {
        int min_eval = INT_MAX;
        int opponent = (player == PLAYER1) ? PLAYER2 : PLAYER1;
        
        for (int col = 0; col < COLS; col++) {
            if (is_valid_move(board, col)) {
                make_move(board, col, opponent);
                int eval = minimax(board, depth - 1, 1, alpha, beta, player);
                
                // Undo move
                for (int row = 0; row < ROWS; row++) {
                    if (board->grid[row][col] == opponent) {
                        board->grid[row][col] = EMPTY;
                        break;
                    }
                }
                
                min_eval = (eval < min_eval) ? eval : min_eval;
                beta = (beta < eval) ? beta : eval;
                
                if (beta <= alpha) {
                    break; // Alpha-beta pruning
                }
            }
        }
        return min_eval;
    }
}

int evaluate_board(const Board* board, int player) {
    int opponent = (player == PLAYER1) ? PLAYER2 : PLAYER1;
    int score = 0;
    
    // Evaluate alignments of different lengths
    score += count_alignments(board, player, 4) * 1000;
    score += count_alignments(board, player, 3) * 100;
    score += count_alignments(board, player, 2) * 10;
    
    score -= count_alignments(board, opponent, 4) * 1000;
    score -= count_alignments(board, opponent, 3) * 100;
    score -= count_alignments(board, opponent, 2) * 10;
    
    // Prefer center columns
    for (int row = 0; row < ROWS; row++) {
        if (board->grid[row][COLS/2] == player) {
            score += 3;
        } else if (board->grid[row][COLS/2] == opponent) {
            score -= 3;
        }
    }
    
    return score;
}

int count_alignments(const Board* board, int player, int length) {
    int count = 0;
    
    // Check all directions
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            // Horizontal
            if (col <= COLS - length) {
                count += check_line(board, row, col, 0, 1, player, length);
            }
            // Vertical
            if (row <= ROWS - length) {
                count += check_line(board, row, col, 1, 0, player, length);
            }
            // Diagonal (top-left to bottom-right)
            if (row <= ROWS - length && col <= COLS - length) {
                count += check_line(board, row, col, 1, 1, player, length);
            }
            // Diagonal (top-right to bottom-left)
            if (row <= ROWS - length && col >= length - 1) {
                count += check_line(board, row, col, 1, -1, player, length);
            }
        }
    }
    
    return count;
}

int check_line(const Board* board, int row, int col, int delta_row, int delta_col, int player, int length) {
    int player_count = 0;
    int empty_count = 0;
    
    for (int i = 0; i < length; i++) {
        int current_row = row + i * delta_row;
        int current_col = col + i * delta_col;
        
        if (board->grid[current_row][current_col] == player) {
            player_count++;
        } else if (board->grid[current_row][current_col] == EMPTY) {
            empty_count++;
        } else {
            return 0; // Opponent piece blocks this line
        }
    }
    
    // Return 1 if this line has potential (contains only player pieces and empty spaces)
    return (player_count > 0 && player_count + empty_count == length) ? 1 : 0;
}
