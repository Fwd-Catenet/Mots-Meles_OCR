#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdlib.h>
#include <stdio.h>
#include <err.h>
#include "../neural_network/neural_network.h"
#include "../solver/include/cell.h"
#include "../solver/include/utils.h"
#include "../solver/include/solver.h"

typedef struct {
    int x;
    int y;
} Pixel;

typedef struct {
    Pixel *pixels;
    int nbPixels;
    int top;
    int bottom;
    int left;
    int right;
} Letter;

void addpixel(Letter* lol, Pixel pixel){
    lol->pixels = realloc(lol->pixels, (lol->nbPixels + 1) * sizeof(Pixel));
	
    lol->pixels[lol->nbPixels] = pixel;
    lol->nbPixels+=1;
    lol->top = pixel.y < lol->top ? pixel.y : lol->top;
    lol->bottom = pixel.y > lol->bottom ? pixel.y : lol->bottom;
    lol->left = pixel.x < lol->left ? pixel.x : lol->left;
    lol->right = pixel.x > lol->right ? pixel.x : lol->right;
}

SDL_Surface* load_image(const char path[])
{
    // Creates a new surface from the image.
    SDL_Surface* surf = IMG_Load(path);

    // Check if there is an error with the surface.
    if (surf == NULL)
        errx(EXIT_FAILURE, "%s", SDL_GetError());

    // Returns the image created with the right format.
    return surf;
}

void process_grid(SDL_Surface* surface, Letter** letterlist_ptr, int* numberLetters_ptr){
	
	
    int width = surface->w;
	int height = surface->h;
    int *visited = (int *)calloc(width * height, sizeof(int));
	Uint32 *pixels = (Uint32 *)surface->pixels;
	int max_neighbors = width * height;
    int *neighbors = malloc(max_neighbors * sizeof(int));

	Letter* letterlist = NULL;
	int numberLetters = 0;

	
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
			int index = x + y *width;
			if(!visited[index]){
				Uint8 r, g, b;
				Uint32 pixel = pixels[index];
				SDL_GetRGB(pixel, surface->format, &r, &g, &b);
				if(r == 0 && g == 0 && b == 0){
					// create a new letter
					Letter lol = { NULL, 0, y, y, x, x };
					
					int nc = 0;
					neighbors[nc++] =  index;
					
					
					// check des neighbors en iteratif avec une stack
					while (nc > 0)
					{
						// pop first elt
                        int current = neighbors[--nc];
						
                        if (!visited[current]) {
                            int cx = current % width;
                            int cy = current / width;

                            Uint8 r2, g2, b2, a2;
                            Uint32 pixel2 = pixels[current];
                            SDL_GetRGBA(pixel2, surface->format, &r2, &g2, &b2, &a2);
							if(r2 == 0 && g2 == 0 && b2 == 0){
								addpixel(&lol, (Pixel){ cx, cy });
								visited[current] = 1;
								
								// check neighbours
								for (int k = -1; k <= 1; k++) {
									for (int l = -1; l <= 1; l++) {
										int newY = cy + k;
										int newX = cx + l;
										if (0 <= newY && newY < height && 0 <= newX && newX < width) {
											int neighborIndex = newX + newY * width;
											//post incrementation de nc et ajout de neighborIndex dans la stack
											neighbors[nc++] = neighborIndex;
										}
									}
								}
							}
						}
					}
					// thresholding 
					// first we eliminate big big letters & artefacts
					// then small letters, 
					// then flat ones
					if(lol.nbPixels < 800 && lol.nbPixels > 10 && (double)(lol.bottom - lol.top) / (double)(lol.right - lol.left) > 0.3 && (double)(lol.bottom - lol.top + lol.right - lol.left) > 10
					&& (double)lol.nbPixels/(double)((lol.bottom-lol.top)*(lol.right-lol.left))>0.2){
					letterlist = realloc(letterlist, (numberLetters + 1) * sizeof(Letter));
					letterlist[numberLetters++] = lol;
					}
				}
			}
		}
	}
	// freeeeeee
	free(visited);
    free(neighbors);
	
	*letterlist_ptr = letterlist;
    *numberLetters_ptr = numberLetters;
}

