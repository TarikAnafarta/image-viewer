#define _CRT_SECURE_NO_WARNINGS
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <SDL.h>

void skip_comments(FILE* fp) {
    int c;

    while ((c = fgetc(fp)) != EOF) {

        if (isspace(c))
            continue;

        if (c == '#') {
            fscanf(fp, "%*[^\n]");
            fgetc(fp);
            continue;
        }

        ungetc(c, fp);
        return;
    }
}

void read_ppm_header(FILE* fp, char* specifier, int* width, int* height, int* maxval) {

    // Read first line (specifier P3 or P6)
    fscanf(fp, "%2s", specifier);

    // Skip comments
    skip_comments(fp);

    // Skip whitespace / comments before dimensions
    skip_comments(fp);

    // Read width and height
    fscanf(fp, "%d %d", width, height);

    // Skip whitespace / comments before maxval
    skip_comments(fp);

    // Read max value (ignore)
    fscanf(fp, "%d", maxval);

    // Read the single whitespace/newline before binary data
    fgetc(fp);
}

void render_ppm_to_window(FILE* fp, int width, int height) {

    SDL_Window* pwindow = SDL_CreateWindow("Image Viewer", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, 0);
    SDL_Surface* psurface = SDL_GetWindowSurface(pwindow);

    SDL_Rect pixel = { 0, 0, 1, 1 };

    Uint32 color = 0;

    // Image is encoded top to bottom
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++) {
            Uint8 r = fgetc(fp);
            Uint8 g = fgetc(fp);
            Uint8 b = fgetc(fp);
            color = SDL_MapRGB(psurface->format, r, g, b);
            pixel.x = x;
            pixel.y = y;
            SDL_FillRect(psurface, &pixel, color);
        }

    SDL_UpdateWindowSurface(pwindow);
}

int main(int argc, char* argv[]) {

    FILE* fp = fopen("image.ppm", "rb");
    if (fp==NULL) {
        printf("Could not open file");
        return -1;
    }

    char specifier[3];
    int width, height, maxval;

    read_ppm_header(fp, specifier, &width, &height, &maxval);
    
    render_ppm_to_window(fp, width, height);

    int app_running = 1;
    while (app_running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                app_running = 0;
            }
        }
        SDL_Delay(100);
    }

    return 0;
}