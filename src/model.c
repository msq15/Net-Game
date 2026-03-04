// model.c

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"
#include "game_private.h"
#include "model.h"
#include "model_struct.h"
#include "model_private.h"

/* **************************************************************** */
/* Initialization Function: Sets up the game and loads assets */

Env *init(SDL_Window *win, SDL_Renderer *ren, int argc, char *argv[]) {
    // Initialize random seed
    srand(time(NULL));

    Env *env = malloc(sizeof(struct Env_t));
    if (!env) {
        ERROR("Failed to allocate environment memory\n");
    }

    // if a filename is provided, try to load the game from file
    if (argc > 1 && access(argv[1], R_OK) == 0) {
        env->g = game_load(argv[1]);
    } else {
        if (argc > 1) {
            fprintf(stderr, "Warning: Could not read game file '%s'. Using default game.\n", argv[1]);
        }
        env->g = game_default();
    }

    if (!env->g) {
        ERROR("Failed to create the default game\n");
    }
    // Reset timer for new game.
    env->startTime = time(NULL);
    env->timerRunning = true;

    // get grid dimensions
    uint nb_rows = game_nb_rows(env->g);
    uint nb_cols = game_nb_cols(env->g);

    // we will define the grid area size as a fraction (80%) of the window size
    const double grid_factor = 0.8;
    int grid_area_width = (int)(SCREEN_WIDTH * grid_factor);
    int grid_area_height = (int)(SCREEN_HEIGHT * grid_factor);

    // To maintain square cells, we choose the smaller of the two divided by the number of cells.
    env->cell_width = grid_area_width / nb_cols;
    env->cell_height = grid_area_height / nb_rows;
    int cell_size = (env->cell_width < env->cell_height) ? env->cell_width : env->cell_height;
    env->cell_width = env->cell_height = cell_size;

    // Compute actual grid width and height based on cell size
    int grid_width = nb_cols * env->cell_width;
    int grid_height = nb_rows * env->cell_height;

    // Center the grid in the window
    env->grid_x = (SCREEN_WIDTH - grid_width) / 2;
    env->grid_y = (SCREEN_HEIGHT - grid_height) / 2;

    // Load textures for each game shape with proper cleanup on failure
    const char *texture_files[NB_SHAPES] = {
        "res/empty.png", "res/endpoint.png", "res/segment.png", "res/corner.png", "res/tee.png", "res/cross.png"};

    for (int i = 0; i < NB_SHAPES; i++) {
        env->textures[i] = IMG_LoadTexture(ren, texture_files[i]);
        if (!env->textures[i]) {
            fprintf(stderr, "Failed to load texture %s: %s\n", texture_files[i], SDL_GetError());
            // Cleanup previously loaded textures
            for (int j = 0; j < i; j++) {
                SDL_DestroyTexture(env->textures[j]);
            }
            TTF_CloseFont(env->font);
            game_delete(env->g);
            free(env);
            ERROR("Failed to load textures\n");
        }
    }

    // Load the background texture
    env->background = IMG_LoadTexture(ren, "res/background.png");
    if (!env->background) {
        fprintf(stderr, "Failed to load background texture: %s\n", SDL_GetError());
    }

    // Initialize the font
    env->font = TTF_OpenFont("res/font.ttf", 24);
    if (!env->font) {
        ERROR("TTF_OpenFont: %s\n", TTF_GetError());
    }
    env->hover_row = -1;
    env->hover_col = -1;
    env->hover_btn = -1;
    return env;
}

/* **************************************************************** */
/* Render Function: Draws the background and the current state of the game onto the window */

