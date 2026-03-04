// game_private.c

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_private.h"
#include "game_struct.h"

void print_help() {
    printf("Commandes disponibles :\n");
    printf("  'h' : Afficher cette aide.\n");
    printf("  'r' : Réinitialiser la grille.\n");
    printf("  'q' : Quitter le jeu (shame).\n");
    printf("  'c' i j : Tourner la pièce (i,j) dans le sens horaire.\n");
    printf("  'a' i j : Tourner la pièce (i,j) dans le sens antihoraire.\n");
    printf("  'z' : Annuler le dernier coup.\n");
    printf("  'y' : Rétablir le dernier coup annulé.\n");
    printf("  's' nom_fichier : Sauvegarder la partie dans un fichier.\n");
    printf("  'l' nom_fichier : Charger un jeu depuis un fichier.\n");
    printf("  'n' : Afficher le nombre total de solutions.\n");
    printf("  'v' : Résoudre le jeu avec le solveur.\n");
}

uint _code[NB_SHAPES][NB_DIRS] = {
    {0b0000, 0b0000, 0b0000, 0b0000},  // EMPTY {" ", " ", " ", " "}
    {0b1000, 0b0100, 0b0010, 0b0001},  // ENDPOINT {"^", ">", "v", "<"},
    {0b1010, 0b0101, 0b1010, 0b0101},  // SEGMENT {"|", "-", "|", "-"},
    {0b1100, 0b0110, 0b0011, 0b1001},  // CORNER {"└", "┌", "┐", "┘"}
    {0b1101, 0b1110, 0b0111, 0b1011},  // TEE {"┴", "├", "┬", "┤"}
    {0b1111, 0b1111, 0b1111, 0b1111}   // CROSS {"+", "+", "+", "+"}
};

uint _encode_shape(shape s, direction o) {
    return _code[s][o];
}

bool _decode_shape(uint code, shape *s, direction *o) {
    assert(code >= 0 && code < 16);
    assert(s);
    assert(o);
    for (int i = 0; i < NB_SHAPES; i++)
        for (int j = 0; j < NB_DIRS; j++)
            if (code == _code[i][j]) {
                *s = i;
                *o = j;
                return true;
            }
    return false;
}

void _add_half_edge(game g, uint i, uint j, direction d) {
    assert(g);
    assert(i < game_nb_rows(g));
    assert(j < game_nb_cols(g));
    assert(d < NB_DIRS);

    shape s = game_get_piece_shape(g, i, j);
    direction o = game_get_piece_orientation(g, i, j);
    uint code = _encode_shape(s, o);
    uint mask = 0b1000 >> d;     // mask with half-edge in the direction d
    assert((code & mask) == 0);  // check there is no half-edge in the direction d
    uint newcode = code | mask;  // add the half-edge in the direction d
    shape news;
    direction newo;
    bool ok = _decode_shape(newcode, &news, &newo);
    assert(ok);
    game_set_piece_shape(g, i, j, news);
    game_set_piece_orientation(g, i, j, newo);
}

#define OPPOSITE_DIR(d) ((d + 2) % NB_DIRS)

bool _add_edge(game g, uint i, uint j, direction d) {
    assert(g);
    assert(i < game_nb_rows(g));
    assert(j < game_nb_cols(g));
    assert(d < NB_DIRS);

    uint nexti, nextj;
    bool next = game_get_ajacent_square(g, i, j, d, &nexti, &nextj);
    if (!next)
        return false;

    // check if the two half-edges are free
    bool he = game_has_half_edge(g, i, j, d);
    if (he)
        return false;
    bool next_he = game_has_half_edge(g, nexti, nextj, OPPOSITE_DIR(d));
    if (next_he)
        return false;

    _add_half_edge(g, i, j, d);
    _add_half_edge(g, nexti, nextj, OPPOSITE_DIR(d));

    return true;
}

bool has_valid_edges(game g, uint row, uint col, uint current_index) {
    uint nb_cols = game_nb_cols(g);

    // Skip empty pieces
    if (game_get_piece_shape(g, row, col) == EMPTY) {
        return true;
    }

    // Check all directions
    for (direction d = NORTH; d < NB_DIRS; d++) {
        uint next_row, next_col;
        if (game_get_ajacent_square(g, row, col, d, &next_row, &next_col)) {
            // Calculate the index of the neighbor
            uint neighbor_index = next_row * nb_cols + next_col;

            // Only check neighbors that have already been processed
            if (neighbor_index < current_index) {
                if (game_check_edge(g, row, col, d) == MISMATCH) {
                    return false;
                }
            }
        } else {
            // If we're at an edge and there's a half-edge pointing outward, it's invalid
            if (game_has_half_edge(g, row, col, d)) {
                return false;
            }
        }
    }
    return true;
}

int get_unique_orientations(shape s) {
    switch (s) {
    case EMPTY:
        return 1;
    case CROSS:
        return 1;  // All orientations are identical
    case SEGMENT:
        return 2;  // Only horizontal/vertical matter
    case CORNER:
        return 4;  // All 4 orientations are unique
    case TEE:
        return 4;  // All 4 orientations are unique
    case ENDPOINT:
        return 4;  // All 4 orientations are unique
    default:
        return 1;
    }
}

bool solve_recursive(game g, uint index, bool stop_on_first, uint *count) {
    uint nb_rows = game_nb_rows(g);
    uint nb_cols = game_nb_cols(g);
    uint total_cells = nb_rows * nb_cols;

    // Base case: all cells have been processed
    if (index >= total_cells) {
        if (game_won(g)) {
            (*count)++;
            return stop_on_first;
        }
        return false;
    }

    uint row = index / nb_cols;
    uint col = index % nb_cols;
    shape s = game_get_piece_shape(g, row, col);

    // Skip empty cells
    if (s == EMPTY) {
        return solve_recursive(g, index + 1, stop_on_first, count);
    }

    // Get the number of unique orientations for this shape
    int unique_orientations = get_unique_orientations(s);

    // Store the original orientation to restore later
    direction original_orientation = game_get_piece_orientation(g, row, col);

    // Try each valid orientation
    for (int i = 0; i < unique_orientations; i++) {
        game_set_piece_orientation(g, row, col, (direction)i);

        // Early pruning: check if this piece has valid edges with neighbors
        if (!has_valid_edges(g, row, col, index)) {
            continue;
        }

        // Recursively try to solve the rest of the puzzle
        if (solve_recursive(g, index + 1, stop_on_first, count)) {
            return true;
        }
    }

    // Restore original orientation
    game_set_piece_orientation(g, row, col, original_orientation);
    return false;
}
