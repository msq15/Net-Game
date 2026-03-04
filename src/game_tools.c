// game_tools.c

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

game game_load(char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    // Lire les paramètres de la première ligne
    uint nb_rows, nb_cols;
    int wrapping;
    if (fscanf(file, "%u %u %d\n", &nb_rows, &nb_cols, &wrapping) != 3) {
        perror("Error reading game parameters");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    // Créer le jeu
    game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);

    // Lire la grille
    for (uint i = 0; i < nb_rows; i++) {
        for (uint j = 0; j < nb_cols; j++) {
            char shape_char, dir_char;
            if (fscanf(file, " %c%c", &shape_char, &dir_char) != 2) {
                perror("Error reading game grid");
                game_delete(g);
                fclose(file);
                exit(EXIT_FAILURE);
            }

            // Traduire les caractères en enums
            shape s;
            direction d;
            switch (shape_char) {
            case 'E':
                s = EMPTY;
                break;
            case 'N':
                s = ENDPOINT;
                break;
            case 'S':
                s = SEGMENT;
                break;
            case 'C':
                s = CORNER;
                break;
            case 'T':
                s = TEE;
                break;
            case 'X':
                s = CROSS;
                break;
            default:
                fprintf(stderr, "Invalid shape: %c\n", shape_char);
                game_delete(g);
                fclose(file);
                exit(EXIT_FAILURE);
            }
            switch (dir_char) {
            case 'N':
                d = NORTH;
                break;
            case 'E':
                d = EAST;
                break;
            case 'S':
                d = SOUTH;
                break;
            case 'W':
                d = WEST;
                break;
            default:
                fprintf(stderr, "Invalid direction: %c\n", dir_char);
                game_delete(g);
                fclose(file);
                exit(EXIT_FAILURE);
            }

            game_set_piece_shape(g, i, j, s);
            game_set_piece_orientation(g, i, j, d);
        }
    }

    fclose(file);
    return g;
}

void game_save(cgame g, char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Error opening file for writing");
        exit(EXIT_FAILURE);
    }

    // Écrire les paramètres
    uint nb_rows = game_nb_rows(g);
    uint nb_cols = game_nb_cols(g);
    bool wrapping = game_is_wrapping(g);
    fprintf(file, "%u %u %d\n", nb_rows, nb_cols, wrapping);

    // Écrire la grille
    for (uint i = 0; i < nb_rows; i++) {
        for (uint j = 0; j < nb_cols; j++) {
            shape s = game_get_piece_shape(g, i, j);
            direction d = game_get_piece_orientation(g, i, j);

            // Traduire enums en caractères
            char shape_char, dir_char;
            switch (s) {
            case EMPTY:
                shape_char = 'E';
                break;
            case ENDPOINT:
                shape_char = 'N';
                break;
            case SEGMENT:
                shape_char = 'S';
                break;
            case CORNER:
                shape_char = 'C';
                break;
            case TEE:
                shape_char = 'T';
                break;
            case CROSS:
                shape_char = 'X';
                break;
            default:
                fprintf(stderr, "Invalid shape enum\n");
                fclose(file);
                exit(EXIT_FAILURE);
            }
            switch (d) {
            case NORTH:
                dir_char = 'N';
                break;
            case EAST:
                dir_char = 'E';
                break;
            case SOUTH:
                dir_char = 'S';
                break;
            case WEST:
                dir_char = 'W';
                break;
            default:
                fprintf(stderr, "Invalid direction enum\n");
                fclose(file);
                exit(EXIT_FAILURE);
            }

            fprintf(file, "%c%c ", shape_char, dir_char);
        }
        fprintf(file, "\n");
    }

    fclose(file);
}