void render(SDL_Window *win, SDL_Renderer *ren, Env *env) {
    // update grid size when resize
    updateGridDimensions(env, win);

    int winWidth, winHeight;
    SDL_GetWindowSize(win, &winWidth, &winHeight);
    // we first render the background, while maintaining aspect ratio, to fill the entire window
    if (env->background) {
        // Get original background texture dimensions
        int bgWidth, bgHeight;
        SDL_QueryTexture(env->background, NULL, NULL, &bgWidth, &bgHeight);

        // Calculate scaling and positioning to maintain aspect ratio
        float scaleX = (float)winWidth / bgWidth;
        float scaleY = (float)winHeight / bgHeight;

        // Choose the larger scale to ensure full window coverage
        float scale = fmaxf(scaleX, scaleY);

        // Calculate new dimensions
        int scaledWidth = (int)(bgWidth * scale);
        int scaledHeight = (int)(bgHeight * scale);

        // Calculate positioning to center the scaled background
        int offsetX = (winWidth - scaledWidth) / 2;
        int offsetY = (winHeight - scaledHeight) / 2;

        SDL_Rect bgRect = {offsetX, offsetY, scaledWidth, scaledHeight};
        SDL_RenderCopy(ren, env->background, NULL, &bgRect);
    } else {
        // Fallback case where we fill with a solid color if background texture is not available.
        SDL_SetRenderDrawColor(ren, 50, 50, 50, 255);
        SDL_RenderFillRect(ren, NULL);
    }

    // Render info bar at the top
    if (env->font) {
        // Calculate adaptive font size based on window width
        int infoFontSize = MIN(24, winWidth / 25);  // max 24, scales down with window
        TTF_Font *infoFont = TTF_OpenFont("res/font.ttf", infoFontSize);
        if (!infoFont)
            infoFont = env->font;  // fallback to default font

        SDL_Color textColor = {255, 215, 0, 255};  // Gold text

        // Left: Grid dimensions and wrapping
        char infoText[100];
        snprintf(infoText,
                 sizeof(infoText),
                 "%ux%u and %s",
                 game_nb_cols(env->g),
                 game_nb_rows(env->g),
                 game_is_wrapping(env->g) ? "wrapping" : "no wrapping");
        SDL_Surface *infoSurface = TTF_RenderText_Solid(infoFont, infoText, textColor);
        if (infoSurface) {
            SDL_Texture *infoTexture = SDL_CreateTextureFromSurface(ren, infoSurface);
            SDL_Rect infoRect;
            infoRect.w = infoSurface->w;
            infoRect.h = infoSurface->h;
            infoRect.x = 10;  // fixed left margin
            infoRect.y = 10;
            SDL_RenderCopy(ren, infoTexture, NULL, &infoRect);
            SDL_FreeSurface(infoSurface);
            SDL_DestroyTexture(infoTexture);
        }

        // Right: Timer
        // Update timer display with second precision
        char timerText[50];
        time_t currentTime = time(NULL);
        int seconds = env->timerRunning ? (int)(currentTime - env->startTime) : (int)env->elapsedTime;

        snprintf(timerText, sizeof(timerText), "Time: %ds", seconds);
        SDL_Surface *timerSurface = TTF_RenderText_Solid(infoFont, timerText, textColor);
        if (timerSurface) {
            SDL_Texture *timerTexture = SDL_CreateTextureFromSurface(ren, timerSurface);
            SDL_Rect timerRect;
            timerRect.w = timerSurface->w;
            timerRect.h = timerSurface->h;
            timerRect.x = winWidth - timerRect.w - 10;
            timerRect.y = 10;
            SDL_RenderCopy(ren, timerTexture, NULL, &timerRect);
            SDL_FreeSurface(timerSurface);
            SDL_DestroyTexture(timerTexture);
        }

        if (infoFont != env->font) {
            TTF_CloseFont(infoFont);
        }
    }

    // render grid cells
    uint nb_rows = game_nb_rows(env->g);
    uint nb_cols = game_nb_cols(env->g);

    // Now render the grid cells on top of the background
    for (uint i = 0; i < nb_rows; i++) {
        for (uint j = 0; j < nb_cols; j++) {
            shape s = game_get_piece_shape(env->g, i, j);
            direction d = game_get_piece_orientation(env->g, i, j);

            // Define destination rectangle for drawing with grid offsets applied
            SDL_Rect dest;
            dest.x = env->grid_x + j * env->cell_width;
            dest.y = env->grid_y + i * env->cell_height;
            dest.w = env->cell_width;
            dest.h = env->cell_height;

            // If this cell is being hovered, draw highlight first
            if (i == env->hover_row && j == env->hover_col && !game_won(env->g) && s != EMPTY) {
                SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(ren, 255, 255, 255, 120);
                SDL_RenderFillRect(ren, &dest);
            }

            // Calculate rotation angle based on orientation
            double angle = 0.0;
            switch (d) {
            case NORTH:
                angle = 0.0;
                break;
            case EAST:
                angle = 90.0;
                break;
            case SOUTH:
                angle = 180.0;
                break;
            case WEST:
                angle = 270.0;
                break;
            default:
                angle = 0.0;
                break;
            }
            // render each shape texture
            SDL_Texture *tex = env->textures[s];
            if (tex) {
                SDL_RenderCopyEx(ren, tex, NULL, &dest, angle, NULL, SDL_FLIP_NONE);
            } else {
                SDL_SetRenderDrawColor(ren, 150, 150, 150, 255);
                SDL_RenderFillRect(ren, &dest);
            }
            if (s != EMPTY) {
                // Draw a glowing inline border
                // First draw the outer glow (larger, more transparent)
                SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(ren, 67, 251, 255, 60);  // Cyan with low alpha
                SDL_Rect glowRect = {dest.x + 2, dest.y + 2, dest.w - 4, dest.h - 4};
                SDL_RenderDrawRect(ren, &glowRect);

                // Then draw the inner border (smaller, more opaque)
                SDL_SetRenderDrawColor(ren, 67, 251, 255, 255);  // Cyan with full alpha
                SDL_Rect borderRect = {dest.x + 4, dest.y + 4, dest.w - 8, dest.h - 8};
                SDL_RenderDrawRect(ren, &borderRect);
                // Inner bg color
                SDL_SetRenderDrawColor(ren, 67, 251, 255, 25);
                SDL_Rect innerFillRect = {dest.x + 4, dest.y + 4, dest.w - 8, dest.h - 8};
                SDL_RenderFillRect(ren, &innerFillRect);
            }
        }
    }
    // Render buttons below the grid
    Button buttons[5];
    getButtons(win, env, buttons);
    for (int i = 0; i < 5; i++) {
        renderButton(win, ren, env->font, buttons[i], i == env->hover_btn);
    }
    // If the game is won, render a congratulations message and time taken
    if (game_won(env->g)) {
        if (env->timerRunning) {
            env->elapsedTime = time(NULL) - env->startTime;
            env->timerRunning = false;
        }

        // Calculate adaptive font sizes based on window width
        int titleFontSize = winWidth / 20;       // scales with window width
        int timeFontSize = titleFontSize * 0.7;  // slightly smaller than title

        TTF_Font *bigFont = TTF_OpenFont("res/font.ttf", titleFontSize);
        TTF_Font *timeFont = TTF_OpenFont("res/font.ttf", timeFontSize);

        if (bigFont && timeFont) {
            SDL_Color textColor = {255, 255, 255, 255};  // White text

            // Render "Congratulations!"
            SDL_Surface *textSurface = TTF_RenderText_Solid(bigFont, "Congratulations!", textColor);
            if (textSurface) {
                SDL_Texture *textTexture = SDL_CreateTextureFromSurface(ren, textSurface);
                SDL_Rect textRect;
                textRect.w = textSurface->w;
                textRect.h = textSurface->h;
                textRect.x = (winWidth - textRect.w) / 2;
                textRect.y = (winHeight - textRect.h) / 2;

                // Draw green background with padding
                SDL_SetRenderDrawColor(ren, 0, 200, 0, 200);
                SDL_Rect bgRect = {textRect.x - 20, textRect.y - 10, textRect.w + 40, textRect.h + 20};
                SDL_RenderFillRect(ren, &bgRect);
                SDL_RenderCopy(ren, textTexture, NULL, &textRect);
                SDL_FreeSurface(textSurface);
                SDL_DestroyTexture(textTexture);
            }

            // Render time taken (now in seconds)
            char timeTaken[50];
            snprintf(timeTaken, sizeof(timeTaken), "Time: %lds", env->elapsedTime);
            SDL_Surface *timeSurface = TTF_RenderText_Solid(timeFont, timeTaken, textColor);
            if (timeSurface) {
                SDL_Texture *timeTexture = SDL_CreateTextureFromSurface(ren, timeSurface);
                SDL_Rect timeRect;
                timeRect.w = timeSurface->w;
                timeRect.h = timeSurface->h;
                timeRect.x = (winWidth - timeRect.w) / 2;
                timeRect.y = (winHeight - timeRect.h) / 2 + titleFontSize + 10;

                // Draw green background with padding
                SDL_SetRenderDrawColor(ren, 0, 200, 0, 200);
                SDL_Rect timeBgRect = {timeRect.x - 15, timeRect.y - 8, timeRect.w + 30, timeRect.h + 16};
                SDL_RenderFillRect(ren, &timeBgRect);
                SDL_RenderCopy(ren, timeTexture, NULL, &timeRect);
                SDL_FreeSurface(timeSurface);
                SDL_DestroyTexture(timeTexture);
            }

            TTF_CloseFont(bigFont);
            TTF_CloseFont(timeFont);
        }
    }
}