void shift(int *array, int index, int len){
    int i = index;
    while (i < len-1){
        int temp = array[i+1];
        array[i+1] = array[i];
        array[i] = temp;
        i++;
    }
}

 
Letter* isWord(SDL_Surface* surface, Letter* letterlist, int numberOfLetters, int* gridLetterListSize) {
    Letter* gridLetterList = NULL;
    int width = surface->w;
    int height = surface->h;

    int* x = calloc(width, sizeof(int));
    int* y = calloc(height, sizeof(int));

    for (int i = 0; i < numberOfLetters; i++) {
        Letter letter = letterlist[i];
        int cx = (letter.right + letter.left) / 2;
        int cy = (letter.top + letter.bottom) / 2;

		x[cx]+=1;
		y[cy]+=1;
        for (int j = -3; j < 4; j++) {
            if (cx + j >= 0 && cx + j < width) x[cx + j] += 1;
            if (cy + j >= 0 && cy + j < height) y[cy + j] += 1;
        }
    }

    for (int i = 0; i < numberOfLetters; i++) {
        Letter letter = letterlist[i];
        int cx = (letter.right + letter.left ) / 2;
        int cy = (letter.top + letter.bottom) / 2;

        if ((x[cx] > 1 &&  y[cy] > 3) && y[cy] < 80) {
            (*gridLetterListSize)++;
            gridLetterList = realloc(gridLetterList, *gridLetterListSize * sizeof(Letter));
            gridLetterList[*gridLetterListSize - 1] = letter;
        }
    }

    free(x);
    free(y);
	
    return gridLetterList;
}


//isLetter function, used to recognise the alignement of letters.
Letter* isLetter(SDL_Surface* surface, Letter* letterlist, int numberOfLetters, int* gridLetterListSize) {
    Letter* gridLetterList = NULL;
    int width = surface->w;
    int height = surface->h;

    int* x = calloc(width, sizeof(int));
    int* y = calloc(height, sizeof(int));

    for (int i = 0; i < numberOfLetters; i++) {
        Letter letter = letterlist[i];
        int cx = (letter.right + letter.left) / 2;
        int cy = (letter.top + letter.bottom) / 2;
		x[cx]+=1;
		y[cy]+=1;
        for (int j = -5; j < 5; j++) {
            if (cx + j >= 0 && cx + j < width) x[cx + j] += 1;
            if (cy + j >= 0 && cy + j < height) y[cy + j] += 1;
        }
    }

    for (int i = 0; i < numberOfLetters; i++) {
        Letter letter = letterlist[i];
        int cx = (letter.right + letter.left ) / 2;
        int cy = (letter.top + letter.bottom) / 2;

        if (x[cx] > 12 && y[cy] > 12) {
            (*gridLetterListSize)++;
            gridLetterList = realloc(gridLetterList, *gridLetterListSize * sizeof(Letter));
            gridLetterList[*gridLetterListSize - 1] = letter;
        }
    }

    free(x);
    free(y);
	
    int left = gridLetterList[0].left;
    int right = gridLetterList[0].right;
    int top = gridLetterList[0].top;
    int bottom = gridLetterList[0].bottom;

    for (int i = 0; i < *gridLetterListSize; i++) {
        Letter letter = gridLetterList[i];
        if (letter.top < top) top = letter.top;
        if (letter.bottom > bottom) bottom = letter.bottom;
        if (letter.left < left) left = letter.left;
        if (letter.right > right) right = letter.right;
    }

    for (int i = 0; i < numberOfLetters; i++) {
        Letter letter = letterlist[i];
		
        if (letter.bottom >= top && letter.top <= bottom && letter.right >= left && letter.left <= right) {
            int flag = 0;
            for (int j = 0; j < *gridLetterListSize; j++) {
                if (gridLetterList[j].pixels == letter.pixels) {
                    flag = 1;
                }
            }
			
            if (flag == 0) {
                (*gridLetterListSize)++;
                gridLetterList = realloc(gridLetterList, *gridLetterListSize * sizeof(Letter));
                gridLetterList[*gridLetterListSize-1] = letter;
            }
        }
    }
    return gridLetterList;
}



