// model_private.c

#include <stdio.h>
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"
#include "model.h"
#include "model_struct.h"
#include "model_private.h"

/* **************************************************************** */
/* Helper function: Compute positions for buttons below the grid.
   Since buttons are fixed size, we center them horizontally. */
void getButtons(SDL_Window *win, Env *env, Button buttons[5]) {
    int winWidth, winHeight;
    SDL_GetWindowSize(win, &winWidth, &winHeight);

    // Calculate adaptive button dimensions
    int buttonWidth = MAX(MIN_BUTTON_WIDTH, winWidth * BUTTON_WIDTH_FACTOR);
    int buttonHeight = MAX(MIN_BUTTON_HEIGHT, winHeight * BUTTON_HEIGHT_FACTOR);
    int buttonMargin = MAX(MIN_BUTTON_MARGIN, buttonWidth * 0.08);

    uint nb_rows = game_nb_rows(env->g);
    int gridHeight = nb_rows * env->cell_height;
    int gridBottom = env->grid_y + gridHeight;
    int buttonAreaY = gridBottom + buttonMargin;

    // Calculate total width needed
    int totalWidth = 5 * buttonWidth + 6 * buttonMargin;

    // If total width exceeds window width, recalculate button width
    if (totalWidth > winWidth) {
        buttonWidth = (winWidth - 6 * buttonMargin) / 5;
        buttonHeight = buttonWidth * 0.35;  // maintain aspect ratio
    }

    int startX = (winWidth - (5 * buttonWidth + 4 * buttonMargin)) / 2;

    // Position the buttons
    for (int i = 0; i < 5; i++) {
        buttons[i].rect.x = startX + i * (buttonWidth + buttonMargin);
        buttons[i].rect.y = buttonAreaY;
        buttons[i].rect.w = buttonWidth;
        buttons[i].rect.h = buttonHeight;
    }

    // Set button labels
    buttons[0].label = "New";
    buttons[1].label = "Shuffle";
    buttons[2].label = "Undo";
    buttons[3].label = "Redo";
    buttons[4].label = "Help";
}

/* **************************************************************** */
/* Helper function: Render a single button */
void renderButton(SDL_Window *win, SDL_Renderer *ren, TTF_Font *font, Button btn, bool isHovered) {
    static TTF_Font *cachedFont = NULL;
    static int cachedFontSize = 0;

    // Get window size to calculate appropriate font size
    int winWidth, winHeight;
    SDL_GetWindowSize(win, &winWidth, &winHeight);

    // Calculate adaptive font size based on button size and window width
    int fontSize = MIN(20, winWidth / 30);  // max 20, scales down with window

    // Only create new font if size changed
    if (!cachedFont || cachedFontSize != fontSize) {
        if (cachedFont) {
            TTF_CloseFont(cachedFont);
        }
        cachedFont = TTF_OpenFont("res/font.ttf", fontSize);
        cachedFontSize = fontSize;
    }

    TTF_Font *btnFont = cachedFont ? cachedFont : font;

    // Draw button background with hover effect
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 255, 20, 20, isHovered ? 150 : 30);
    SDL_RenderFillRect(ren, &btn.rect);

    // Draw button outline (red)
    SDL_SetRenderDrawColor(ren, 255, 0, 0, 255);
    SDL_RenderDrawRect(ren, &btn.rect);

    // Use adaptive font size for button labels
    SDL_Color textColor = {255, 0, 0, 255};  // red text
    SDL_Surface *textSurface = TTF_RenderText_Blended(btnFont, btn.label, textColor);
    if (textSurface) {
        SDL_Texture *textTexture = SDL_CreateTextureFromSurface(ren, textSurface);
        if (textTexture) {
            SDL_Rect textRect;
            textRect.w = MIN(textSurface->w, btn.rect.w - 10);  // ensure text fits button
            textRect.h = MIN(textSurface->h, btn.rect.h - 6);
            textRect.x = btn.rect.x + (btn.rect.w - textRect.w) / 2;
            textRect.y = btn.rect.y + (btn.rect.h - textRect.h) / 2;
            SDL_RenderCopy(ren, textTexture, NULL, &textRect);
            SDL_DestroyTexture(textTexture);
        }
        SDL_FreeSurface(textSurface);
    }
}

