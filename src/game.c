// game.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "queue.h"

game game_new_empty(void) {
    return game_new_empty_ext(DEFAULT_SIZE, DEFAULT_SIZE, false);
}

game game_new(shape *shapes, direction *orientations) {
    return game_new_ext(DEFAULT_SIZE, DEFAULT_SIZE, shapes, orientations, false);
}

game game_copy(cgame g) {
    if (g == NULL) {
        return NULL;
    }
    game new_game = game_new_empty_ext(game_nb_rows(g), game_nb_cols(g), game_is_wrapping(g));

    for (uint i = 0; i < new_game->nb_rows; i++) {
        memcpy(new_game->sd[i], g->sd[i], new_game->nb_cols * sizeof(shape));
        memcpy(new_game->d[i], g->d[i], new_game->nb_cols * sizeof(direction));
    }

    return new_game;
}

void game_play_move(game g, uint i, uint j, int nb_quarter_turns) {
    if (g && i < g->nb_rows && j < g->nb_cols) {
        // Sauvegarde de la direction précédente
        direction old_dir = g->d[i][j];

        // Mise à jour de la direction de la pièce (rotation horaire ou antihoraire)
        g->d[i][j] = (g->d[i][j] + nb_quarter_turns) % 4;

        // Vérification pour la rotation
        if (g->d[i][j] < 0) {
            g->d[i][j] += 4;  // Correction pour les valeurs négatives
        }

        // Création d'un enregistrement du mouvement (pour undo/redo)
        move_t *move = malloc(sizeof(move_t));
        if (!move) {
            fprintf(stderr, "Échec de l'allocation mémoire.\n");
            exit(EXIT_FAILURE);
        }
        move->i = i;
        move->j = j;
        move->old_dir = old_dir;
        move->new_dir = g->d[i][j];

        // Ajout du mouvement à la pile d'annulation (undo)
        queue_push_head(g->undo_stack, move);

        // Réinitialisation de la pile de rétablissement (redo)
        queue_clear_full(g->redo_stack, free);
    }
}

bool game_equal(cgame g1, cgame g2, bool ignore_orientation) {
    if (!g1 || !g2) {
        return false;
    }
    if (g1->nb_rows != g2->nb_rows || g1->nb_cols != g2->nb_cols || g1->wrapping != g2->wrapping) {
        return false;
    }

    for (uint i = 0; i < g1->nb_rows; i++) {
        for (uint j = 0; j < g1->nb_cols; j++) {
            if (g1->sd[i][j] != g2->sd[i][j]) {
                return false;
            }
            if (!ignore_orientation && g1->d[i][j] != g2->d[i][j]) {
                return false;
            }
        }
    }
    return true;
}

void game_delete(game g) {
    if (g == NULL) {
        return;
    }

    // Libérer les tableaux sd et d
    if (g->sd != NULL) {
        for (uint i = 0; i < g->nb_rows; ++i) {
            free(g->sd[i]);  // Libérer chaque ligne du tableau de formes
        }
        free(g->sd);  // Libérer le tableau de formes lui-même
    }

    if (g->d != NULL) {
        for (uint i = 0; i < g->nb_rows; ++i) {
            free(g->d[i]);  // Libérer chaque ligne du tableau d'orientations
        }
        free(g->d);  // Libérer le tableau d'orientations lui-même
    }

    // Libérer l'historique
    if (g->undo_stack != NULL) {
        queue_free_full(g->undo_stack, free);  // Fonction spécifique pour libérer une queue
    }
    if (g->redo_stack != NULL) {
        queue_free_full(g->redo_stack, free);  // Fonction spécifique pour libérer une queue
    }

    free(g);
}

void game_set_piece_shape(game g, uint i, uint j, shape s) {
    if (g && i < g->nb_rows && j < g->nb_cols) {
        g->sd[i][j] = s;
    }
}

void game_set_piece_orientation(game g, uint i, uint j, direction o) {
    if (g && i < g->nb_rows && j < g->nb_cols) {
        g->d[i][j] = o;
    }
}

shape game_get_piece_shape(cgame g, uint i, uint j) {
    if (g && i < g->nb_rows && j < g->nb_cols) {
        return g->sd[i][j];
    }
    return EMPTY;
}

direction game_get_piece_orientation(cgame g, uint i, uint j) {
    if (g && i < g->nb_rows && j < g->nb_cols) {
        return g->d[i][j];
    }
    return NORTH;
}

bool game_won(cgame g) {
    if (g == NULL) {
        fprintf(stderr, "Invalid parameter!\n");
        exit(EXIT_FAILURE);
    }
    return (game_is_well_paired(g) && game_is_connected(g));
}

void game_reset_orientation(game g) {
    if (g == NULL) {
        return;
    }

    // Reset all orientations to NORTH
    for (uint i = 0; i < g->nb_rows; ++i) {
        for (uint j = 0; j < g->nb_cols; ++j) {
            g->d[i][j] = NORTH;
        }
    }
}

void game_shuffle_orientation(game g) {
    for (uint i = 0; i < g->nb_rows; ++i) {
        for (uint j = 0; j < g->nb_cols; ++j) {
            g->d[i][j] = rand() % 4;
        }
    }
}