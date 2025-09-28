# Makefile for Connect 4 (Puissance 4) - Windows with MinGW
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
TARGET = puissance4.exe
SOURCES = main.c board.c game.c ai.c utils.c
OBJECTS = $(SOURCES:.c=.o)

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET)

# Compile source files to object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build files
clean:
	del /Q *.o $(TARGET) 2>nul || true

# Clean and rebuild
rebuild: clean all

# Run the program
run: $(TARGET)
	./$(TARGET)

# Dependencies
main.o: main.c game.h utils.h
board.o: board.c board.h utils.h
game.o: game.c game.h board.h ai.h utils.h
ai.o: ai.c ai.h board.h
utils.o: utils.c utils.h

.PHONY: all clean rebuild run