/* **************************************************************** */
/* Helper function: Show Help Pop-up Window */
void showHelp(SDL_Window *parent, SDL_Renderer *parentRen, Env *env) {
    // window dimensions
    const int helpWidth = 500;
    const int helpHeight = 450;

    // create new window
    SDL_Window *helpWin = SDL_CreateWindow(
        "Game Controls", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, helpWidth, helpHeight, SDL_WINDOW_SHOWN | SDL_WINDOW_BORDERLESS);
    if (!helpWin) {
        fprintf(stderr, "SDL_CreateWindow (Help): %s\n", SDL_GetError());
        return;
    }

    // create renderer for the window
    SDL_Renderer *helpRen = SDL_CreateRenderer(helpWin, -1, SDL_RENDERER_ACCELERATED);
    if (!helpRen) {
        fprintf(stderr, "SDL_CreateRenderer (Help): %s\n", SDL_GetError());
        SDL_DestroyWindow(helpWin);
        return;
    }

    // help text
    const char *helpText = "Game controls:\n\n"
                           "Mouse:\n"
                           " - Left click:  Rotate piece clockwise\n"
                           " - Right click: Rotate piece counter-clockwise\n\n"
                           "Keyboard:\n"
                           " - [N]: New random game\n"
                           " - [R]: Reset (shuffle) game\n"
                           " - [S]: Solve game\n"
                           " - [Z]: Undo move\n"
                           " - [Y]: Redo move\n"
                           " - [H]: Show/Hide help\n"
                           " - [Q]: Quit game (shamefully)\n\n"
                           "Click anywhere to close this window";

    // Styling
    SDL_SetRenderDrawColor(helpRen, 83, 83, 83, 200);  // Light semi-transparent background
    SDL_Rect backgroundRect = {0, 0, helpWidth, helpHeight};
    SDL_RenderFillRect(helpRen, &backgroundRect);

    // Text rendering with multiple lines and small font
    TTF_Font *smallFont = TTF_OpenFont("res/font.ttf", 19);
    if (!smallFont) {
        fprintf(stderr, "Failed to load small font: %s\n", TTF_GetError());
        SDL_DestroyRenderer(helpRen);
        SDL_DestroyWindow(helpWin);
        return;
    }

    SDL_Color textColor = {255, 255, 255, 255};  // White
    SDL_Surface *textSurface = TTF_RenderText_Blended_Wrapped(smallFont,
                                                              helpText,
                                                              textColor,
                                                              helpWidth - 40  // Provide some padding
    );

    if (!textSurface) {
        fprintf(stderr, "Failed to render text surface: %s\n", TTF_GetError());
        TTF_CloseFont(smallFont);
        SDL_DestroyRenderer(helpRen);
        SDL_DestroyWindow(helpWin);
        return;
    }

    SDL_Texture *textTexture = SDL_CreateTextureFromSurface(helpRen, textSurface);
    if (!textTexture) {
        fprintf(stderr, "Failed to create text texture: %s\n", SDL_GetError());
        SDL_FreeSurface(textSurface);
        TTF_CloseFont(smallFont);
        SDL_DestroyRenderer(helpRen);
        SDL_DestroyWindow(helpWin);
        return;
    }

    SDL_Rect textRect;
    textRect.w = textSurface->w;
    textRect.h = textSurface->h;
    textRect.x = (helpWidth - textRect.w) / 2;
    textRect.y = (helpHeight - textRect.h) / 2;

    SDL_FreeSurface(textSurface);

    // Main event loop
    bool quitHelp = false;
    SDL_Event he;
    while (!quitHelp) {
        // Clear the window
        SDL_RenderClear(helpRen);

        // Draw the text
        SDL_RenderCopy(helpRen, textTexture, NULL, &textRect);
        SDL_RenderPresent(helpRen);

        // Handle events
        while (SDL_PollEvent(&he)) {
            if (he.type == SDL_QUIT || (he.type == SDL_KEYDOWN && he.key.keysym.sym == SDLK_h) || (he.type == SDL_MOUSEBUTTONDOWN) ||
                (he.type == SDL_KEYDOWN && he.key.keysym.sym == SDLK_ESCAPE)) {
                quitHelp = true;
                break;
            }
        }
        SDL_Delay(10);
    }

    // Cleanup
    SDL_DestroyTexture(textTexture);
    TTF_CloseFont(smallFont);
    SDL_DestroyRenderer(helpRen);
    SDL_DestroyWindow(helpWin);
}

