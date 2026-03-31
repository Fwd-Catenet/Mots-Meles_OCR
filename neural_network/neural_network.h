#ifndef NEURAL_NETWORK_H
#define NEURAL_NETWORK_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <dirent.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

// -------------------------
// Configuration
// -------------------------
#define IMAGE_WIDTH 28
#define IMAGE_HEIGHT 28
#define INPUT_SIZE (IMAGE_WIDTH * IMAGE_HEIGHT)
#define HIDDEN_SIZE 128
#define OUTPUT_SIZE 26

#define LEARNING_RATE 0.005
#define EPOCHS 10

// Directory for training images
extern const char *TRAIN_DIR; 

// -------------------------
// Data structures
// -------------------------
typedef struct {
    float input[INPUT_SIZE];
    int label;
} Sample;

typedef struct {
    Sample *samples;
    int count;
} Dataset;

// -------------------------
// Public API
// -------------------------

/**
 * @brief Initialize the network weights randomly.
 * 
 * This function must be called before training if the weights
 * are not being loaded from a file.
 */
void init_weights(void);

/**
 * @brief Load network weights from a binary file.
 * 
 * @param filename The path to the file containing the weights.
 * @return int 0 on success, non-zero on error.
 */
int load_weights(const char *filename);

/**
 * @brief Save the current network weights to a binary file.
 * 
 * @param filename The path to save the weights.
 * @return int 0 on success, non-zero on error.
 */
int save_weights(const char *filename);

/**
 * @brief Predict the character represented by the image at image_path.
 * 
 * This function assumes the network has already been trained or weights have been loaded.
 * 
 * @param image_path The path to the image file (PNG format).
 * @return char The predicted character (A-Z), or '?' on error.
 */
char predict_character_from_image(const char *image_path);

/**
 * @brief A disabled main function kept for reference. Not meant to be called directly.
 * 
 * @param argc Argument count.
 * @param argv Argument values.
 * @return int Exit status (not used).
 */
int main_disabled(int argc, char *argv[]);

#endif // NEURAL_NETWORK_H