game game_random(uint nb_rows, uint nb_cols, bool wrapping, uint nb_empty, uint nb_extra) {
    // Vérifications préalables
    uint total = nb_rows * nb_cols;
    if (total < 2) {
        fprintf(stderr, "La grille doit comporter au moins 2 cases.\n");
        exit(EXIT_FAILURE);
    }
    if (nb_empty > total - 2) {
        fprintf(stderr, "Il faut au moins 2 pièces non vides.\n");
        exit(EXIT_FAILURE);
    }
    uint target = total - nb_empty;  // nombre de cases à remplir

    // Créer une grille vide
    game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
    if (!g) {
        fprintf(stderr, "Erreur lors de la création du jeu.\n");
        exit(EXIT_FAILURE);
    }

    // Allouer et initialiser un tableau 2D de booléens pour marquer les cases intégrées
    bool **in_tree = malloc(nb_rows * sizeof(bool *));
    for (uint i = 0; i < nb_rows; i++) {
        in_tree[i] = calloc(nb_cols, sizeof(bool));
    }

    // --- Construction du spanning tree (solution sans cycle) ---
    // Démarrage : choisir aléatoirement une paire de cases adjacentes
    uint i0, j0, d;
    bool found = false;
    for (;;) {
        i0 = (uint)(((double)rand() * nb_rows) / RAND_MAX);
        j0 = (uint)(((double)rand() * nb_cols) / RAND_MAX);
        d = (uint)(((double)rand() * NB_DIRS) / RAND_MAX);
        uint ni, nj;
        if (game_get_ajacent_square(g, i0, j0, d, &ni, &nj)) {
            // On peut utiliser _add_edge si les deux cases sont vides (EMPTY)
            if (_add_edge(g, i0, j0, d)) {
                in_tree[i0][j0] = true;
                in_tree[ni][nj] = true;
                found = true;
                break;
            }
        }
    }
    assert(found);
    uint count = 2;  // deux cases dans l'arbre

    // Boucle de croissance de l'arbre
    while (count < target) {
        // Construire la liste des candidats : pour chaque case dans l'arbre, examiner ses voisins
        candidate_t *candidates = NULL;
        size_t nb_candidates = 0;
        for (uint i = 0; i < nb_rows; i++) {
            for (uint j = 0; j < nb_cols; j++) {
                if (in_tree[i][j]) {
                    // pour chaque direction
                    for (uint dir = 0; dir < NB_DIRS; dir++) {
                        uint ni, nj;
                        if (game_get_ajacent_square(g, i, j, dir, &ni, &nj)) {
                            if (!in_tree[ni][nj]) {
                                // ajouter ce candidat
                                candidates = realloc(candidates, (nb_candidates + 1) * sizeof(candidate_t));
                                candidates[nb_candidates].i = i;
                                candidates[nb_candidates].j = j;
                                candidates[nb_candidates].d = dir;
                                nb_candidates++;
                            }
                        }
                    }
                }
            }
        }
        if (nb_candidates == 0) {
            fprintf(stderr, "Aucun candidat disponible pour étendre l'arbre.\n");
            exit(EXIT_FAILURE);
        }
        // Choisir aléatoirement un candidat dans la liste
        size_t idx = rand() % nb_candidates;
        candidate_t cand = candidates[idx];
        free(candidates);
        // Ajouter l'arête depuis (cand.i, cand.j) dans la direction cand.d
        uint ni, nj;
        bool ok = game_get_ajacent_square(g, cand.i, cand.j, cand.d, &ni, &nj);
        assert(ok);
        // Il faut que l'ajout soit possible (c'est le cas puisque la case voisine n'est pas encore dans l'arbre)
        if (_add_edge(g, cand.i, cand.j, cand.d)) {
            in_tree[ni][nj] = true;
            count++;
        }
        // Sinon, on pourrait réessayer dans la prochaine itération.
    }

    // --- Ajout d'arêtes extra pour créer des cycles ---
    for (uint extra = 0; extra < nb_extra; extra++) {
        // Pour ajouter une arête extra, on choisit aléatoirement une case dans l'arbre
        // et une direction menant à une case également dans l'arbre, mais sans arête existante
        candidate_t *extra_candidates = NULL;
        size_t nb_extra_candidates = 0;
        for (uint i = 0; i < nb_rows; i++) {
            for (uint j = 0; j < nb_cols; j++) {
                if (in_tree[i][j]) {
                    for (uint dir = 0; dir < NB_DIRS; dir++) {
                        uint ni, nj;
                        if (game_get_ajacent_square(g, i, j, dir, &ni, &nj)) {
                            if (in_tree[ni][nj]) {
                                // Si l'arête n'est pas déjà présente entre (i,j) et (ni,nj)
                                if (!game_has_half_edge(g, i, j, dir) && !game_has_half_edge(g, ni, nj, OPPOSITE_DIR(dir))) {
                                    extra_candidates = realloc(extra_candidates, (nb_extra_candidates + 1) * sizeof(candidate_t));
                                    extra_candidates[nb_extra_candidates].i = i;
                                    extra_candidates[nb_extra_candidates].j = j;
                                    extra_candidates[nb_extra_candidates].d = dir;
                                    nb_extra_candidates++;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (nb_extra_candidates == 0) {
            // Plus aucune possibilité d'ajouter une arête extra.
            break;
        }
        size_t idx = rand() % nb_extra_candidates;
        candidate_t cand = extra_candidates[idx];
        free(extra_candidates);
        // Ajouter l'arête extra
        if (!_add_edge(g, cand.i, cand.j, cand.d)) {
            // En principe, cela ne doit pas arriver ; sinon, on continue
            continue;
        }
    }

    // Libération du tableau in_tree
    for (uint i = 0; i < nb_rows; i++) {
        free(in_tree[i]);
    }
    free(in_tree);

    return g;
}

bool game_solve(game g) {
    uint count = 0;
    return solve_recursive(g, 0, true, &count);
}

uint game_nb_solutions(cgame g) {
    game g_copy = game_copy(g);
    uint count = 0;
    solve_recursive(g_copy, 0, false, &count);
    game_delete(g_copy);
    return count;
}