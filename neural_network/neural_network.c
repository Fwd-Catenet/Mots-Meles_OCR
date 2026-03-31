#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <dirent.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "neural_network.h"


const char *TRAIN_DIR = "train";


float W1[HIDDEN_SIZE * INPUT_SIZE];
float b1[HIDDEN_SIZE];

float W2[OUTPUT_SIZE * HIDDEN_SIZE];
float b2[OUTPUT_SIZE];


float sigmoid(float x) {
    return 1.0f / (1.0f + expf(-x));
}

float sigmoid_derivative(float x) {
    return x * (1.0f - x);
}

void softmax(float *input, int size, float *output) {
    float max = input[0];
    for (int i = 1; i < size; i++)
        if (input[i] > max) max = input[i];
    float sum = 0.0f;
    for (int i = 0; i < size; i++) {
        output[i] = expf(input[i] - max);
        sum += output[i];
    }
    for (int i = 0; i < size; i++) {
        output[i] /= sum;
    }
}


int letter_to_label(char letter) {
    if (letter >= 'A' && letter <= 'Z') {
        return letter - 'A';
    }
    return -1;
}

char label_to_letter(int label) {
    return 'A' + label;
}


SDL_Surface* resize_surface(SDL_Surface *src, int new_w, int new_h) {
    SDL_Surface *dst = SDL_CreateRGBSurface(
        0, new_w, new_h, 32,
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
        0xFF000000,
        0x00FF0000,
        0x0000FF00,
        0x000000FF
#else
        0x000000FF,
        0x0000FF00,
        0x00FF0000,
        0xFF000000
#endif
    );
    if (!dst) {
        fprintf(stderr, "Could not create resized surface: %s\n", SDL_GetError());
        return NULL;
    }

    SDL_Rect dst_rect = {0, 0, new_w, new_h};
    if (SDL_BlitScaled(src, NULL, dst, &dst_rect) != 0) {
        fprintf(stderr, "BlitScaled error: %s\n", SDL_GetError());
        SDL_FreeSurface(dst);
        return NULL;
    }
    return dst;
}

int load_image_as_input(const char *filename, float *input) {
    SDL_Surface *image = IMG_Load(filename);
    if (!image) {
        fprintf(stderr, "Could not load image %s: %s\n", filename, IMG_GetError());
        return -1;
    }


    SDL_Surface *resized = resize_surface(image, IMAGE_WIDTH, IMAGE_HEIGHT);
    SDL_FreeSurface(image);
    if (!resized) return -1;

    SDL_PixelFormat *fmt = resized->format;
    Uint8 *pixels = (Uint8 *)resized->pixels;
    int pitch = resized->pitch;

    for (int y = 0; y < IMAGE_HEIGHT; y++) {
        for (int x = 0; x < IMAGE_WIDTH; x++) {
            Uint8 r,g,b;
            Uint8 *p = pixels + y * pitch + x * fmt->BytesPerPixel;
            Uint32 pixel_val;

            if (fmt->BytesPerPixel == 1) {
                Uint8 c = p[0];
                SDL_GetRGB(c, fmt, &r, &g, &b);
            } else if (fmt->BytesPerPixel == 3) {
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
                r = p[0];
                g = p[1];
                b = p[2];
#else
                r = p[0];
                g = p[1];
                b = p[2];
#endif
            } else if (fmt->BytesPerPixel == 4) {
                pixel_val = *(Uint32 *)p;
                SDL_GetRGB(pixel_val, fmt, &r, &g, &b);
            } else {
                fprintf(stderr, "Unsupported image format in %s.\n", filename);
                SDL_FreeSurface(resized);
                return -1;
            }

            float avg = (r+g+b)/3.0f;
            float val = (avg < 128) ? 1.0f : 0.0f;
            input[y * IMAGE_WIDTH + x] = val;
        }
    }

    SDL_FreeSurface(resized);
    return 0;
}