void highlight_grid_area(SDL_Surface *surface, Letter *gridLetters, int gridLetterListSize) {
    if (gridLetterListSize <= 0) return;

    int top = gridLetters[0].top;
    int bottom = gridLetters[0].bottom;
    int left = gridLetters[0].left;
    int right = gridLetters[0].right;

	
    for (int i = 1; i < gridLetterListSize; i++) {
        Letter letter = gridLetters[i];
        if (letter.top < top) top = letter.top;
        if (letter.bottom > bottom) bottom = letter.bottom;
        if (letter.left < left) left = letter.left;
        if (letter.right > right) right = letter.right;
    }

    Uint32 blue = SDL_MapRGB(surface->format, 0, 155, 155);
    int pitch = surface->pitch / sizeof(Uint32);

    for (int y = top; y <= bottom; y++) {
        for (int x = left; x <= right; x++) {
            ((Uint32*)surface->pixels)[y * pitch + x] = blue;
        }
    }
}


double average_min_distance(Letter* letterlist, int numberOfLetters, double *min_distances, double *average_distance) {

	for(int i = 0; i < numberOfLetters; i++){
		
	Letter letter1 = letterlist[i];
        double letter1_cx = (letter1.right + letter1.left)/2.0;
        double letter1_cy = (letter1.bottom + letter1.top)/2.0;
        double min = -1;
		for(int j = 0; j < numberOfLetters; j++){
            Letter letter2 = letterlist[j];
            double letter2_cx = (letter2.right + letter2.left)/2.0;
            double letter2_cy = (letter2.bottom + letter2.top)/2.0;
            double distance = pow(sqrt(((letter1_cy-letter2_cy)*(letter1_cy-letter2_cy)+(letter1_cx-letter2_cx)*(letter1_cx-letter2_cx))), 2);
            if ((min < 0 && j!=i) || (j!=i && distance < min)){
                min = distance;
            }
		}
		min_distances[i] = min;
		printf("%f\n", min);
		*average_distance += min;
	}
	
	*average_distance /= (double)numberOfLetters;
	printf("av: %f\n", *average_distance);

}

// no more used

//int average_size(Letter* letterlist, int numberLetters){
//    int average = 0;
//    for(int i = 0; i < numberLetters; i++){
//        average += fmax((letterlist[i].bottom - letterlist[i].top), (letterlist[i].right - letterlist[i].left));
//    }
//    return average / numberLetters;
//}

//int average_pixel_count(Letter* letterlist, int numberLetters){
//    int average = 0;
//    for(int i = 0; i < numberLetters; i++){
//        average += letterlist[i].nbPixels;
//    }
//    return average / numberLetters;
//}


void show_letter(SDL_Surface *surface, Letter letter, Uint32 color) {
    Pixel *pixels = letter.pixels;
    int pitch = surface->pitch / sizeof(Uint32);
    for (int i = 0; i < letter.nbPixels; i++) {
        Pixel pixel = pixels[i];
        ((Uint32*)surface->pixels)[pixel.y * pitch + pixel.x] = color;
    }
}


void save_letter(SDL_Surface *surface, Letter letter, const char *path, const char *filename) {
    // letter dimensions
    int width = letter.right - letter.left + 1;
    int height = letter.bottom - letter.top + 1;

    SDL_Surface *letter_surface = SDL_CreateRGBSurface(0, width, height, 32, 0, 0, 0, 0);

    Uint32 white = SDL_MapRGB(letter_surface->format, 255, 255, 255);
    SDL_FillRect(letter_surface, NULL, white);

    for (int i = 0; i < letter.nbPixels; i++) {
        Pixel pixel = letter.pixels[i];
        int dst_x = pixel.x - letter.left;
        int dst_y = pixel.y - letter.top;
        
        ((Uint32 *)letter_surface->pixels)[dst_y * (letter_surface->pitch / 4) + dst_x] = SDL_MapRGB(letter_surface->format, 0, 0, 0);
    }

    char filepath[512];
    snprintf(filepath, sizeof(filepath), "%s/%s", path, filename);

    IMG_SavePNG(letter_surface, filepath);
    SDL_FreeSurface(letter_surface);
}



