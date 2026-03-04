/**
 * @file model_private.h
 * @brief SDL Model Helper Functions.
 * @details This file contains internal helper functions and structures for the
 * SDL model implementation. These are not part of the public API.
 * @copyright University of Bordeaux. All rights reserved, 2024.
 **/

#ifndef MODEL_PRIVATE_H
#define MODEL_PRIVATE_H

#include <SDL.h>
#include <SDL_ttf.h>
#include "model.h"

/* Button dimensions scale with window size */
#define MIN_BUTTON_WIDTH     80
#define MIN_BUTTON_HEIGHT    30
#define MIN_BUTTON_MARGIN    6
#define BUTTON_WIDTH_FACTOR  0.15  // percentage of window width
#define BUTTON_HEIGHT_FACTOR 0.06  // percentage of window height
#define MIN(a, b)            ((a) < (b) ? (a) : (b))
#define MAX(a, b)            ((a) > (b) ? (a) : (b))

/* Utility macros */
#define DEGREES_TO_RADIANS(deg)      ((deg) * M_PI / 180.0)
#define IS_WITHIN_BOUNDS(x, y, rect) ((x) >= (rect).x && (x) <= (rect).x + (rect).w && (y) >= (rect).y && (y) <= (rect).y + (rect).h)

/* Window dimensions */
#define DEFAULT_WINDOW_WIDTH  600
#define DEFAULT_WINDOW_HEIGHT 600

/**
 * @brief Computes positions for the 5 fixed-size buttons below the grid.
 * @param win The SDL window.
 * @param env Pointer to the environment.
 * @param buttons Array of 5 Button structures (output).
 */
void getButtons(SDL_Window *win, Env *env, Button buttons[5]);

/**
 * @brief Renders a single button.
 * @param win The SDL window.
 * @param ren The SDL renderer.
 * @param font The font to use for the label.
 * @param btn The Button to render.
 * @param isHovered Whether the button is currently being hovered over.
 */
void renderButton(SDL_Window *win, SDL_Renderer *ren, TTF_Font *font, Button btn, bool isHovered);

/**
 * @brief Displays the help pop-up window.
 * @param parent The parent SDL window.
 * @param parentRen The parent SDL renderer.
 * @param env Pointer to the environment.
 */
void showHelp(SDL_Window *parent, SDL_Renderer *parentRen, Env *env);

/**
 * @brief Updates the grid dimensions based on the current window size.
 * @param env Pointer to the environment.
 * @param win The SDL window.
 */
void updateGridDimensions(Env *env, SDL_Window *win);

/**
 * @brief Displays the "Shame..." overlay for 2 seconds while blocking input.
 * @param win The SDL window.
 * @param ren The SDL renderer.
 * @param env Pointer to the environment.
 */
void showShameOverlay(SDL_Window *win, SDL_Renderer *ren, Env *env);

/**
 * @brief Animates the rotation of a piece.
 * @param win The SDL window.
 * @param ren The SDL renderer.
 * @param env Pointer to the environment.
 * @param row Row of the piece to animate.
 * @param col Column of the piece to animate.
 * @param clockwise Direction of rotation (true for clockwise, false for counter-clockwise).
 */
void animateRotation(SDL_Window *win, SDL_Renderer *ren, Env *env, uint row, uint col, bool clockwise);

#endif  // MODEL_PRIVATE_H