int load_dataset(Dataset *dataset) {
    dataset->samples = NULL;
    dataset->count = 0;

    DIR *d = opendir(TRAIN_DIR);
    if (!d) {
        fprintf(stderr, "Could not open train directory.\n");
        return -1;
    }

    struct dirent *dir;
    Sample *all_samples = NULL;
    int total = 0;

    while ((dir = readdir(d)) != NULL) {
        if (dir->d_type == DT_DIR) {
            char *dirname = dir->d_name;
            if (dirname[0] == '.' ) continue; 
            if (strlen(dirname) == 1 && dirname[0] >= 'A' && dirname[0] <= 'Z') {
                int lbl = letter_to_label(dirname[0]);
                char path[512];
                snprintf(path, sizeof(path), "%s/%s", TRAIN_DIR, dirname);

                DIR *d2 = opendir(path);
                if (!d2) continue;
                struct dirent *dir2;
                while ((dir2 = readdir(d2)) != NULL) {
                    if (dir2->d_type != DT_REG) continue;
                    char *fname = dir2->d_name;
                    int len = (int)strlen(fname);
                    if (len > 4 && strcmp(fname+len-4, ".png") == 0) {
                        char fullpath[1024];
                        snprintf(fullpath, sizeof(fullpath), "%s/%s", path, fname);
                        float input[INPUT_SIZE];
                        if (load_image_as_input(fullpath, input) == 0) {
                            all_samples = realloc(all_samples, (total+1)*sizeof(Sample));
                            memcpy(all_samples[total].input, input, sizeof(input));
                            all_samples[total].label = lbl;
                            total++;
                        }
                    }
                }
                closedir(d2);
            }
        }
    }
    closedir(d);

    dataset->samples = all_samples;
    dataset->count = total;
    if (total == 0) {
        fprintf(stderr, "No training samples found.\n");
        return -1;
    }
    printf("Loaded %d training samples.\n", total);
    return 0;
}


void forward_pass(float *input, float *hidden, float *output) {
    for (int i = 0; i < HIDDEN_SIZE; i++) {
        float sum = b1[i];
        for (int j = 0; j < INPUT_SIZE; j++) {
            sum += W1[i * INPUT_SIZE + j] * input[j];
        }
        hidden[i] = sigmoid(sum);
    }

    float out_raw[OUTPUT_SIZE];
    for (int i = 0; i < OUTPUT_SIZE; i++) {
        float sum = b2[i];
        for (int j = 0; j < HIDDEN_SIZE; j++) {
            sum += W2[i * HIDDEN_SIZE + j] * hidden[j];
        }
        out_raw[i] = sum;
    }
    softmax(out_raw, OUTPUT_SIZE, output);
}

float train_one_sample(float *input, int label) {
    float hidden[HIDDEN_SIZE];
    float output[OUTPUT_SIZE];

    forward_pass(input, hidden, output);

    float target[OUTPUT_SIZE] = {0};
    target[label] = 1.0f;


    float output_error[OUTPUT_SIZE];
    for (int i = 0; i < OUTPUT_SIZE; i++) {
        output_error[i] = output[i] - target[i];
    }


    float hidden_error[HIDDEN_SIZE];
    for (int i = 0; i < HIDDEN_SIZE; i++) {
        float error = 0.0f;
        for (int j = 0; j < OUTPUT_SIZE; j++) {
            error += output_error[j] * W2[j * HIDDEN_SIZE + i];
        }
        hidden_error[i] = error * (hidden[i]*(1.0f - hidden[i]));
    }


    for (int i = 0; i < OUTPUT_SIZE; i++) {
        for (int j = 0; j < HIDDEN_SIZE; j++) {
            W2[i * HIDDEN_SIZE + j] -= LEARNING_RATE * output_error[i] * hidden[j];
        }
        b2[i] -= LEARNING_RATE * output_error[i];
    }


    for (int i = 0; i < HIDDEN_SIZE; i++) {
        for (int j = 0; j < INPUT_SIZE; j++) {
            W1[i * INPUT_SIZE + j] -= LEARNING_RATE * hidden_error[i] * input[j];
        }
        b1[i] -= LEARNING_RATE * hidden_error[i];
    }


    float loss = -logf(output[label] + 1e-8f);
    return loss;
}

