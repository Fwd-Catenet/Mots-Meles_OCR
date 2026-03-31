#ifndef GRID_PROCESSING_H
#define GRID_PROCESSING_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

// Pixel structure representing a single pixel’s coordinates
typedef struct {
    int x;
    int y;
} Pixel;

// Letter structure representing a connected component of black pixels (e.g., a character)
typedef struct {
    Pixel *pixels;   // dynamic array of pixels belonging to this letter
    int nbPixels;    // number of pixels in the letter
    int top;         // top boundary of the letter
    int bottom;      // bottom boundary of the letter
    int left;        // left boundary of the letter
    int right;       // right boundary of the letter
} Letter;

/**
 * @brief Add a pixel to a given Letter structure, updating its boundaries as necessary.
 * @param lol Pointer to the Letter structure.
 * @param pixel Pixel to be added.
 */
void addpixel(Letter* lol, Pixel pixel);

/**
 * @brief Load an image from a given file path into an SDL_Surface.
 * @param path Path to the image file.
 * @return Pointer to the loaded SDL_Surface.
 */
SDL_Surface* load_image(const char path[]);

/**
 * @brief Process the given surface to identify connected components (letters).
 * 
 * This function scans the image, identifies connected black pixel areas (letters),
 * filters them based on size and aspect ratio thresholds, and returns a dynamically 
 * allocated array of Letter structures and their count.
 * 
 * @param surface SDL_Surface containing the preprocessed (thresholded) image.
 * @param letterlist_ptr Output pointer to an array of Letter structures found.
 * @param numberLetters_ptr Output pointer to an integer containing the number of letters.
 */
void process_grid(SDL_Surface* surface, Letter** letterlist_ptr, int* numberLetters_ptr);

/**
 * @brief Shifts the elements in an integer array starting from a given index to the right.
 * @param array The integer array.
 * @param index Starting index to begin shifting.
 * @param len Length of the array.
 */
void shift(int *array, int index, int len);

/**
 * @brief Identify "words" from a set of letters that are not part of the puzzle’s solution grid.
 * 
 * A "word" here is determined by alignment and frequency of occurrences along the x and y axes.
 * 
 * @param surface SDL_Surface on which the letters were found.
 * @param letterlist Array of Letter structures.
 * @param numberOfLetters Number of letters in the array.
 * @param gridLetterListSize Output pointer to the number of identified "word" letters.
 * @return Dynamically allocated array of Letter structures that form words.
 */
Letter* isWord(SDL_Surface* surface, Letter* letterlist, int numberOfLetters, int* gridLetterListSize);

/**
 * @brief Identify the solution grid letters in a puzzle image.
 * 
 * This function attempts to filter out non-grid letters by frequency and alignment criteria.
 * 
 * @param surface SDL_Surface on which the letters were found.
 * @param letterlist Array of Letter structures.
 * @param numberOfLetters Number of letters in the array.
 * @param gridLetterListSize Output pointer to the number of identified grid letters.
 * @return Dynamically allocated array of Letter structures that belong to the grid.
 */
Letter* isLetter(SDL_Surface* surface, Letter* letterlist, int numberOfLetters, int* gridLetterListSize);

/**
 * @brief Highlight the bounding box area of the identified grid letters in the image.
 * @param surface SDL_Surface to draw on.
 * @param gridLetters Array of Letter structures.
 * @param gridLetterListSize Number of grid letters.
 */
void highlight_grid_area(SDL_Surface *surface, Letter *gridLetters, int gridLetterListSize);

/**
 * @brief Compute the average minimal distance between letters.
 * 
 * For each letter, finds the closest letter and computes the average of these minimum distances.
 * 
 * @param letterlist Array of Letter structures.
 * @param numberOfLetters Number of letters.
 * @param min_distances Pre-allocated array to store minimum distances per letter.
 * @param average_distance Pointer to a double where the average distance will be stored.
 */
void average_min_distance(Letter* letterlist, int numberOfLetters, double *min_distances, double *average_distance);

/**
 * @brief Display a given letter on the given SDL_Surface in a specified color.
 * @param surface SDL_Surface to draw on.
 * @param letter Letter structure to display.
 * @param color Color (Uint32) used to draw the letter’s pixels.
 */
void show_letter(SDL_Surface *surface, Letter letter, Uint32 color);

/**
 * @brief Save a given Letter’s bitmap to a PNG file.
 * 
 * The letter is normalized to a bounding box of minimal size. Non-letter area is filled with white.
 * 
 * @param surface Source SDL_Surface containing the letter.
 * @param letter Letter structure.
 * @param path Directory to save the image in.
 * @param filename Filename of the saved image.
 */
void save_letter(SDL_Surface *surface, Letter letter, const char *path, const char *filename);

/**
 * @brief Arrange letters into a 2D matrix representing lines and columns.
 * 
 * Letters are grouped into lines based on their vertical alignment and further sorted 
 * horizontally. This helps in identifying text lines in the puzzle.
 * 
 * @param letterList Array of Letter structures.
 * @param letterListSize Number of letters.
 * @param rowCount Output pointer to the number of rows identified.
 * @param colCountPtr Output pointer to an array that holds the number of letters per row.
 * @return A 2D array (Letter**) representing the arranged letters by rows and columns.
 */
Letter** matrica(Letter* letterList, int letterListSize, int* rowCount, int** colCountPtr);

/**
 * @brief Arrange letters into a 3D matrix grouped by lines and words.
 * 
 * Letters are grouped into lines first, then each line is split into words based on horizontal gaps.
 * 
 * @param letterList Array of Letter structures representing words.
 * @param letterListSize Number of letters.
 * @param rowCount Output pointer to the number of lines identified.
 * @param wordCountPtr Output pointer to an array that holds the number of words per line.
 * @param letterCountMatrixPtr Output pointer to a 2D array holding letter counts per word.
 * @return A 3D array (Letter***) representing lines -> words -> letters.
 */
Letter*** matrica_words(Letter* letterList, int letterListSize, int* rowCount, int** wordCountPtr, int*** letterCountMatrixPtr);

/**
 * @brief Compute the final puzzle solution, saving and recognizing letters and words.
 * 
 * This function demonstrates the main puzzle solving process using the previously defined 
 * functions. It processes the grid, identifies letters, words, and then runs a solver to 
 * connect words in the puzzle.
 * 
 * @param argc Argument count.
 * @param argv Argument values.
 * @return EXIT_SUCCESS on success, else EXIT_FAILURE.
 */
int compute(int argc, char *argv[]);

#endif // GRID_PROCESSING_H