Letter*** matrica_words(Letter* letterList, int letterListSize, int* rowCount, int** wordCountPtr, int*** letterCountMatrixPtr) {
    #define LINE_VERTICAL_THRESHOLD 30
    #define HORIZONTAL_THRESHOLD 80

    for (int a = 0; a < letterListSize - 1; a++) {
        for (int b = 0; b < letterListSize - a - 1; b++) {
            double A_cy = (letterList[b].top + letterList[b].bottom) / 2.0;
            double B_cy = (letterList[b+1].top + letterList[b+1].bottom) / 2.0;

            if (A_cy > B_cy) {
                Letter tmp = letterList[b];
                letterList[b] = letterList[b+1];
                letterList[b+1] = tmp;
            }
            else if (A_cy == B_cy) {
                double A_cx = (letterList[b].left + letterList[b].right) / 2.0;
                double B_cx = (letterList[b+1].left + letterList[b+1].right) / 2.0;
                if (A_cx > B_cx) {
                    Letter tmp = letterList[b];
                    letterList[b] = letterList[b+1];
                    letterList[b+1] = tmp;
                }
            }
        }
    }

    int* visited = calloc(letterListSize, sizeof(int));
    *rowCount = 0;
    *wordCountPtr = NULL;

    Letter** lines = NULL;
    int* lettersPerLine = NULL;

    for (int j = 0; j < letterListSize; j++) {
        if (!visited[j]) {
            double line_cy = (letterList[j].top + letterList[j].bottom) / 2.0;

            lines = realloc(lines, (*rowCount + 1)*sizeof(Letter*));
            lines[*rowCount] = NULL;
            lettersPerLine = realloc(lettersPerLine, (*rowCount + 1)*sizeof(int));

            int countInLine = 0;
            for (int i = 0; i < letterListSize; i++) {
                if (!visited[i]) {
                    Letter L = letterList[i];
                    double cy2 = (L.top + L.bottom)/2.0;
                    if (L.top <= line_cy && L.bottom >= line_cy) {
                        lines[*rowCount] = realloc(lines[*rowCount], (countInLine+1)*sizeof(Letter));
                        lines[*rowCount][countInLine] = L;
                        visited[i] = 1;
                        countInLine++;
                    }
                }
            }

            for (int a = 0; a < countInLine - 1; a++) {
                for (int b = 0; b < countInLine - a - 1; b++) {
                    double A_cx = (lines[*rowCount][b].left + lines[*rowCount][b].right)/2.0;
                    double B_cx = (lines[*rowCount][b+1].left + lines[*rowCount][b+1].right)/2.0;
                    if (A_cx > B_cx) {
                        Letter tmp = lines[*rowCount][b];
                        lines[*rowCount][b] = lines[*rowCount][b+1];
                        lines[*rowCount][b+1] = tmp;
                    }
                }
            }

            lettersPerLine[*rowCount] = countInLine;
            (*rowCount)++;
        }
    }

    free(visited);

    Letter*** wordsMatrix = NULL;
    int** letterCountMatrix = NULL;

    for (int r = 0; r < *rowCount; r++) {
        int wordCount = 0;
        Letter** rowWords = NULL;
        int* rowLetterCounts = NULL;

        int start = 0;
        int lineCount = lettersPerLine[r];

        for (int i = 1; i <= lineCount; i++) {
            int endOfLine = (i == lineCount);
            double gap = 0.0;
            if (!endOfLine) {
                double current_cx = (lines[r][i].left + lines[r][i].right)/2.0;
                double prev_cx = (lines[r][i-1].left + lines[r][i-1].right)/2.0;
                gap = current_cx - prev_cx;
            }

            if (endOfLine || gap > HORIZONTAL_THRESHOLD) {
                int wordLen = i - start;
                rowWords = realloc(rowWords, (wordCount+1)*sizeof(Letter*));
                rowWords[wordCount] = malloc(wordLen*sizeof(Letter));
                for (int k = 0; k < wordLen; k++)
                    rowWords[wordCount][k] = lines[r][start+k];

                rowLetterCounts = realloc(rowLetterCounts, (wordCount+1)*sizeof(int));
                rowLetterCounts[wordCount] = wordLen;

                wordCount++;
                start = i;
            }
        }

        wordsMatrix = realloc(wordsMatrix, (r+1)*sizeof(Letter**));
        wordsMatrix[r] = rowWords;

        *wordCountPtr = realloc(*wordCountPtr, (r+1)*sizeof(int));
        (*wordCountPtr)[r] = wordCount;

        letterCountMatrix = realloc(letterCountMatrix, (r+1)*sizeof(int*));
        letterCountMatrix[r] = rowLetterCounts;

        free(lines[r]);
    }

    free(lines);
    free(lettersPerLine);

    *letterCountMatrixPtr = letterCountMatrix;
    return wordsMatrix;
}