int predict_label(float *input) {
    float hidden[HIDDEN_SIZE];
    float output[OUTPUT_SIZE];

    forward_pass(input, hidden, output);

    int max_index = 0;
    float max_val = output[0];
    for (int i = 1; i < OUTPUT_SIZE; i++) {
        if (output[i] > max_val) {
            max_val = output[i];
            max_index = i;
        }
    }
    return max_index;
}


void init_weights() {
    for (int i = 0; i < HIDDEN_SIZE * INPUT_SIZE; i++) {
        W1[i] = ((float)rand()/RAND_MAX)*0.2f - 0.1f;
    }
    for (int i = 0; i < HIDDEN_SIZE; i++) {
        b1[i] = 0.0f;
    }
    for (int i = 0; i < OUTPUT_SIZE * HIDDEN_SIZE; i++) {
        W2[i] = ((float)rand()/RAND_MAX)*0.2f - 0.1f;
    }
    for (int i = 0; i < OUTPUT_SIZE; i++) {
        b2[i] = 0.0f;
    }
}

int save_weights(const char *filename) {
    FILE *f = fopen(filename, "wb");
    if (!f) return -1;
    fwrite(W1, sizeof(W1), 1, f);
    fwrite(b1, sizeof(b1), 1, f);
    fwrite(W2, sizeof(W2), 1, f);
    fwrite(b2, sizeof(b2), 1, f);
    fclose(f);
    return 0;
}

int load_weights(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) return -1;
    if (fread(W1, sizeof(W1), 1, f) != 1) {fclose(f);return -1;}
    if (fread(b1, sizeof(b1), 1, f) != 1) {fclose(f);return -1;}
    if (fread(W2, sizeof(W2), 1, f) != 1) {fclose(f);return -1;}
    if (fread(b2, sizeof(b2), 1, f) != 1) {fclose(f);return -1;}
    fclose(f);
    return 0;
}

char predict_character_from_image(const char *image_path) {
    float input[INPUT_SIZE];
    if (load_image_as_input(image_path, input) != 0) {
        fprintf(stderr, "Could not load image for prediction: %s\n", image_path);
        return '?'; // return a placeholder character to indicate failure
    }

    int pred = predict_label(input);
    return label_to_letter(pred);
}

int zmain(int argc, char *argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL init error: %s\n", SDL_GetError());
        return 1;
    }

    int imgFlags = IMG_INIT_PNG;
    if ((IMG_Init(imgFlags) & imgFlags) != imgFlags) {
        fprintf(stderr, "SDL_image init error: %s\n", IMG_GetError());
        SDL_Quit();
        return 1;
    }

    if (argc == 2) {
        if (load_weights("model_weights.bin") != 0) {
            fprintf(stderr, "Could not load model_weights.bin. Train first!\n");
            IMG_Quit();
            SDL_Quit();
            return 1;
        }
        float input[INPUT_SIZE];
        if (load_image_as_input(argv[1], input) != 0) {
            fprintf(stderr, "Could not load test image.\n");
            IMG_Quit();
            SDL_Quit();
            return 1;
        }
        int pred = predict_label(input);
        printf("Predicted letter: %c\n", label_to_letter(pred));
        IMG_Quit();
        SDL_Quit();
        return 0;
    }

    init_weights();
    Dataset dataset;
    if (load_dataset(&dataset) != 0) {
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    for (int epoch = 1; epoch <= EPOCHS; epoch++) {
        for (int i = 0; i < dataset.count; i++) {
            int r = rand() % dataset.count;
            Sample tmp = dataset.samples[i];
            dataset.samples[i] = dataset.samples[r];
            dataset.samples[r] = tmp;
        }

        float total_loss = 0.0f;
        for (int i = 0; i < dataset.count; i++) {
            float loss = train_one_sample(dataset.samples[i].input, dataset.samples[i].label);
            total_loss += loss;
        }

        printf("Epoch %d/%d - Avg Loss: %.4f\n", epoch, EPOCHS, total_loss / dataset.count);
    }

    if (save_weights("model_weights.bin") != 0) {
        fprintf(stderr, "Could not save model weights.\n");
    } else {
        printf("Model weights saved to model_weights.bin\n");
    }

    free(dataset.samples);
    IMG_Quit();
    SDL_Quit();
    return 0;
}
