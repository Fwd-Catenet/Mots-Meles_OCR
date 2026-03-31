CC = gcc
CFLAGS = -Wall -Wextra -O2 \
         -I../neural_network \
         -I../solver/include \
         $(shell pkg-config --cflags sdl2 SDL2_image)
LDFLAGS = $(shell pkg-config --libs sdl2 SDL2_image) -lm
# If you have libraries for the solver and neural network, for example:
# LDFLAGS += -L../neural_network -lneural_network -L../solver -lsolver

SOURCES = grid_processing.c
OBJECTS = $(SOURCES:.c=.o)
TARGET = grid_processing

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)