Letter** matrica(Letter* letterList, int letterListSize, int* rowCount, int** colCountPtr) {
    Letter** newlist = NULL;
    int* visited = calloc(letterListSize, sizeof(int));
    *rowCount = 0;
    *colCountPtr = NULL;

    for (int a = 0; a < letterListSize - 1; a++) {
        for (int b = 0; b < letterListSize - a - 1; b++) {
            double A_cy = (letterList[b].bottom + letterList[b].top) / 2.0;
            double B_cy = (letterList[b+1].bottom + letterList[b+1].top) / 2.0;

            if (A_cy > B_cy) {
                Letter tmp = letterList[b];
                letterList[b] = letterList[b+1];
                letterList[b+1] = tmp;
            }
            else if (A_cy == B_cy) {
                double A_cx = (letterList[b].right + letterList[b].left) / 2.0;
                double B_cx = (letterList[b+1].right + letterList[b+1].left) / 2.0;
                if (A_cx > B_cx) {
                    Letter tmp = letterList[b];
                    letterList[b] = letterList[b+1];
                    letterList[b+1] = tmp;
                }
            }
        }
    }

    for (int j = 0; j < letterListSize; j++) {
        if (!visited[j]) {
            double letter_cy = (letterList[j].bottom + letterList[j].top) / 2.0;

            newlist = realloc(newlist, (*rowCount + 1) * sizeof(Letter*));
            newlist[*rowCount] = NULL;

            *colCountPtr = realloc(*colCountPtr, (*rowCount + 1) * sizeof(int));

            int colNb = 0;
            for (int i = 0; i < letterListSize; i++) {
                if (!visited[i]) {
                    Letter letter2 = letterList[i];
                    double cy2 = (letter2.bottom + letter2.top) / 2.0;
                    if (letter2.top <= letter_cy && letter2.bottom >= letter_cy) {
                        newlist[*rowCount] = realloc(newlist[*rowCount], (colNb + 1) * sizeof(Letter));
                        newlist[*rowCount][colNb] = letter2;
                        visited[i] = 1;
                        colNb++;
                    }
                }
            }

            for (int a = 0; a < colNb - 1; a++) {
                for (int b = 0; b < colNb - a - 1; b++) {
                    double A_cx = (newlist[*rowCount][b].right + newlist[*rowCount][b].left) / 2.0;
                    double B_cx = (newlist[*rowCount][b+1].right + newlist[*rowCount][b+1].left) / 2.0;
                    if (A_cx > B_cx) {
                        Letter tmp = newlist[*rowCount][b];
                        newlist[*rowCount][b] = newlist[*rowCount][b+1];
                        newlist[*rowCount][b+1] = tmp;
                    }
                }
            }

            (*colCountPtr)[*rowCount] = colNb;
            (*rowCount)++;
        }
    }

    free(visited);
    return newlist;
}






