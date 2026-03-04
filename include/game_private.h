/**
 * @file game_private.h
 * @brief Private Game Helper Functions.
 * @details Functions for internal game operations that aren't part of the public API.
 * @copyright University of Bordeaux. All rights reserved, 2024.
 **/

#ifndef __GAME_PRIVATE_H__
#define __GAME_PRIVATE_H__

#include <stdbool.h>

#include "game.h"

/**
 * @brief Displays help information about available commands.
 **/
void print_help(void);

/**
 * @brief Encodes a shape and an orientation into an integer code.
 * @param s the shape to encode
 * @param o the orientation to encode
 * @return the integer code representing the shape and orientation
 **/
uint _encode_shape(shape s, direction o);

/**
 * @brief Decodes an integer code into a shape and an orientation.
 * @param code the integer code to decode
 * @param s pointer to store the decoded shape
 * @param o pointer to store the decoded orientation
 * @return true if the decoding was successful, false otherwise
 * @pre @p code must be between 0 and 15
 * @pre @p s must be a valid pointer
 * @pre @p o must be a valid pointer
 **/
bool _decode_shape(uint code, shape *s, direction *o);

/**
 * @brief Adds a half-edge to a piece in the specified direction.
 * @param g the game
 * @param i row index
 * @param j column index
 * @param d the direction to add the half-edge
 * @pre @p g must be a valid pointer toward a game structure
 * @pre @p i < game height
 * @pre @p j < game width
 * @pre @p d < NB_DIRS
 **/
void _add_half_edge(game g, uint i, uint j, direction d);

/**
 * @brief Adds an edge between two adjacent squares.
 * @details Modifies the pieces of two adjacent squares by adding half-edges to form a complete edge.
 * @param g the game
 * @param i row index
 * @param j column index
 * @param d the direction of the adjacent square
 * @return true if an edge was successfully added, false otherwise
 * @pre @p g must be a valid pointer toward a game structure
 * @pre @p i < game height
 * @pre @p j < game width
 * @pre @p d < NB_DIRS
 **/
bool _add_edge(game g, uint i, uint j, direction d);

/**
 * @brief Checks if a piece has valid edges with its already processed neighbors.
 * @param g the game
 * @param row row index
 * @param col column index
 * @param current_index the current index in the flattened grid
 * @return true if all edges are valid, false otherwise
 * @pre @p g must be a valid pointer toward a game structure
 * @pre @p row < game height
 * @pre @p col < game width
 **/
bool has_valid_edges(game g, uint row, uint col, uint current_index);

/**
 * @brief Gets the number of unique orientations for a given shape.
 * @param s the shape to analyze
 * @return the number of unique orientations for the shape
 **/
int get_unique_orientations(shape s);

/**
 * @brief Recursively solves the game.
 * @param g the game to solve
 * @param index the current position in the flattened grid
 * @param stop_on_first whether to stop after finding the first solution
 * @param count pointer to the counter for number of solutions found
 * @return true if a solution was found and stop_on_first is true, false otherwise
 * @pre @p g must be a valid pointer toward a game structure
 * @pre @p count must be a valid pointer
 **/
bool solve_recursive(game g, uint index, bool stop_on_first, uint *count);

/**
 * @brief Gets the opposite direction.
 * @param d the direction
 * @return the opposite direction
 **/
#define OPPOSITE_DIR(d) ((d + 2) % NB_DIRS)

#endif  // __GAME_PRIVATE_H__