/* **************************************************************** */
/* Process Function: Handles input events (e.g., mouse clicks) */

bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
    if (e->type == SDL_QUIT) {
        return true;
    }
    // Handle key press events
    if (e->type == SDL_KEYDOWN) {
        switch (e->key.keysym.sym) {
        case SDLK_h:
            // Show help pop-up when "h" is pressed
            showHelp(win, ren, env);
            break;
        case SDLK_n:
            game_delete(env->g);
            uint nb_rows = rand() % (MAX_NB_ROWS - MIN_NB_ROWS + 1) + MIN_NB_ROWS;
            uint nb_cols = rand() % (MAX_NB_COLS - MIN_NB_COLS + 1) + MIN_NB_COLS;
            bool wrapping = rand() % 2;
            uint nb_empty = rand() % ((nb_rows * nb_cols) / 4 + 1);  // maximum quarter of the grid is empty (for now)
            uint nb_extra = 0;                                       // no extra edges (for now)
            env->g = game_random(nb_rows, nb_cols, wrapping, nb_empty, nb_extra);
            game_shuffle_orientation(env->g);
            // reset timer for new game
            env->startTime = time(NULL);
            env->timerRunning = true;
            break;
        case SDLK_s:
            // Solve the game
            game_solve(env->g);
            break;
        case SDLK_z:
            // Undo move
            game_undo(env->g);
            break;
        case SDLK_y:
            // Redo move
            game_redo(env->g);
            break;
        case SDLK_q:
            if (game_won(env->g)) {
                // if the game is won, pressing "q" will immediately quit the game
                return true;
            }
            // if the game is not won, pressing "q" will show the "Shame..." overlay then quit
            showShameOverlay(win, ren, env);
            return true;
        case SDLK_r:
            game_shuffle_orientation(env->g);
            break;
        default:
            break;
        }
    }
    if (e->type == SDL_MOUSEBUTTONDOWN) {
        int x = e->button.x;
        int y = e->button.y;
        // check if click falls into any button
        Button buttons[5];
        getButtons(win, env, buttons);
        for (int i = 0; i < 5; i++) {
            if (x >= buttons[i].rect.x && x <= buttons[i].rect.x + buttons[i].rect.w && y >= buttons[i].rect.y &&
                y <= buttons[i].rect.y + buttons[i].rect.h) {
                switch (i) {
                case 0: {  // New game
                    game_delete(env->g);
                    uint nb_rows = rand() % (MAX_NB_ROWS - MIN_NB_ROWS + 1) + MIN_NB_ROWS;
                    uint nb_cols = rand() % (MAX_NB_COLS - MIN_NB_COLS + 1) + MIN_NB_COLS;
                    bool wrapping = rand() % 2;
                    uint nb_empty = rand() % ((nb_rows * nb_cols) / 4 + 1);
                    uint nb_extra = 0;
                    env->g = game_random(nb_rows, nb_cols, wrapping, nb_empty, nb_extra);
                    game_shuffle_orientation(env->g);
                    env->startTime = time(NULL);
                    env->timerRunning = true;
                    break;
                }
                case 1:  // Shuffle
                    game_shuffle_orientation(env->g);
                    break;
                case 2:  // Undo
                    game_undo(env->g);
                    break;
                case 3:  // Redo
                    game_redo(env->g);
                    break;
                case 4:  // Help
                    showHelp(win, ren, env);
                    break;
                }
                return false;  // Consume event if a button was clicked
            }
        }
        // left click on a grid cell: clockwise rotation
        if (e->button.button == SDL_BUTTON_LEFT) {
            int x = e->button.x;
            int y = e->button.y;
            if (x >= env->grid_x && y >= env->grid_y) {
                uint col = (x - env->grid_x) / env->cell_width;
                uint row = (y - env->grid_y) / env->cell_height;
                uint nb_rows = game_nb_rows(env->g);
                uint nb_cols = game_nb_cols(env->g);
                if (row < nb_rows && col < nb_cols) {
                    animateRotation(win, ren, env, row, col, true);
                    game_play_move(env->g, row, col, 1);
                }
            }
        }
        // right click on a grid cell: counter-clockwise rotation
        else if (e->button.button == SDL_BUTTON_RIGHT) {
            int x = e->button.x;
            int y = e->button.y;
            if (x >= env->grid_x && y >= env->grid_y) {
                uint col = (x - env->grid_x) / env->cell_width;
                uint row = (y - env->grid_y) / env->cell_height;
                uint nb_rows = game_nb_rows(env->g);
                uint nb_cols = game_nb_cols(env->g);
                if (row < nb_rows && col < nb_cols) {
                    animateRotation(win, ren, env, row, col, false);
                    game_play_move(env->g, row, col, -1);
                }
            }
        }
    }
    if (e->type == SDL_MOUSEMOTION) {
        int x = e->motion.x;
        int y = e->motion.y;

        // Check for button hover
        Button buttons[5];
        getButtons(win, env, buttons);
        env->hover_btn = -1;  // Reset hover state
        for (int i = 0; i < 5; i++) {
            if (x >= buttons[i].rect.x && x <= buttons[i].rect.x + buttons[i].rect.w && y >= buttons[i].rect.y &&
                y <= buttons[i].rect.y + buttons[i].rect.h) {
                env->hover_btn = i;
                break;
            }
        }

        // Check for grid cell hover
        env->hover_row = -1;  // Reset hover state
        env->hover_col = -1;
        if (x >= env->grid_x && y >= env->grid_y) {
            uint col = (x - env->grid_x) / env->cell_width;
            uint row = (y - env->grid_y) / env->cell_height;
            uint nb_rows = game_nb_rows(env->g);
            uint nb_cols = game_nb_cols(env->g);
            if (row < nb_rows && col < nb_cols) {
                env->hover_row = row;
                env->hover_col = col;
            }
        }
    }

    return false;
}

/* **************************************************************** */
/* Clean Function: Releases all resources before exiting */

void clean(SDL_Window *win, SDL_Renderer *ren, Env *env) {
    // Destroy all loaded textures.
    for (int i = 0; i < NB_SHAPES; i++) {
        if (env->textures[i]) {
            SDL_DestroyTexture(env->textures[i]);
        }
    }
    if (env->background) {
        SDL_DestroyTexture(env->background);
    }
    // Close the font.
    if (env->font) {
        TTF_CloseFont(env->font);
    }
    // Delete the game state.
    game_delete(env->g);
    free(env);
}