int main_old(int argc, char *argv[]) {

    if (argc < 2) {
        printf("Not enough arguments. \n usage: ./main <img_path>}");
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_Surface *surface = load_image(argv[1]);

    Uint32 red = SDL_MapRGB(surface->format, 255, 0, 0);
    Uint32 blue = SDL_MapRGB(surface->format, 255, 255, 0);
    Uint32 green = SDL_MapRGB(surface->format, 0, 255, 0);



	// GRID PROCESSING //

    Letter* letterlist = NULL;
    int numberLetters = 0;
	
    process_grid(surface, &letterlist, &numberLetters);

    double* min_distances = calloc(numberLetters, sizeof(double));
    double average_distance = 0.0;

    average_min_distance(letterlist, numberLetters, min_distances, &average_distance);

    Letter* GridFilter1 = NULL;
    int GridCount1 = 0;


    for (int i = 0; i < numberLetters; i++) {
        if (min_distances[i] > average_distance) {
            GridFilter1 = realloc(GridFilter1, (GridCount1 + 1) * sizeof(Letter));
            GridFilter1[GridCount1++] = letterlist[i];
        }
    }
	
	
    SDL_Window *window = SDL_CreateWindow("Grid", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, surface->w, surface->h, 0);
    SDL_Surface *window_surface = SDL_GetWindowSurface(window);

	// COMPUTE THE GRID //
    int gridLetterListSize = 0;
    Letter* gridLetters = isLetter(surface, GridFilter1, GridCount1, &gridLetterListSize);
    highlight_grid_area(surface, gridLetters, gridLetterListSize);


    // LETTER SAVING //
	
    int rowCount = 0;
    int* colCount = NULL;
    Letter** matrix = matrica(gridLetters, gridLetterListSize, &rowCount, &colCount);
    
	for (int i = 0; i < rowCount; i++) {
		for (int j = 0; j < colCount[i]; j++) {
			show_letter(surface, matrix[i][j], red);
			char filename[256];
			snprintf(filename, sizeof(filename), "%02d%02d.png", i, j);

			save_letter(surface, matrix[i][j], "letters", filename);
		}
	}
	


    int wordslistsize = 0;
    Letter* nonGridLetters = NULL;
    int nonGridLetterCount = 0;


    for (int i = 0; i < numberLetters; i++) {
        int flag = 0;
        for (int j = 0; j < gridLetterListSize; j++) {
            if (letterlist[i].pixels == gridLetters[j].pixels) {
                flag = 1;
                break;
            }
        }
        
        if (!flag) {
            nonGridLetters = realloc(nonGridLetters, (nonGridLetterCount + 1) * sizeof(Letter));
            nonGridLetters[nonGridLetterCount++] = letterlist[i];
        }
    }

    // COMPUTE & HIGHLIGHT WORDS //
Letter* words = isWord(surface, nonGridLetters, nonGridLetterCount, &wordslistsize);

int rowCount2 = 0;
int* wordCount = NULL;
int** letterCountMatrix = NULL;

Letter*** wordsMatrix = matrica_words(words, wordslistsize, &rowCount2, &wordCount, &letterCountMatrix);

printf("WORD LIST SIZE : %i\n", wordslistsize);
int wordIndex = 0;
for (int i = 0; i < rowCount2; i++) {
    for (int j = 0; j < wordCount[i]; j++) {
        int letterCount = letterCountMatrix[i][j];


        for (int k = 0; k < letterCount; k++) {
            Letter L = wordsMatrix[i][j][k];
            show_letter(surface, L, red);
            

            char filename[256];
            snprintf(filename, sizeof(filename), "%02d%02d.png", wordIndex, k);

            save_letter(surface, L, "words", filename);
        }
        wordIndex++;
    }
}


    SDL_BlitSurface(surface, NULL, window_surface, NULL);
    SDL_UpdateWindowSurface(window);



    SDL_Event e;
    int quit = 0;
    while (!quit) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT)
                quit = 1;
        }
    }


    for (int i = 0; i < numberLetters; i++) {
        if (letterlist[i].pixels) {
            free(letterlist[i].pixels);
        }
    }
    free(letterlist);
    free(min_distances);
    free(nonGridLetters);
    free(words);

    SDL_FreeSurface(surface);
    SDL_Quit();

    return EXIT_SUCCESS;
}



