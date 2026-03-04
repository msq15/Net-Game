// game_aux.c

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

void game_print(cgame g) {
    if (!g) {
        printf("Game is empty.\n");
        return;
    }

    // Define mapping of shapes and directions to symbols
    const char *shapes[NB_SHAPES][NB_DIRS] = {
        {" ", " ", " ", " "},  // EMPTY
        {"^", ">", "v", "<"},  // ENDPOINT
        {"|", "─", "|", "─"},  // SEGMENT
        {"└", "┌", "┐", "┘"},  // CORNER
        {"┴", "├", "┬", "┤"},  // TEE
        {"+", "+", "+", "+"}   // CROSS
    };

    // Print column indices
    printf("   ");
    for (uint col = 0; col < g->nb_cols; ++col) {
        printf("%d ", col);
    }
    printf("\n");

    // Print top border
    printf("   ");
    for (uint col = 0; col < g->nb_cols; ++col) {
        printf("--");
    }
    printf("\n");

    // Print each row
    for (uint i = 0; i < g->nb_rows; ++i) {
        printf("%d |", i);  // Print row index with left border
        for (uint j = 0; j < g->nb_cols; ++j) {
            shape s = g->sd[i][j];
            direction d = g->d[i][j];
            printf("%s ", shapes[s][d]);
        }
        printf("|\n");
    }

    // Print bottom border
    printf("   ");
    for (uint col = 0; col < g->nb_cols; ++col) {
        printf("--");
    }
    printf("\n");
}

game game_default(void) {
    shape shapes[DEFAULT_SIZE * DEFAULT_SIZE] = {CORNER, ENDPOINT, ENDPOINT, CORNER, ENDPOINT, TEE,      TEE,      TEE, TEE,
                                                 TEE,    ENDPOINT, ENDPOINT, TEE,    ENDPOINT, SEGMENT,  ENDPOINT, TEE, TEE,
                                                 CORNER, SEGMENT,  ENDPOINT, TEE,    ENDPOINT, ENDPOINT, ENDPOINT};

    direction orientations[DEFAULT_SIZE * DEFAULT_SIZE] = {WEST, NORTH, WEST,  NORTH, SOUTH, SOUTH, WEST,  NORTH, EAST,
                                                           EAST, EAST,  NORTH, WEST,  WEST,  EAST,  SOUTH, SOUTH, NORTH,
                                                           WEST, NORTH, EAST,  WEST,  SOUTH, EAST,  SOUTH};

    return game_new(shapes, orientations);
}

game game_default_solution(void) {
    shape shapes[DEFAULT_SIZE * DEFAULT_SIZE] = {CORNER, ENDPOINT, ENDPOINT, CORNER, ENDPOINT, TEE,      TEE,      TEE, TEE,
                                                 TEE,    ENDPOINT, ENDPOINT, TEE,    ENDPOINT, SEGMENT,  ENDPOINT, TEE, TEE,
                                                 CORNER, SEGMENT,  ENDPOINT, TEE,    ENDPOINT, ENDPOINT, ENDPOINT};

    direction orientations[DEFAULT_SIZE * DEFAULT_SIZE] = {EAST,  WEST,  EAST,  SOUTH, SOUTH, EAST,  SOUTH, SOUTH, NORTH,
                                                           WEST,  NORTH, NORTH, EAST,  WEST,  SOUTH, EAST,  SOUTH, NORTH,
                                                           SOUTH, NORTH, EAST,  NORTH, WEST,  NORTH, NORTH};

    return game_new(shapes, orientations);
}

bool game_get_ajacent_square(cgame g, uint i, uint j, direction d, uint *pi_next, uint *pj_next) {
    if (g == NULL || pi_next == NULL || pj_next == NULL) {
        return false;
    }

    *pi_next = i;
    *pj_next = j;

    switch (d) {
    case NORTH:
        if (i == 0 && !g->wrapping)
            return false;
        *pi_next = (i == 0) ? g->nb_rows - 1 : i - 1;
        break;
    case SOUTH:
        if (i == g->nb_rows - 1 && !g->wrapping)
            return false;
        *pi_next = (i == g->nb_rows - 1) ? 0 : i + 1;
        break;
    case WEST:
        if (j == 0 && !g->wrapping)
            return false;
        *pj_next = (j == 0) ? g->nb_cols - 1 : j - 1;
        break;
    case EAST:
        if (j == g->nb_cols - 1 && !g->wrapping)
            return false;
        *pj_next = (j == g->nb_cols - 1) ? 0 : j + 1;
        break;
    default:
        return false;
    }

    return true;
}

