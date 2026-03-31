#define CV_PI 3.14159265358979323846
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "pretraitement.h"


//get the pixel value at a specific position
Uint32 get_pixel(SDL_Surface* surface, int x, int y)
{
    int bpp = surface->format->BytesPerPixel;
    Uint8* p = (Uint8*)surface->pixels + y * surface->pitch + x * bpp;

    switch (bpp) {
        case 1:
            return *p;
        case 2:
            return *(Uint16*)p;
        case 3:
            if (SDL_BYTEORDER == SDL_BIG_ENDIAN)
                return p[0] << 16 | p[1] << 8 | p[2];
            else
                return p[0] | p[1] << 8 | p[2] << 16;
        case 4:
            return *(Uint32*)p;
        default:
            return 0; // Shouldn't happen, but silence the compiler warning
    }
}

//set the pixel value at a specific position
void set_pixel(SDL_Surface* surface, int x, int y, Uint32 pixel)
{
    int bpp = surface->format->BytesPerPixel;
    Uint8* p = (Uint8*)surface->pixels + y * surface->pitch + x * bpp;

    switch (bpp)
    {
        case 1:
            *p = (Uint8)pixel;
            break;
        case 2:
            *(Uint16*)p = (Uint16)pixel;
            break;
        case 3:
            if (SDL_BYTEORDER == SDL_BIG_ENDIAN)
            {
                p[0] = (pixel >> 16) & 0xFF;
                p[1] = (pixel >> 8) & 0xFF;
                p[2] = pixel & 0xFF;
            }
            else
            {
                p[0] = pixel & 0xFF;
                p[1] = (pixel >> 8) & 0xFF;
                p[2] = (pixel >> 16) & 0xFF;
            }
            break;
        case 4:
            *(Uint32*)p = pixel;
            break;
    }
}

//convert an SDL surface to grayscale
SDL_Surface* convertToGrayscale(SDL_Surface* surface)
{
    // Ensure the surface is valid
    if (surface == NULL)
    {
        fprintf(stderr, "Invalid surface!\n");
        return NULL;
    }

    // Create a copy of the original surface
    SDL_Surface* grayscaleSurface = SDL_ConvertSurfaceFormat(surface, SDL_PIXELFORMAT_RGB24, 0);
    if (grayscaleSurface == NULL)
    {
        fprintf(stderr, "Unable to create grayscale surface! SDL_Error: %s\n", SDL_GetError());
        return NULL;
    }

    // Lock the surface to allow pixel manipulation
    if (SDL_LockSurface(grayscaleSurface) != 0)
    {
        fprintf(stderr, "Unable to lock surface! SDL_Error: %s\n", SDL_GetError());
        SDL_FreeSurface(grayscaleSurface);
        return NULL;
    }

    // Get the surface's pixel format
    SDL_PixelFormat* format = grayscaleSurface->format;

    // Loop through each pixel in the surface
    for (int y = 0; y < grayscaleSurface->h; y++)
    {
        for (int x = 0; x < grayscaleSurface->w; x++)
        {
            // Get the pixel at the current position
            Uint32 pixel = get_pixel(grayscaleSurface, x, y);

            // Extract the RGB components
            Uint8 r, g, b;
            SDL_GetRGB(pixel, format, &r, &g, &b);

            // Calculate the grayscale value
            Uint8 gray = (Uint8)(0.3 *r + 0.59 *g + 0.11 *b);

            // Set the pixel to the grayscale value
            set_pixel(grayscaleSurface,x,y,SDL_MapRGB(format,gray,gray,gray));
        }
    }

    // Unlock the surface
    SDL_UnlockSurface(grayscaleSurface);

    return grayscaleSurface;
}

