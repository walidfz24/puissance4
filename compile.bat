@echo off
echo Compilation du jeu Puissance 4...
echo.

gcc -Wall -Wextra -std=c99 -O2 -c main.c -o main.o
gcc -Wall -Wextra -std=c99 -O2 -c board.c -o board.o
gcc -Wall -Wextra -std=c99 -O2 -c game.c -o game.o
gcc -Wall -Wextra -std=c99 -O2 -c ai.c -o ai.o
gcc -Wall -Wextra -std=c99 -O2 -c utils.c -o utils.o

gcc main.o board.o game.o ai.o utils.o -o puissance4.exe

if exist puissance4.exe (
    echo Compilation reussie! Executable: puissance4.exe
    echo.
    echo Pour jouer, tapez: puissance4.exe
) else (
    echo Erreur de compilation!
)

pause