bool game_has_half_edge(cgame g, uint i, uint j, direction d) {
    if (g == NULL || i >= g->nb_rows || j >= g->nb_cols) {
        return false;
    }

    shape piece_shape = g->sd[i][j];
    direction piece_orientation = g->d[i][j];

    switch (piece_shape) {
    case EMPTY:
        return false;
    case SEGMENT:
        return (d == piece_orientation || (d == (piece_orientation + 2) % 4));
    case ENDPOINT:
        return (d == piece_orientation);
    case CORNER:
        return (d == piece_orientation || d == (piece_orientation + 1) % 4);
    case TEE:
        return (d != (piece_orientation + 2) % 4);
    case CROSS:
        return true;
    default:
        return false;
    }
}

edge_status game_check_edge(cgame g, uint i, uint j, direction d) {
    uint ni = 0, nj = 0;

    bool is_adjacent_valid = game_get_ajacent_square(g, i, j, d, &ni, &nj);
    direction opposite = (d + 2) % NB_DIRS;

    if (game_get_piece_shape(g, i, j) == EMPTY) {
        return NOEDGE;
    }

    bool has_edge_current = game_has_half_edge(g, i, j, d);

    if (!is_adjacent_valid) {
        return has_edge_current ? MISMATCH : NOEDGE;
    }

    if (game_get_piece_shape(g, ni, nj) == EMPTY) {
        return has_edge_current ? MISMATCH : NOEDGE;
    }

    bool has_edge_adjacent = game_has_half_edge(g, ni, nj, opposite);

    if (!has_edge_current && !has_edge_adjacent) {
        return NOEDGE;
    }

    if (has_edge_current != has_edge_adjacent) {
        return MISMATCH;
    }

    return MATCH;
}

bool game_is_well_paired(cgame g) {
    if (g == NULL) {
        return false;
    }
    uint height = game_nb_rows(g);
    uint width = game_nb_cols(g);

    // Check each piece in the grid
    for (uint i = 0; i < height; i++) {
        for (uint j = 0; j < width; j++) {
            // Check half-edges in all 4 directions
            for (direction d = 0; d < NB_DIRS; d++) {
                if (game_check_edge(g, i, j, d) == MISMATCH) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool game_is_connected(cgame g) {
    if (g == NULL) {
        return true;  // Un jeu vide est considéré comme connecté
    }

    uint nb_rows = g->nb_rows;
    uint nb_cols = g->nb_cols;

    // Création d'un tableau de suivi des cases visitées
    bool **visited = malloc(nb_rows * sizeof(bool *));
    for (uint i = 0; i < nb_rows; i++) {
        visited[i] = calloc(nb_cols, sizeof(bool));
    }

    // Trouver la première cellule non vide
    uint start_i = 0, start_j = 0;
    bool found_start = false;
    for (uint i = 0; i < nb_rows; i++) {
        for (uint j = 0; j < nb_cols; j++) {
            if (g->sd[i][j] != EMPTY) {
                start_i = i;
                start_j = j;
                found_start = true;
                break;
            }
        }
        if (found_start)
            break;
    }

    if (!found_start) {
        for (uint i = 0; i < nb_rows; i++) {
            free(visited[i]);
        }
        free(visited);
        return true;  // Jeu vide
    }

    // Initialisation BFS
    uint queue[nb_rows * nb_cols][2];
    uint front = 0, rear = 0;

    queue[rear][0] = start_i;
    queue[rear][1] = start_j;
    rear++;
    visited[start_i][start_j] = true;

    // Parcours BFS
    while (front < rear) {
        uint i = queue[front][0];
        uint j = queue[front][1];
        front++;

        for (direction d = 0; d < NB_DIRS; d++) {
            uint i_next, j_next;
            if (game_get_ajacent_square(g, i, j, d, &i_next, &j_next) && g->sd[i_next][j_next] != EMPTY && !visited[i_next][j_next] &&
                game_check_edge(g, i, j, d) == MATCH) {
                visited[i_next][j_next] = true;
                queue[rear][0] = i_next;
                queue[rear][1] = j_next;
                rear++;
            }
        }
    }

    // Vérification des connexions
    bool is_connected = true;
    for (uint i = 0; i < nb_rows; i++) {
        for (uint j = 0; j < nb_cols; j++) {
            if (g->sd[i][j] != EMPTY && !visited[i][j]) {
                is_connected = false;
                break;
            }
        }
        if (!is_connected)
            break;
    }

    // Libération de la mémoire
    for (uint i = 0; i < nb_rows; i++) {
        free(visited[i]);
    }
    free(visited);

    return is_connected;
}