//convert an SDL surface to black and white
SDL_Surface* convertToBlackAndWhite(SDL_Surface* grayscaleSurface,double thresholdMultiplier )
{
// Ensure the grayscale surface is valid
    if (grayscaleSurface == NULL) {
        fprintf(stderr, "Invalid grayscale surface!\n");
        return NULL;
    }

    // Calculate the average grayscale value
    Uint64 sum = 0;
    int pixelCount = 0;

    // Loop through each pixel in the grayscale surface
    for (int y = 0; y < grayscaleSurface->h; y++) {
        for (int x = 0; x < grayscaleSurface->w; x++) {
            Uint32 pixel = get_pixel(grayscaleSurface, x, y);
            Uint8 gray;
            SDL_GetRGB(pixel, grayscaleSurface->format, &gray, &gray, &gray);
            sum += gray;
            pixelCount++;
        }
    }

    // Calculate the average grayscale value
    double averageGray = (double)sum / pixelCount;

    // Calculate the threshold based on the average grayscale value and the multiplier
    Uint8 threshold = (Uint8)(averageGray * thresholdMultiplier);

    // Create a copy of the grayscale surface
    SDL_Surface* bwSurface = SDL_ConvertSurfaceFormat(grayscaleSurface, SDL_PIXELFORMAT_RGB24, 0);
    if (bwSurface == NULL) {
        fprintf(stderr, "Unable to create black and white surface! SDL_Error: %s\n", SDL_GetError());
        return NULL;
    }

    // Lock the surfaces to allow pixel manipulation
    if (SDL_LockSurface(bwSurface) != 0) {
        fprintf(stderr, "Unable to lock surface! SDL_Error: %s\n", SDL_GetError());
        SDL_FreeSurface(bwSurface);
        return NULL;
    }

    // Get the surface's pixel format
    SDL_PixelFormat* format = bwSurface->format;

    // Loop through each pixel in the grayscale surface
    for (int y = 0; y < bwSurface->h; y++) {
        for (int x = 0; x < bwSurface->w; x++) {
            Uint32 pixel = get_pixel(grayscaleSurface, x, y);
            Uint8 gray;
            SDL_GetRGB(pixel, format, &gray, &gray, &gray);

            // Set the pixel to black or white based on the dynamically calculated threshold
            Uint8 color = (gray > threshold) ? 255 : 0;
            set_pixel(bwSurface, x, y, SDL_MapRGB(format, color, color, color));
        }
    }

    // Unlock the surfaces
    SDL_UnlockSurface(bwSurface);

    return bwSurface;
}

SDL_Surface *rotate(SDL_Surface *surface,double degree)
{
  /* Takes a surface and a angle (DEGREES) as parameters
     and rotates the surface counter-clockwise. */

  //Lock the surface
  SDL_LockSurface(surface);

  int width = surface->w;
  int height = surface->h;

  //Create a copy of the surface
  SDL_Surface *copy = SDL_CreateRGBSurface(0,width,height,32,0,0,0,0);
  //new surface in SDL_PIXELFORMAT_RGB888 (RGB)
  SDL_Surface *new_surface = SDL_ConvertSurfaceFormat(surface, SDL_PIXELFORMAT_RGB888, 0);
  //Lock the surfaces (in case of doubt -> docu)
  SDL_LockSurface(copy);
  SDL_LockSurface(new_surface);

  //Get the pixels (works perfectly)
  Uint32* copy_pixels = copy->pixels;
  Uint32* new_pixels = new_surface->pixels;

  //Convert the angle in degree to angle in radian
  double angle = degree * (M_PI / 180.0);

  double center_x = (width/(double)2);
  double center_y = (height/(double)2);

  //Rotation of all pixels (one by one)
  for (int x = 0; x < width; x++)
  {
    for (int y = 0; y < height; y++)
    {
	  double rx = (x - center_x) * cos(angle) - (y - center_y) * sin(angle) + center_x;
	  double ry =  (x - center_x) * sin(angle) + (y - center_y) * cos(angle) + center_y;

	  if (0 <= rx && rx < new_surface->w && 0 <= ry && ry < new_surface->h)
        {
	      Uint8 r,g,b;
	      SDL_GetRGB(new_pixels[((int)ry)*(new_surface->w) + (int)rx], new_surface->format, &r, &g,&b);
	      copy_pixels[((int)y)*(new_surface->w) + (int)x] = SDL_MapRGB(new_surface->format, r,g,b);
        }
	  else
        copy_pixels[((int)y)*(new_surface->w) + (int)x] = SDL_MapRGB(new_surface->format, 0,0,0);
    }
}
  //Unlock the surfaces
  SDL_UnlockSurface(copy);
  SDL_UnlockSurface(surface);
  return copy;
}