/* **************************************************************** */
/* Helper: Updates grid dimensions dynamically (on window resize) */
void updateGridDimensions(Env *env, SDL_Window *win) {
    int winWidth, winHeight;
    SDL_GetWindowSize(win, &winWidth, &winHeight);

    // calculate grid area size is a fraction (80%) of the window size
    const double grid_factor = 0.8;
    int grid_area_width = (int)(winWidth * grid_factor);
    int grid_area_height = (int)(winHeight * grid_factor);

    uint nb_rows = game_nb_rows(env->g);
    uint nb_cols = game_nb_cols(env->g);

    // calculate cell size based on grid area and number of cells
    int cell_width = grid_area_width / nb_cols;
    int cell_height = grid_area_height / nb_rows;
    int cell_size = (cell_width < cell_height) ? cell_width : cell_height;
    env->cell_width = env->cell_height = cell_size;

    // calculate actual grid width and height based on cell size
    int grid_width = nb_cols * env->cell_width;
    int grid_height = nb_rows * env->cell_height;

    // center the grid in the window
    env->grid_x = (winWidth - grid_width) / 2;
    env->grid_y = (winHeight - grid_height) / 2;
}

/* **************************************************************** */
/* Helper: shows red "shame" message when user quits */
void showShameOverlay(SDL_Window *win, SDL_Renderer *ren, Env *env) {
    int winWidth, winHeight;
    SDL_GetWindowSize(win, &winWidth, &winHeight);

    // Calculate adaptive font size based on window width
    int fontSize = winWidth / 20;  // scales with window width
    TTF_Font *bigFont = TTF_OpenFont("res/font.ttf", fontSize);

    if (bigFont) {
        SDL_Color textColor = {255, 255, 255, 255};  // White text
        SDL_Surface *shameSurface = TTF_RenderText_Solid(bigFont, "Shame...", textColor);
        if (shameSurface) {
            SDL_Texture *shameTexture = SDL_CreateTextureFromSurface(ren, shameSurface);
            SDL_Rect shameRect;
            shameRect.w = shameSurface->w;
            shameRect.h = shameSurface->h;
            shameRect.x = (winWidth - shameRect.w) / 2;
            shameRect.y = (winHeight - shameRect.h) / 2;
            SDL_FreeSurface(shameSurface);

            // Enable blending mode once
            SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

            // Draw red background with padding (semi-transparent)
            SDL_SetRenderDrawColor(ren, 200, 0, 0, 200);
            SDL_Rect bgRect = {shameRect.x - 20, shameRect.y - 10, shameRect.w + 40, shameRect.h + 20};
            SDL_RenderFillRect(ren, &bgRect);

            // Draw the text on top
            SDL_RenderCopy(ren, shameTexture, NULL, &shameRect);
            SDL_RenderPresent(ren);

            // Keep the overlay for 2 seconds
            SDL_Delay(2000);

            SDL_DestroyTexture(shameTexture);
        }
        TTF_CloseFont(bigFont);
    }
}