static void putpixel(SDL_Surface *surface, int x, int y, Uint32 color) {
    if (x < 0 || y < 0 || x >= surface->w || y >= surface->h)
        return;
    Uint32 *pixels = (Uint32 *)surface->pixels;
    int pitch = surface->pitch / 4;
    pixels[y * pitch + x] = color;
}

static void draw_line(SDL_Surface *surface, int x1, int y1, int x2, int y2, Uint32 color) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);

    float Xinc = dx / (float) steps;
    float Yinc = dy / (float) steps;
    float X = x1;
    float Y = y1;

    for (int i = 0; i <= steps; i++) {
        putpixel(surface, (int)X, (int)Y, color);
        X += Xinc;
        Y += Yinc;
    }
}


int compute(int argc, char *argv[]) {
    printf("Computing image...");
    if (argc < 2) {
        printf("Not enough arguments.\nUsage: %s <img_path>\n", argv[0]);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init Error: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }
    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        fprintf(stderr, "IMG_Init Error: %s\n", IMG_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_Surface *surface = load_image(argv[1]);

    Letter* letterlist = NULL;
    int numberLetters = 0;
    process_grid(surface, &letterlist, &numberLetters);

    double* min_distances = calloc(numberLetters, sizeof(double));
    double average_distance = 0.0;
    average_min_distance(letterlist, numberLetters, min_distances, &average_distance);

    Letter* GridFilter1 = NULL;
    int GridCount1 = 0;
    for (int i = 0; i < numberLetters; i++) {
        if (min_distances[i] > average_distance) {
            Letter* tmp = realloc(GridFilter1, (GridCount1 + 1) * sizeof(Letter));
            if (!tmp) {
                fprintf(stderr, "Memory allocation error.\n");
                free(GridFilter1);
                goto cleanup;
            }
            GridFilter1 = tmp;
            GridFilter1[GridCount1++] = letterlist[i];
        }
    }

    int gridLetterListSize = 0;
    Letter* gridLetters = isLetter(surface, GridFilter1, GridCount1, &gridLetterListSize);

    highlight_grid_area(surface, gridLetters, gridLetterListSize);

    int rowCount = 0;
    int* colCount = NULL;
    Letter** matrix = matrica(gridLetters, gridLetterListSize, &rowCount, &colCount);

    Uint32 red = SDL_MapRGB(surface->format, 255, 0, 0);
    for (int i = 0; i < rowCount; i++) {
        for (int j = 0; j < colCount[i]; j++) {
            char filename[256];
            snprintf(filename, sizeof(filename), "%02d%02d.png", i, j);
            save_letter(surface, matrix[i][j], "letters", filename);

            show_letter(surface, matrix[i][j], red);
        }
    }

    int wordslistsize = 0;
    Letter* nonGridLetters = NULL;
    int nonGridLetterCount = 0;
    for (int i = 0; i < numberLetters; i++) {
        int flag = 0;
        for (int j = 0; j < gridLetterListSize; j++) {
            if (letterlist[i].pixels == gridLetters[j].pixels) {
                flag = 1;
                break;
            }
        }
        if (!flag) {
            Letter* tmp = realloc(nonGridLetters, (nonGridLetterCount + 1) * sizeof(Letter));
            if (!tmp) {
                fprintf(stderr, "Memory allocation error.\n");
                free(nonGridLetters);
                goto cleanup;
            }
            nonGridLetters = tmp;
            nonGridLetters[nonGridLetterCount++] = letterlist[i];
        }
    }

    Letter* words = isWord(surface, nonGridLetters, nonGridLetterCount, &wordslistsize);

    int rowCount2 = 0;
    int* wordCount = NULL;
    int** letterCountMatrix = NULL;
    Letter*** wordsMatrix = matrica_words(words, wordslistsize, &rowCount2, &wordCount, &letterCountMatrix);

    int wordIndex = 0;
    for (int i = 0; i < rowCount2; i++) {
        for (int j = 0; j < wordCount[i]; j++) {
            int lCount = letterCountMatrix[i][j];
            for (int k = 0; k < lCount; k++) {
                Letter L = wordsMatrix[i][j][k];
                char filename[256];
                snprintf(filename, sizeof(filename), "%02d%02d.png", wordIndex, k);
                save_letter(surface, L, "words", filename);
            }
            wordIndex++;
        }
    }

    if (load_weights("model_weights.bin") != 0) {
        printf("ERRRORRORORORORORORRR\n");
        init_weights();
    }

    FILE *lettersFile = fopen("letters.txt", "w");
    if (!lettersFile) {
        fprintf(stderr, "Could not open letters.txt for writing.\n");
    } else {
        for (int i = 0; i < rowCount; i++) {
            for (int j = 0; j < colCount[i]; j++) {
                char filename[256];
                snprintf(filename, sizeof(filename), "letters/%02d%02d.png", i, j);
                char c = predict_character_from_image(filename);
                fputc(c, lettersFile);
            }
            fputc('\n', lettersFile);
        }
        fclose(lettersFile);
    }

    FILE *wordsFile = fopen("words.txt", "w");
    if (!wordsFile) {
        fprintf(stderr, "Could not open words.txt for writing.\n");
    } else {
        wordIndex = 0;
        for (int i = 0; i < rowCount2; i++) {
            for (int j = 0; j < wordCount[i]; j++) {
                int lCount = letterCountMatrix[i][j];
                for (int k = 0; k < lCount; k++) {
                    char filename[256];
                    snprintf(filename, sizeof(filename), "words/%02d%02d.png", wordIndex, k);
                    char c = predict_character_from_image(filename);
                    fputc(c, wordsFile);
                }
                fputc('\n', wordsFile);
                wordIndex++;
            }
        }
        fclose(wordsFile);
    }

FILE* wordsInput = fopen("words.txt", "r");
if (wordsInput) {
    char wordLine[256];

    while (fgets(wordLine, sizeof(wordLine), wordsInput)) {
        wordLine[strcspn(wordLine, "\n")] = '\0';
        if (strlen(wordLine) == 0) continue;

        int* res = solver(wordLine, "letters.txt");
        if (res[0] != -1) {
            int start_x = res[0];
            int start_y = res[1];
            int end_x = res[2];
            int end_y = res[3];

            if (start_y >= 0 && start_y < rowCount && start_x >= 0 && start_x < colCount[start_y]
                && end_y >= 0 && end_y < rowCount && end_x >= 0 && end_x < colCount[end_y]) {

                Letter startLetter = matrix[start_y][start_x];
                Letter endLetter = matrix[end_y][end_x];

                int start_cx = (startLetter.left + startLetter.right) / 2;
                int start_cy = (startLetter.top + startLetter.bottom) / 2;
                int end_cx = (endLetter.left + endLetter.right) / 2;
                int end_cy = (endLetter.top + endLetter.bottom) / 2;

                Uint8 rr = 0;
                Uint8 gg = 0;
                Uint8 bb = 0;

                Uint32 color = SDL_MapRGB(surface->format, rr, gg, bb);
                draw_line(surface, start_cx, start_cy, end_cx, end_cy, color);
            }
        }
        free(res);
    }
    fclose(wordsInput);
}


    IMG_SavePNG(surface, "solved.png");

cleanup:
    for (int i = 0; i < numberLetters; i++) {
        if (letterlist[i].pixels)
            free(letterlist[i].pixels);
    }
    free(letterlist);
    free(min_distances);
    free(nonGridLetters);
    free(words);

    SDL_FreeSurface(surface);
    IMG_Quit();
    SDL_Quit();

    return EXIT_SUCCESS;
}