double detectGrid(SDL_Surface* surface) {
    Uint32 threshold = 200;

    SDL_LockSurface(surface);

    int* accumulator = (int*)malloc(180 * surface->w * sizeof(int));

    // Initialize accumulator
    for (int i = 0; i < 180 * surface->w; i++) {
        accumulator[i] = 0;
    }

    for (int theta = 0; theta < 180; theta++) {
        for (int y = 0; y < surface->h; y++) {
            for (int x = 0; x < surface->w; x++) {
                if (get_pixel(surface, x, y) > threshold) {
                    int rho = x * cos(theta * M_PI / 180.0) + y * sin(theta * M_PI / 180.0);
                    accumulator[theta * surface->w + rho]++;
                }
            }
        }
    }

    SDL_UnlockSurface(surface);

    // Find the maximum in the accumulator
    int max = 0;
    int maxTheta = 0;
    int maxRho = 0;

    for (int theta = 0; theta < 180; theta++) {
        for (int rho = 0; rho < surface->w; rho++) {
            int votes = accumulator[theta * surface->w + rho];
            if (votes > max) {
                max = votes;
                maxTheta = theta;
                maxRho = rho;
            }
        }
    }
    /*
    // Draw the detected line on the original image
    for (int x = 0; x < surface->w; x++) {
        int y = (maxRho - x * cos(maxTheta * M_PI / 180.0)) / sin(maxTheta * M_PI / 180.0);
        if (y >= 0 && y < surface->h) {
            Uint8* pixel = (Uint8*)surface->pixels + y * surface->pitch + x * surface->format->BytesPerPixel;
            *(Uint32*)pixel = SDL_MapRGB(surface->format, 255, 0, 0);
        }
    }
    */

    // Free memory
    free(accumulator);

    // Calculate the angle of rotation
    double angle = maxTheta - 90.0; // Adjust the angle
    if (angle < 0) {
        angle += 180.0; // Ensure the angle is positive
    }

    return angle;
}

double magnitude(double gx, double gy)
{
    return sqrt(gx * gx + gy * gy);
}

double angle(double gx, double gy)
{
    return atan2(gy, gx);
}

Uint8 clip(int value)
{
    return (value < 0) ? 0 : (value > 255) ? 255 : (Uint8)value;
}

void canny_filter(SDL_Surface *surface, int blur_radius, double blur_sigma, int lower_threshold, int upper_threshold) {
    if (surface == NULL) {
        printf("Invalid surface.\n");
        return;
    }

    SDL_LockSurface(surface);

    // Apply Gaussian blur
    gaussian_blur(surface, blur_radius, blur_sigma);

    int width = surface->w;
    int height = surface->h;
    Uint32 *pixels = (Uint32 *)surface->pixels;

    // Gradient intensity calculation using Sobel operator
    double *mag = (double *)calloc(width * height, sizeof(double));
    double *ang = (double *)calloc(width * height, sizeof(double));

    for (int y = 1; y < height - 1; y++) {
        for (int x = 1; x < width - 1; x++) {
            Uint8 px[3][3][3];
            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    Uint32 pixel = pixels[(y + i) * width + (x + j)];
                    SDL_GetRGB(pixel, surface->format, &px[i + 1][j + 1][0], &px[i + 1][j + 1][1], &px[i + 1][j + 1][2]);
                }
            }

            int gx = (-1 * px[0][0][0] - 2 * px[1][0][0] - 1 * px[2][0][0]) +
                      (1 * px[0][2][0] + 2 * px[1][2][0] + 1 * px[2][2][0]);
            int gy = (-1 * px[0][0][0] - 2 * px[0][1][0] - 1 * px[0][2][0]) +
                      (1 * px[2][0][0] + 2 * px[2][1][0] + 1 * px[2][2][0]);

            mag[y * width + x] = magnitude(gx, gy);
            ang[y * width + x] = angle(gx, gy);
        }
    }

    // Non-maximum suppression
    for (int y = 1; y < height - 1; y++) {
        for (int x = 1; x < width - 1; x++) {
            double a = ang[y * width + x];
            double m = mag[y * width + x];
            double neighbour1, neighbour2;

                        if ((a > -22.5 && a <= 22.5) || (a > 157.5 || a <= -157.5)) {
                neighbour1 = mag[y * width + (x - 1)];
                neighbour2 = mag[y * width + (x + 1)];
            } else if ((a > 22.5 && a <= 67.5) || (a > -157.5 && a <= -112.5)) {
                neighbour1 = mag[(y - 1) * width + (x + 1)];
                neighbour2 = mag[(y + 1) * width + (x - 1)];
            } else if ((a > 67.5 && a <= 112.5) || (a > -112.5 && a <= -67.5)) {
                neighbour1 = mag[(y - 1) * width + x];
                neighbour2 = mag[(y + 1) * width + x];
            } else {
                neighbour1 = mag[(y - 1) * width + (x - 1)];
                neighbour2 = mag[(y + 1) * width + (x + 1)];
            }

            if (m > neighbour1 && m > neighbour2) {
                mag[y * width + x] = m;
            } else {
                mag[y * width + x] = 0;
            }
        }
    }

    // Double thresholding and edge tracking by hysteresis
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double m = mag[y * width + x];
            Uint8 value;
            if (m >= upper_threshold) {
                value = 255;
            } else if (m >= lower_threshold) {
                value = 127;
            } else {
                value = 0;
            }
            pixels[y * width + x] = SDL_MapRGB(surface->format, value, value, value);
        }
    }

    free(mag);
    free(ang);

    SDL_UnlockSurface(surface);
}