/* Helper: Animates piece rotation */
void animateRotation(SDL_Window *win, SDL_Renderer *ren, Env *env, uint row, uint col, bool clockwise) {
    shape s = game_get_piece_shape(env->g, row, col);
    if (s == EMPTY)
        return;  // don't animate empty cells

    SDL_Texture *tex = env->textures[s];
    SDL_Rect dest;
    dest.x = env->grid_x + col * env->cell_width;
    dest.y = env->grid_y + row * env->cell_height;
    dest.w = env->cell_width;
    dest.h = env->cell_height;

    // Save the current piece orientation
    direction original_dir = game_get_piece_orientation(env->g, row, col);

    // Calculate initial angle based on original orientation
    double initialAngle = original_dir * 90.0;  // NORTH=0, EAST=90, SOUTH=180, WEST=270

    // Determine rotation parameters
    double rotationAmount = clockwise ? 90.0 : -90.0;

    // Create a background snapshot texture
    int winWidth, winHeight;
    SDL_GetWindowSize(win, &winWidth, &winHeight);
    SDL_Texture *backgroundTex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, winWidth, winHeight);
    if (!backgroundTex) {
        ERROR_LOG("Failed to create background texture: %s", SDL_GetError());
        return;
    }

    // Temporarily hide the piece we're animating
    shape original_shape = s;
    game_set_piece_shape(env->g, row, col, EMPTY);

    // Capture the background without the piece
    SDL_SetRenderTarget(ren, backgroundTex);
    SDL_SetTextureBlendMode(backgroundTex, SDL_BLENDMODE_BLEND);
    SDL_RenderClear(ren);
    render(win, ren, env);
    SDL_SetRenderTarget(ren, NULL);

    // Restore the piece
    game_set_piece_shape(env->g, row, col, original_shape);

    // Define the glow outline colors once
    SDL_Color glowColor = {67, 251, 255, 60};  // COLOR_GRID_GLOW with transparency
    SDL_Color borderColor = {67, 251, 255, 255};
    SDL_Color fillColor = {67, 251, 255, 25};

    // Pre-calculate the glow rects
    SDL_Rect glowRect = {dest.x - 2, dest.y - 2, dest.w + 4, dest.h + 4};
    SDL_Rect borderRect = {dest.x, dest.y, dest.w, dest.h};
    SDL_Rect innerFillRect = {dest.x + 2, dest.y + 2, dest.w - 4, dest.h - 4};

    // Animation timing
    const Uint32 animationDuration = 150;  // milliseconds
    Uint32 startTime = SDL_GetTicks();
    Uint32 endTime = startTime + animationDuration;

    // Set blend mode once
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    // Animation loop
    bool animationDone = false;
    while (!animationDone) {
        // Calculate progress (0.0 to 1.0)
        Uint32 currentTime = SDL_GetTicks();
        if (currentTime >= endTime) {
            currentTime = endTime;
            animationDone = true;
        }

        float progress = (float)(currentTime - startTime) / animationDuration;

        // Check for events to allow animation interruption
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_KEYDOWN || e.type == SDL_MOUSEBUTTONDOWN) {
                animationDone = true;
                break;
            }
        }

        // Apply smooth easing (ease-in-out)
        float smoothProgress = progress < 0.5f ? 2.0f * progress * progress : 1.0f - pow(-2.0f * progress + 2.0f, 2) / 2.0f;

        double currentAngle = initialAngle + rotationAmount * smoothProgress;

        // Render frame
        SDL_RenderCopy(ren, backgroundTex, NULL, NULL);  // Draw the background

        // Draw the glowing effects
        SDL_SetRenderDrawColor(ren, glowColor.r, glowColor.g, glowColor.b, glowColor.a);
        SDL_RenderDrawRect(ren, &glowRect);

        SDL_SetRenderDrawColor(ren, borderColor.r, borderColor.g, borderColor.b, borderColor.a);
        SDL_RenderDrawRect(ren, &borderRect);

        SDL_SetRenderDrawColor(ren, fillColor.r, fillColor.g, fillColor.b, fillColor.a);
        SDL_RenderFillRect(ren, &innerFillRect);

        // Draw the rotating piece
        SDL_RenderCopyEx(ren, tex, NULL, &dest, currentAngle, NULL, SDL_FLIP_NONE);

        // Present the frame
        SDL_RenderPresent(ren);

        // If we're not on the last frame, add a small delay to avoid 100% CPU usage
        if (!animationDone) {
            SDL_Delay(5);
        }
    }

    // Cleanup
    SDL_DestroyTexture(backgroundTex);

    // Final render with the updated piece orientation
    render(win, ren, env);
}