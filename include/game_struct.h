/**
 * @file game_struct.h
 * @brief Game Structure.
 * @details Structures for the game and its components.
 * @copyright University of Bordeaux. All rights reserved, 2024.
 **/

#ifndef __GAME_STRUCT_H__
#define __GAME_STRUCT_H__

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "queue.h"

struct game_s {
    uint nb_rows;       // Nombre de lignes
    uint nb_cols;       // Nombre de colonnes
    bool wrapping;      // Option de wrapping
    shape **sd;         // Tableau des formes des pièces
    direction **d;      // Tableau des orientations des pièces
    queue *undo_stack;  // File pour les coups à annuler
    queue *redo_stack;  // File pour les coups à refaire
};

typedef struct {
    uint i, j;          // Coordinates of the move
    direction old_dir;  // Previous orientation of the piece
    direction new_dir;  // New orientation after the move
} move_t;

typedef struct {
    uint i;  // cellule déjà dans l’arbre
    uint j;
    direction d;  // direction menant à une cellule vide
} candidate_t;

#endif  // __GAME_STRUCT_H__
