#pragma once
#include <stdio.h>
#include <err.h>
#include <math.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>


//Perspective Transform
SDL_Surface* perspective_transform(SDL_Surface* surface, double corners[4][2]);

//Edge Detection
void canny(SDL_Surface* grayscaleImage);

//Filters
void gaussian_blur(SDL_Surface *surface, int radius, double sigma);
int str_to_int(char *str);
void median_filter(SDL_Surface *surface, int window_size);
SDL_Surface* dilate(SDL_Surface* input, int kernel_size);
void enhance_contrast(SDL_Surface *surface);
SDL_Surface* threshold(SDL_Surface *input, Uint8 threshold_value);
void otsu_adaptive_threshold(SDL_Surface *surface);
SDL_Surface* adaptive_threshold(SDL_Surface* surface, int neighborhood_size, int C);
