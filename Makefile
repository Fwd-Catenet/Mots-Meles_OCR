# Additional include directories
INCLUDE_DIRS =  solver/include window/include pretraitement
INCLUDES = $(addprefix -I, $(INCLUDE_DIRS))

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -O3 `pkg-config --cflags sdl2 SDL2_image  gtk+-3.0 ` $(INCLUDES)
LDLIBS = `pkg-config --libs sdl2 SDL2_image gtk+-3.0` -lm 

# Directories
SRC_DIR = .
BUILD_DIR = build
BIN_DIR = bin
INCLUDE_DIR = include
LIB_DIR = lib


# Source files and object files
SRCS = $(wildcard $(SRC_DIR)/*.c) \
       $(wildcard solver/src/*.c) \
       $(wildcard window/src/*c) \
       $(wildcard pretraitement/*.c)


# $(wildcard pretraitement/*.c) \
#        $(wildcard neural_network/*.c) \
#        $(wildcard grid_processing/*.c) \


OBJS = $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# Target executable
TARGET = $(BIN_DIR)/dacia

# Default rule
all: $(TARGET)

# Linking the executable
$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)


# Compiling source files into object files
$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean rule to remove build artifacts
clean:
	rm -rf $(BUILD_DIR)/* $(BIN_DIR)/*

# Phony targets
.PHONY: all clean
