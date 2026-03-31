#ifndef IMAGE_PROCESSING_H
#define IMAGE_PROCESSING_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <err.h>

#define CV_PI 3.14159265358979323846

// Pixel manipulation
Uint32 get_pixel(SDL_Surface* surface, int x, int y);
void set_pixel(SDL_Surface* surface, int x, int y, Uint32 pixel);

// Image conversion
SDL_Surface* convertToGrayscale(SDL_Surface* surface);
SDL_Surface* convertToBlackAndWhite(SDL_Surface* grayscaleSurface, double thresholdMultiplier);

// Image rotation
SDL_Surface* rotate(SDL_Surface* surface, double degree);

// Grid detection
double detectGrid(SDL_Surface* surface);

// Canny edge detection
void canny_filter(SDL_Surface* surface, int blur_radius, double blur_sigma, int lower_threshold, int upper_threshold);

// Noise reduction
SDL_Surface* reduce_noise(SDL_Surface* surface, int size);

// Box blur
Uint32 box_blur(SDL_Surface* surface, int x, int y, int size);

// Utility functions for image processing
double magnitude(double gx, double gy);
double angle(double gx, double gy);
Uint8 clip(int value);

// Main processing function
int pmain(int argc, char** argv);

#endif // IMAGE_PROCESSING_H
