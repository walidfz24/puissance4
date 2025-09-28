#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "utils.h"

int main() {
    srand(time(NULL));
    
    printf("=== PUISSANCE 4 ===\n");
    printf("Bienvenue dans le jeu Puissance 4!\n\n");
    
    int choice;
    do {
        printf("\n=== MENU PRINCIPAL ===\n");
        printf("1. Joueur vs Joueur\n");
        printf("2. Joueur vs Ordinateur\n");
        printf("3. Afficher les scores\n");
        printf("4. Quitter\n");
        printf("Votre choix: ");
        
        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            choice = 0;
        }
        
        switch (choice) {
            case 1:
                play_game(PLAYER_VS_PLAYER);
                break;
            case 2:
                play_game(PLAYER_VS_AI);
                break;
            case 3:
                display_scores();
                break;
            case 4:
                printf("Merci d'avoir joue! Au revoir!\n");
                break;
            default:
                printf("Choix invalide. Veuillez reessayer.\n");
        }
    } while (choice != 4);
    
    return 0;
}
