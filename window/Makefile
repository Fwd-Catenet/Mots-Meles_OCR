# Compiler and flags
CC = gcc
CFLAGS = -Wall -O2 $(shell pkg-config --cflags gtk+-3.0)
LIBS = $(shell pkg-config --libs gtk+-3.0) -lm -lSDL2_image -lSDL2

# Source files
SRC = \
    src/window.c \
    ../grid_processing/grid_processing.c \
    ../neural_network/neural_network.c \
    ../pretraitement/image_processing.c \
    ../solver/src/solver.c \
    ../pretraitement/gaussian_blur.c \
    ../pretraitement/utils.c \
    ../pretraitement/median.c \
    ../pretraitement/perspective.c \
    ../pretraitement/dilate.c \
    ../pretraitement/contrast.c \
    ../pretraitement/threshold.c \
    ../pretraitement/otsu.c \
    ../pretraitement/adaptive_threshold.c \
    ../pretraitement/canny.c \
    ../solver/src/utils.c \
    ../solver/src/cell.c

# Object files
OBJ = $(SRC:.c=.o)

# Default target
all: window

# Build the final executable
window: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@ $(LIBS)

# Compile .c to .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up
clean:
	rm -f $(OBJ) window

.PHONY: all clean
