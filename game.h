#ifndef GAME_H
#define GAME_H

#include "board.h"

typedef enum {
    PLAYER_VS_PLAYER,
    PLAYER_VS_AI
} GameMode;

typedef struct {
    int player1_wins;
    int player2_wins;
    int draws;
} GameStats;

void play_game(GameMode mode);
void save_score(int winner);
void display_scores(void);

#endif
