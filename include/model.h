/**
 * @file model.h
 * @brief SDL Model Interface.
 * @details This file provides the public interface for the SDL model
 * implementation of the game.
 * @copyright University of Bordeaux. All rights reserved, 2024.
 **/

#ifndef MODEL_H
#define MODEL_H

#include <SDL.h>
#include <stdbool.h>
#include "game.h"

/**
 * @brief The Environment structure for the SDL model.
 */
typedef struct Env_t Env;

#ifdef DEBUG
#define DEBUG_LOG(fmt, ...) fprintf(stderr, "[DEBUG] " fmt "\n", ##__VA_ARGS__)
#else
#define DEBUG_LOG(fmt, ...)
#endif

#define ERROR_LOG(fmt, ...) fprintf(stderr, "[ERROR] %s:%d: " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__)

#ifdef __ANDROID__
#define PRINT(STR, ...)              \
    do {                             \
        SDL_Log(STR, ##__VA_ARGS__); \
    } while (0)
#define ERROR(STR, ...)              \
    do {                             \
        SDL_Log(STR, ##__VA_ARGS__); \
        exit(EXIT_FAILURE);          \
    } while (0)
#else
#define PRINT(STR, ...)             \
    do {                            \
        printf(STR, ##__VA_ARGS__); \
    } while (0)
#define ERROR(STR, ...)                      \
    do {                                     \
        fprintf(stderr, STR, ##__VA_ARGS__); \
        exit(EXIT_FAILURE);                  \
    } while (0)
#endif

#define APP_NAME      "NET GAME"
#define SCREEN_WIDTH  600
#define SCREEN_HEIGHT 600
#define DELAY         100

/**
 * @brief Initializes the SDL model.
 * @param win The SDL window.
 * @param ren The SDL renderer.
 * @param argc Number of command-line arguments.
 * @param argv Command-line arguments.
 * @return A pointer to the initialized environment.
 */
Env *init(SDL_Window *win, SDL_Renderer *ren, int argc, char *argv[]);

/**
 * @brief Renders the current state of the model.
 * @param win The SDL window.
 * @param ren The SDL renderer.
 * @param env Pointer to the environment.
 */
void render(SDL_Window *win, SDL_Renderer *ren, Env *env);

/**
 * @brief Processes input events.
 * @param win The SDL window.
 * @param ren The SDL renderer.
 * @param env Pointer to the environment.
 * @param e Pointer to the SDL event.
 * @return true if the application should quit, false otherwise.
 */
bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e);

/**
 * @brief Cleans up and releases all resources used by the model.
 * @param win The SDL window.
 * @param ren The SDL renderer.
 * @param env Pointer to the environment.
 */
void clean(SDL_Window *win, SDL_Renderer *ren, Env *env);

#endif  // MODEL_H
