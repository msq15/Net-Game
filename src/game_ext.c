// game_ext.c

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "game_private.h"
#include "queue.h"

static game game_init(uint nb_rows, uint nb_cols, shape *shapes, direction *orientations, bool wrapping, bool empty) {
    // Game memory allocation
    game g = malloc(sizeof(struct game_s));
    assert(g != NULL);  // Memory allocation check

    // Initialize game attributes
    g->nb_rows = nb_rows;
    g->nb_cols = nb_cols;
    g->wrapping = wrapping;

    // Allocate 2D arrays for shapes and directions
    g->sd = malloc(nb_rows * sizeof(shape *));
    g->d = malloc(nb_rows * sizeof(direction *));
    assert(g->sd != NULL && g->d != NULL);  // Memory allocation check for arrays

    for (uint i = 0; i < nb_rows; i++) {
        g->sd[i] = malloc(nb_cols * sizeof(shape));     // Memory allocation for each shape row
        g->d[i] = malloc(nb_cols * sizeof(direction));  // Memory allocation for each direction row
        assert(g->sd[i] != NULL && g->d[i] != NULL);    // Memory allocation check for each row
    }

    // Initialize shapes and directions
    for (uint i = 0; i < nb_rows; i++) {
        for (uint j = 0; j < nb_cols; j++) {
            // If empty is true, initialize with default values
            g->sd[i][j] = empty ? EMPTY : (shapes ? shapes[i * nb_cols + j] : EMPTY);
            g->d[i][j] = empty ? NORTH : (orientations ? orientations[i * nb_cols + j] : NORTH);
        }
    }

    // Initialize history structure
    g->undo_stack = queue_new();
    g->redo_stack = queue_new();

    return g;  // Return initialized game
}

// Fonction pour créer un jeu avec des shapes et des orientations
game game_new_ext(uint nb_rows, uint nb_cols, shape *shapes, direction *orientations, bool wrapping) {
    return game_init(nb_rows, nb_cols, shapes, orientations, wrapping, false);  // Appel à game_init avec 'empty' = false
}

// Fonction pour créer un jeu vide (initialisé avec des valeurs par défaut)
game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping) {
    return game_init(nb_rows, nb_cols, NULL, NULL, wrapping, true);  // Appel à game_init avec 'empty' = true
}

uint game_nb_rows(cgame g) {
    if (g == NULL) {
        fprintf(stderr, "Invalid parameter!\n");
        exit(EXIT_FAILURE);
    }
    return g->nb_rows;
}

uint game_nb_cols(cgame g) {
    if (g == NULL) {
        fprintf(stderr, "Invalid parameter!\n");
        exit(EXIT_FAILURE);
    }
    return g->nb_cols;
}

bool game_is_wrapping(cgame g) {
    if (g == NULL) {
        fprintf(stderr, "Invalid parameter!\n");
        exit(EXIT_FAILURE);
    }
    return g->wrapping;
}

void game_undo(game g) {
    if (!g || queue_is_empty(g->undo_stack)) {
        return;  // Nothing to undo
    }

    move_t *last_move = (move_t *)queue_pop_head(g->undo_stack);
    if (!last_move) {
        return;
    }

    game_set_piece_orientation(g, last_move->i, last_move->j, last_move->old_dir);
    queue_push_head(g->redo_stack, last_move);
}

void game_redo(game g) {
    if (!g || queue_is_empty(g->redo_stack)) {
        return;  // Nothing to redo
    }

    move_t *last_move = (move_t *)queue_pop_head(g->redo_stack);
    if (!last_move) {
        return;
    }

    game_set_piece_orientation(g, last_move->i, last_move->j, last_move->new_dir);
    queue_push_head(g->undo_stack, last_move);
}