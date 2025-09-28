# Puissance 4 en C

Un jeu de Puissance 4 (Connect 4) développé en langage C pour Windows, avec une IA avancée utilisant l'algorithme Minimax.

## 🎮 Fonctionnalités

- **Jeu en console** avec interface texte colorée
- **Plateau 6×7** (6 lignes, 7 colonnes)
- **Deux modes de jeu** :
  - Joueur vs Joueur
  - Joueur vs Ordinateur (IA avancée)
- **IA intelligente** :
  - Algorithme Minimax avec profondeur limitée (4 coups)
  - Fonction d'évaluation heuristique
  - Optimisation Alpha-Beta Pruning
- **Détection automatique** de victoire, égalité ou plateau plein
- **Système de scores** sauvegardé dans un fichier
- **Menu principal** interactif

## 🛠️ Compilation

### Avec MinGW/GCC

\`\`\`bash
# Utiliser le Makefile
make

# Ou compiler manuellement
gcc -Wall -Wextra -std=c99 -O2 main.c board.c game.c ai.c utils.c -o puissance4.exe
\`\`\`

### Avec le script batch (Windows)

```batch
compile.bat
