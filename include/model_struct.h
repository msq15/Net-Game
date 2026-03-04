/**
 * @file model_struct.h
 * @brief Model Structure.
 * @details Structures for the SDL model and its components.
 * @copyright University of Bordeaux. All rights reserved, 2024.
 **/

#ifndef __MODEL_STRUCT_H__
#define __MODEL_STRUCT_H__

#include <SDL.h>
#include <SDL_ttf.h>
#include <time.h>
#include "game.h"

/* Animation Configuration */
#define ANIMATION_FPS         30
#define ANIMATION_DURATION_MS 100
#define HOVER_ALPHA           150
#define NORMAL_ALPHA          30

/* UI Colors */
#define COLOR_BUTTON_BG   {255, 20, 20}
#define COLOR_BUTTON_TEXT {255, 0, 0}
#define COLOR_GRID_GLOW   {67, 251, 255}

/**
 * @brief Structure that stores the SDL model environment.
 */
struct Env_t {
    game g;                           /**< The game state */
    SDL_Texture *textures[NB_SHAPES]; /**< Textures for each piece shape */
    SDL_Texture *background;          /**< Background texture */
    TTF_Font *font;                   /**< Font for rendering text */
    int cell_width;                   /**< Computed cell width in pixels */
    int cell_height;                  /**< Computed cell height in pixels */
    int grid_x;                       /**< X offset to center the grid */
    int grid_y;                       /**< Y offset to center the grid */
                                      /**  */
    time_t startTime;                 /**< Time when current game started */
    bool timerRunning;                /**< Whether the timer is active */
    time_t elapsedTime;               /**< Time taken to solve the game (if won) */
                                      /**  */
    int hover_row;                    /**< Row of currently hovered cell (-1 if none) */
    int hover_col;                    /**< Column of currently hovered cell (-1 if none) */
    int hover_btn;                    /**< Index of currently hovered button (-1 if none) */
};

typedef struct Env_t Env;

/**
 * @brief Structure for a clickable button.
 */
typedef struct {
    SDL_Rect rect;     /**< Button area */
    const char *label; /**< Button label text */
} Button;

#endif  // __MODEL_STRUCT_H__
