#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "board.h"
#include "ai.h"
#include "utils.h"

void play_game(GameMode mode) {
    Board board;
    init_board(&board);
    
    int current_player = PLAYER1;
    int winner = EMPTY;
    int col;
    
    printf("\n=== NOUVELLE PARTIE ===\n");
    if (mode == PLAYER_VS_PLAYER) {
        printf("Mode: Joueur vs Joueur\n");
        printf("Joueur 1: X (Rouge), Joueur 2: O (Jaune)\n");
    } else {
        printf("Mode: Joueur vs Ordinateur\n");
        printf("Vous: X (Rouge), Ordinateur: O (Jaune)\n");
    }
    
    while (winner == EMPTY && !is_board_full(&board)) {
        display_board(&board);
        
        if (current_player == PLAYER1) {
            printf("\nJoueur %d, choisissez une colonne (1-%d): ", current_player, COLS);
            if (scanf("%d", &col) != 1) {
                clear_input_buffer();
                printf("Entree invalide. Veuillez entrer un nombre.\n");
                continue;
            }
            col--; // Convert to 0-based index
        } else {
            if (mode == PLAYER_VS_AI) {
                printf("\nL'ordinateur reflechit...\n");
                col = get_best_move(&board, PLAYER2);
                printf("L'ordinateur joue dans la colonne %d\n", col + 1);
            } else {
                printf("\nJoueur %d, choisissez une colonne (1-%d): ", current_player, COLS);
                if (scanf("%d", &col) != 1) {
                    clear_input_buffer();
                    printf("Entree invalide. Veuillez entrer un nombre.\n");
                    continue;
                }
                col--; // Convert to 0-based index
            }
        }
        
        if (make_move(&board, col, current_player) == -1) {
            printf("Mouvement invalide. Essayez une autre colonne.\n");
            continue;
        }
        
        winner = check_winner(&board);
        current_player = (current_player == PLAYER1) ? PLAYER2 : PLAYER1;
    }
    
    display_board(&board);
    
    if (winner != EMPTY) {
        if (mode == PLAYER_VS_AI && winner == PLAYER2) {
            printf("\nL'ordinateur a gagne! Meilleure chance la prochaine fois.\n");
        } else {
            printf("\nFelicitations! Joueur %d a gagne!\n", winner);
        }
        save_score(winner);
    } else {
        printf("\nMatch nul! Le plateau est plein.\n");
        save_score(0); // 0 for draw
    }
    
    printf("\nAppuyez sur Entree pour continuer...");
    clear_input_buffer();
    getchar();
}

void save_score(int winner) {
    FILE* file = fopen("scores.txt", "a");
    if (file == NULL) {
        printf("Erreur: Impossible d'ouvrir le fichier de scores.\n");
        return;
    }
    
    if (winner == 0) {
        fprintf(file, "Match nul\n");
    } else {
        fprintf(file, "Joueur %d a gagne\n", winner);
    }
    
    fclose(file);
}

void display_scores(void) {
    FILE* file = fopen("scores.txt", "r");
    if (file == NULL) {
        printf("Aucun score enregistre pour le moment.\n");
        return;
    }
    
    printf("\n=== HISTORIQUE DES SCORES ===\n");
    char line[100];
    int game_number = 1;
    
    while (fgets(line, sizeof(line), file)) {
        printf("Partie %d: %s", game_number++, line);
    }
    
    fclose(file);
    
    printf("\nAppuyez sur Entree pour continuer...");
    clear_input_buffer();
    getchar();
}