// Function to apply box blur to a pixel
Uint32 box_blur(SDL_Surface* surface, int x, int y, int size) {
    int total_r = 0, total_g = 0, total_b = 0, total_a = 0;
    int count = 0;

    SDL_PixelFormat* format = surface->format;

    for (int i = -size; i <= size; i++) {
        for (int j = -size; j <= size; j++) {
            int new_x = x + i;
            int new_y = y + j;

            if (new_x >= 0 && new_x < surface->w && new_y >= 0 && new_y < surface->h) {
                Uint32 pixel = ((Uint32*)surface->pixels)[new_y * surface->w + new_x];

                Uint8 r, g, b, a;
                SDL_GetRGBA(pixel, format, &r, &g, &b, &a);

                total_r += r;
                total_g += g;
                total_b += b;
                total_a += a;

                count++;
            }
        }
    }

    return SDL_MapRGBA(format, total_r / count, total_g / count, total_b / count, total_a / count);
}

// Function to apply box blur to an entire surface
SDL_Surface* reduce_noise(SDL_Surface* surface, int size)
{
    SDL_Surface* new_surface = SDL_ConvertSurface(surface, surface->format, 0);

    for (int y = 0; y < new_surface->h; y++) {
        for (int x = 0; x < new_surface->w; x++) {
            Uint32 new_pixel = box_blur(surface, x, y, size);
            ((Uint32*)new_surface->pixels)[y * new_surface->w + x] = new_pixel;
        }
    }

    return new_surface;
}


int pmain(int argc, char** argv)
{
    if (argc > 3)
        errx(EXIT_FAILURE, "Usage: image-file");

    // Initialise SDL2
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        printf("Error initializing SDL2: %s\n", SDL_GetError());
        return 1;
    }

    char *filepath = argv[1];
    printf("filepath = %s\n", filepath);
    printf("angle = %d\n", atoi(argv[2]));

    SDL_Surface *surface = IMG_Load(filepath);

    // Convert the surface to a new format (RGB888)
    surface = SDL_ConvertSurfaceFormat(surface, SDL_PIXELFORMAT_RGB888, 0);

    // Convert to grayscale then to black and white
    SDL_Surface* grayscaleImage = convertToGrayscale(surface);
    IMG_SavePNG(grayscaleImage, "grayscale.png");

    SDL_Surface* bwImage = convertToBlackAndWhite(grayscaleImage, 0.73);
    IMG_SavePNG(bwImage, "BnW.png");

    // Free surfaces and quit
    SDL_FreeSurface(bwImage);
    SDL_FreeSurface(grayscaleImage);
    SDL_FreeSurface(surface);
    SDL_Quit();

    return 0;
}