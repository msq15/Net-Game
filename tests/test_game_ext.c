// tests conducted by Mohammed Squalli Houssaini

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

int test_dummy() {
    printf("test réussi\n");
    return EXIT_SUCCESS;
}

int test_game_new_empty() {
    // Test pour une grille carrée par défaut
    game g = game_new_empty();
    assert(g != NULL);
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            assert(game_get_piece_shape(g, i, j) == EMPTY);
        }
    }

    // Test pour une grille rectangulaire (3x5)
    uint nb_rows = 3;
    uint nb_cols = 5;
    game g_rect = game_new_empty_ext(nb_rows, nb_cols, false);
    assert(g_rect != NULL);
    for (uint i = 0; i < nb_rows; i++) {
        for (uint j = 0; j < nb_cols; j++) {
            assert(game_get_piece_shape(g_rect, i, j) == EMPTY);
        }
    }

    // Test pour une grille rectangulaire (4x6)
    nb_rows = 4;
    nb_cols = 6;
    game g_rect2 = game_new_empty_ext(nb_rows, nb_cols, false);
    assert(g_rect2 != NULL);
    for (uint i = 0; i < nb_rows; i++) {
        for (uint j = 0; j < nb_cols; j++) {
            assert(game_get_piece_shape(g_rect2, i, j) == EMPTY);
        }
    }

    game_delete(g);
    game_delete(g_rect);
    game_delete(g_rect2);
    printf("test_game_new_empty exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_set_piece_shape() {
    // Test pour une grille carrée avec wrapping
    uint nb_rows = 5;
    uint nb_cols = 5;
    bool wrapping = true;
    game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
    game_set_piece_shape(g, 1, 1, SEGMENT);
    assert(game_get_piece_shape(g, 1, 1) == SEGMENT);

    // Test pour une grille rectangulaire (3x5) avec wrapping
    uint nb_rows_rect = 3;
    uint nb_cols_rect = 5;
    game g_rect = game_new_empty_ext(nb_rows_rect, nb_cols_rect, wrapping);
    game_set_piece_shape(g_rect, 2, 4, CROSS);
    assert(game_get_piece_shape(g_rect, 2, 4) == CROSS);

    // Test pour une grille rectangulaire (4x6) avec wrapping
    uint nb_rows_rect2 = 4;
    uint nb_cols_rect2 = 6;
    game g_rect2 = game_new_empty_ext(nb_rows_rect2, nb_cols_rect2, wrapping);
    game_set_piece_shape(g_rect2, 3, 5, ENDPOINT);
    assert(game_get_piece_shape(g_rect2, 3, 5) == ENDPOINT);

    game_delete(g);
    game_delete(g_rect);
    game_delete(g_rect2);
    printf("test_game_set_piece_shape avec wrapping exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_set_piece_orientation() {
    // Test pour une grille carrée avec wrapping
    uint nb_rows = 5;
    uint nb_cols = 5;
    bool wrapping = true;
    game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
    game_set_piece_orientation(g, 1, 1, EAST);
    assert(game_get_piece_orientation(g, 1, 1) == EAST);

    // Test pour une grille rectangulaire (3x5) avec wrapping
    uint nb_rows_rect = 3;
    uint nb_cols_rect = 5;
    game g_rect = game_new_empty_ext(nb_rows_rect, nb_cols_rect, wrapping);
    game_set_piece_orientation(g_rect, 2, 4, SOUTH);
    assert(game_get_piece_orientation(g_rect, 2, 4) == SOUTH);

    // Test pour une grille rectangulaire (4x6) avec wrapping
    uint nb_rows_rect2 = 4;
    uint nb_cols_rect2 = 6;
    game g_rect2 = game_new_empty_ext(nb_rows_rect2, nb_cols_rect2, wrapping);
    game_set_piece_orientation(g_rect2, 3, 5, WEST);
    assert(game_get_piece_orientation(g_rect2, 3, 5) == WEST);

    game_delete(g);
    game_delete(g_rect);
    game_delete(g_rect2);
    printf("test_game_set_piece_orientation avec wrapping exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_get_piece_shape() {
    // Test pour une grille carrée avec wrapping
    uint nb_rows = 5;
    uint nb_cols = 5;
    bool wrapping = true;
    game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
    game_set_piece_shape(g, 2, 2, CORNER);
    assert(game_get_piece_shape(g, 2, 2) == CORNER);

    // Test pour une grille rectangulaire (3x5) avec wrapping
    uint nb_rows_rect = 3;
    uint nb_cols_rect = 5;
    game g_rect = game_new_empty_ext(nb_rows_rect, nb_cols_rect, wrapping);
    game_set_piece_shape(g_rect, 2, 4, TEE);
    assert(game_get_piece_shape(g_rect, 2, 4) == TEE);

    // Test pour une grille rectangulaire (4x6) avec wrapping
    uint nb_rows_rect2 = 4;
    uint nb_cols_rect2 = 6;
    game g_rect2 = game_new_empty_ext(nb_rows_rect2, nb_cols_rect2, wrapping);
    game_set_piece_shape(g_rect2, 3, 5, CROSS);
    assert(game_get_piece_shape(g_rect2, 3, 5) == CROSS);

    game_delete(g);
    game_delete(g_rect);
    game_delete(g_rect2);
    printf("test_game_get_piece_shape avec wrapping exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_get_piece_orientation() {
    // Test pour une grille carrée avec wrapping
    uint nb_rows = 5;
    uint nb_cols = 5;
    bool wrapping = true;
    game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
    game_set_piece_orientation(g, 2, 2, SOUTH);
    assert(game_get_piece_orientation(g, 2, 2) == SOUTH);

    // Test pour une grille rectangulaire (3x5) avec wrapping
    uint nb_rows_rect = 3;
    uint nb_cols_rect = 5;
    game g_rect = game_new_empty_ext(nb_rows_rect, nb_cols_rect, wrapping);
    game_set_piece_orientation(g_rect, 2, 4, NORTH);
    assert(game_get_piece_orientation(g_rect, 2, 4) == NORTH);

    // Test pour une grille rectangulaire (4x6) avec wrapping
    uint nb_rows_rect2 = 4;
    uint nb_cols_rect2 = 6;
    game g_rect2 = game_new_empty_ext(nb_rows_rect2, nb_cols_rect2, wrapping);
    game_set_piece_orientation(g_rect2, 3, 5, EAST);
    assert(game_get_piece_orientation(g_rect2, 3, 5) == EAST);

    game_delete(g);
    game_delete(g_rect);
    game_delete(g_rect2);
    printf("test_game_get_piece_orientation avec wrapping exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_play_move() {
    // Test pour une grille carrée avec wrapping
    uint nb_rows = 5;
    uint nb_cols = 5;
    bool wrapping = true;
    game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
    game_set_piece_shape(g, 0, 0, ENDPOINT);
    game_play_move(g, 0, 0, 1);  // Rotation de 90°
    assert(game_get_piece_orientation(g, 0, 0) == EAST);

    // Test de plusieurs mouvements consécutifs
    game_play_move(g, 0, 0, 1);  // Rotation de 90° (carré devient vers le bas)
    assert(game_get_piece_orientation(g, 0, 0) == SOUTH);

    game_play_move(g, 0, 0, 1);  // Rotation de 90° (carré devient vers l'ouest)
    assert(game_get_piece_orientation(g, 0, 0) == WEST);

    game_play_move(g, 0, 0, 1);  // Rotation de 90° (carré revient vers le haut)
    assert(game_get_piece_orientation(g, 0, 0) == NORTH);

    // Test pour une grille rectangulaire (3x5) avec wrapping
    uint nb_rows_rect = 3;
    uint nb_cols_rect = 5;
    game g_rect = game_new_empty_ext(nb_rows_rect, nb_cols_rect, wrapping);
    game_set_piece_shape(g_rect, 2, 4, CORNER);
    game_play_move(g_rect, 2, 4, 1);  // Rotation de 90° (coin devient orienté est)
    assert(game_get_piece_orientation(g_rect, 2, 4) == EAST);

    // Test pour une grille rectangulaire (4x6) avec wrapping
    uint nb_rows_rect2 = 4;
    uint nb_cols_rect2 = 6;
    game g_rect2 = game_new_empty_ext(nb_rows_rect2, nb_cols_rect2, wrapping);
    game_set_piece_shape(g_rect2, 3, 5, TEE);
    game_play_move(g_rect2, 3, 5, 1);  // Rotation de 90° (tee devient orienté est)
    assert(game_get_piece_orientation(g_rect2, 3, 5) == EAST);

    // Test pour une grille carrée sans wrapping
    wrapping = false;
    game g_no_wrap = game_new_empty_ext(nb_rows, nb_cols, wrapping);
    game_set_piece_shape(g_no_wrap, 0, 0, ENDPOINT);
    game_play_move(g_no_wrap, 0, 0, 1);  // Rotation de 90°
    assert(game_get_piece_orientation(g_no_wrap, 0, 0) == EAST);

    // Test de comportement avec 0 rotations
    game_play_move(g_no_wrap, 0, 0, 0);                           // Aucune rotation
    assert(game_get_piece_orientation(g_no_wrap, 0, 0) == EAST);  // La direction ne change pas

    // Test pour d'autres types de pièces (segment)
    game_set_piece_shape(g_no_wrap, 1, 1, SEGMENT);
    game_play_move(g_no_wrap, 1, 1, 1);  // Rotation de 90°
    assert(game_get_piece_orientation(g_no_wrap, 1, 1) == EAST);

    // Test pour d'autres types de pièces (tee)
    game_set_piece_shape(g_no_wrap, 2, 2, TEE);
    game_play_move(g_no_wrap, 2, 2, 3);  // Rotation de 270°
    assert(game_get_piece_orientation(g_no_wrap, 2, 2) == WEST);

    // Libération de la mémoire
    game_delete(g);
    game_delete(g_rect);
    game_delete(g_rect2);
    game_delete(g_no_wrap);

    printf("test_game_play_move exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_reset_orientation() {
    // Test pour une grille carrée avec wrapping
    uint nb_rows = 5;
    uint nb_cols = 5;
    bool wrapping = true;
    game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
    game_set_piece_orientation(g, 0, 0, SOUTH);
    game_reset_orientation(g);
    assert(game_get_piece_orientation(g, 0, 0) == NORTH);

    // Test pour une grille rectangulaire (3x5) avec wrapping
    uint nb_rows_rect = 3;
    uint nb_cols_rect = 5;
    game g_rect = game_new_empty_ext(nb_rows_rect, nb_cols_rect, wrapping);
    game_set_piece_orientation(g_rect, 1, 1, WEST);
    game_reset_orientation(g_rect);
    assert(game_get_piece_orientation(g_rect, 1, 1) == NORTH);

    // Test pour une grille rectangulaire (4x6) avec wrapping
    uint nb_rows_rect2 = 4;
    uint nb_cols_rect2 = 6;
    game g_rect2 = game_new_empty_ext(nb_rows_rect2, nb_cols_rect2, wrapping);
    game_set_piece_orientation(g_rect2, 2, 3, EAST);
    game_reset_orientation(g_rect2);
    assert(game_get_piece_orientation(g_rect2, 2, 3) == NORTH);

    game_delete(g);
    game_delete(g_rect);
    game_delete(g_rect2);
    printf("test_game_reset_orientation avec wrapping exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_new_ext(void) {
    printf("test_game_new_ext exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_new_empty_ext() {
    uint nb_rows = 5;
    uint nb_cols = 5;
    bool wrapping = true;

    game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
    assert(g != NULL);  // Vérification immédiate de la validité du jeu
    for (uint i = 0; i < nb_rows; i++) {
        for (uint j = 0; j < nb_cols; j++) {
            assert(game_get_piece_shape(g, i, j) == EMPTY);  // Vérification des formes
        }
    }

    uint nb_rows_rect = 3;
    uint nb_cols_rect = 5;
    game g_rect = game_new_empty_ext(nb_rows_rect, nb_cols_rect, wrapping);
    assert(g_rect != NULL);
    for (uint i = 0; i < nb_rows_rect; i++) {
        for (uint j = 0; j < nb_cols_rect; j++) {
            assert(game_get_piece_shape(g_rect, i, j) == EMPTY);
        }
    }

    uint nb_rows_rect2 = 4;
    uint nb_cols_rect2 = 6;
    game g_rect2 = game_new_empty_ext(nb_rows_rect2, nb_cols_rect2, wrapping);
    assert(g_rect2 != NULL);
    for (uint i = 0; i < nb_rows_rect2; i++) {
        for (uint j = 0; j < nb_cols_rect2; j++) {
            assert(game_get_piece_shape(g_rect2, i, j) == EMPTY);
        }
    }

    game_delete(g);
    game_delete(g_rect);
    game_delete(g_rect2);
    printf("Test de game_new_empty_ext réussi.\n");
    return EXIT_SUCCESS;
}

int test_game_nb_rows(void) {
    // Création d'un jeu avec des dimensions spécifiques
    uint nb_rows = 8;
    uint nb_cols = 5;
    game g = game_new_ext(nb_rows, nb_cols, NULL, NULL, false);

    // Vérification que le nombre de lignes est correct
    if (game_nb_rows(g) != nb_rows) {
        printf("Erreur : le nombre de lignes attendu était %d, mais obtenu %d.\n", nb_rows, game_nb_rows(g));
        game_delete(g);
        return EXIT_FAILURE;
    }

    // Libération de la mémoire
    game_delete(g);
    printf("Test de game_nb_rows réussi.\n");
    return EXIT_SUCCESS;
}

int test_game_nb_cols(void) {
    // Création d'un jeu avec des dimensions spécifiques
    uint nb_rows = 6;
    uint nb_cols = 4;
    game g = game_new_ext(nb_rows, nb_cols, NULL, NULL, false);

    // Vérification que le nombre de colonnes est correct
    if (game_nb_cols(g) != nb_cols) {
        printf("Erreur : le nombre de colonnes attendu était %d, mais obtenu %d.\n", nb_cols, game_nb_cols(g));
        game_delete(g);
        return EXIT_FAILURE;
    }

    // Libération de la mémoire
    game_delete(g);
    printf("Test de game_nb_cols réussi.\n");
    return EXIT_SUCCESS;
}

int test_game_is_wrapping(void) {
    game g = game_new_empty_ext(5, 5, 0);
    if (!g) {
        fprintf(stderr, "Erreur: Impossible de créer un jeu\n");
        return EXIT_FAILURE;
    }

    if (game_is_wrapping(g) != 0) {
        fprintf(stderr, "Test échoué: game_is_wrapping(g) retourne true au lieu de false\n");
        game_delete(g);
        return EXIT_FAILURE;
    }
    game_delete(g);

    game g2 = game_new_empty_ext(10, 8, 1);
    if (!g2) {
        fprintf(stderr, "Erreur: Impossible de créer un jeu\n");
        return EXIT_FAILURE;
    }

    if (game_is_wrapping(g2) != 1) {
        fprintf(stderr, "Test échoué: game_is_wrapping(g2) retourne false au lieu de true\n");
        game_delete(g2);
        return EXIT_FAILURE;
    }
    game_delete(g2);

    return EXIT_SUCCESS;
}

int test_game_undo() {
    /* (1) Undo with no moves */
    {
        game g = game_default();
        // Immediately undo
        game_undo(g);  // Should do nothing, not crash
        // Just do a quick check on an arbitrary piece orientation
        direction orig = game_get_piece_orientation(g, 0, 0);
        if (orig < 0 || orig >= NB_DIRS) {
            fprintf(stderr, "Test (1) Failed: invalid orientation or crash.\n");
            game_delete(g);
            return EXIT_FAILURE;
        }
        game_delete(g);
    }

    /* (2) Undo a single move */
    {
        game g = game_default();

        // Get the original orientation of piece (0,0)
        direction orig = game_get_piece_orientation(g, 0, 0);
        // Rotate (0,0) once
        game_play_move(g, 0, 0, 1);

        // Check orientation changed as expected
        direction after_move = game_get_piece_orientation(g, 0, 0);
        direction expected = (orig + 1) % NB_DIRS;
        if (after_move != expected) {
            fprintf(stderr, "Test (2) Failed: orientation not updated correctly.\n");
            game_delete(g);
            return EXIT_FAILURE;
        }

        // Undo
        game_undo(g);
        // Check orientation is back to original
        direction after_undo = game_get_piece_orientation(g, 0, 0);
        if (after_undo != orig) {
            fprintf(stderr, "Test (2) Failed: orientation not reverted after undo.\n");
            game_delete(g);
            return EXIT_FAILURE;
        }

        game_delete(g);
    }

    /* (3) Undo multiple moves in a row */
    {
        game g = game_default();

        // Store original orientations for squares (0,0), (1,1), (2,2)
        direction orig00 = game_get_piece_orientation(g, 0, 0);
        direction orig11 = game_get_piece_orientation(g, 1, 1);
        direction orig22 = game_get_piece_orientation(g, 2, 2);

        // Make 3 moves
        game_play_move(g, 0, 0, 1);
        game_play_move(g, 1, 1, 1);
        game_play_move(g, 2, 2, -1);

        // Undo last move
        game_undo(g);
        // Orientation at (2,2) should revert
        if (game_get_piece_orientation(g, 2, 2) != orig22) {
            fprintf(stderr, "Test (3) Failed: (2,2) not reverted.\n");
            game_delete(g);
            return EXIT_FAILURE;
        }
        // Undo next
        game_undo(g);
        if (game_get_piece_orientation(g, 1, 1) != orig11) {
            fprintf(stderr, "Test (3) Failed: (1,1) not reverted.\n");
            game_delete(g);
            return EXIT_FAILURE;
        }
        // Undo final
        game_undo(g);
        if (game_get_piece_orientation(g, 0, 0) != orig00) {
            fprintf(stderr, "Test (3) Failed: (0,0) not reverted.\n");
            game_delete(g);
            return EXIT_FAILURE;
        }

        game_delete(g);
    }

    /* (4) Undo after redoing */
    {
        game g = game_default();

        // Original orientation for (0,0) and (0,1)
        direction orig00 = game_get_piece_orientation(g, 0, 0);
        direction orig01 = game_get_piece_orientation(g, 0, 1);

        // Make 2 moves
        game_play_move(g, 0, 0, 1);
        game_play_move(g, 0, 1, 1);

        // Undo both
        game_undo(g);  // undoes (0,1)
        game_undo(g);  // undoes (0,0)

        // Redo one
        game_redo(g);  // redoes (0,0)

        // Now (0,0) should have changed, (0,1) is still original
        direction after_redo00 = game_get_piece_orientation(g, 0, 0);
        if (after_redo00 == orig00) {
            fprintf(stderr, "Test (4) Failed: (0,0) not re-played after redo.\n");
            game_delete(g);
            return EXIT_FAILURE;
        }
        if (game_get_piece_orientation(g, 0, 1) != orig01) {
            fprintf(stderr, "Test (4) Failed: (0,1) changed incorrectly.\n");
            game_delete(g);
            return EXIT_FAILURE;
        }

        // Undo again (which should undo the re-done move)
        game_undo(g);
        if (game_get_piece_orientation(g, 0, 0) != orig00) {
            fprintf(stderr, "Test (4) Failed: (0,0) not reverted after second undo.\n");
            game_delete(g);
            return EXIT_FAILURE;
        }

        game_delete(g);
    }

    /* (5) Optional: Undo at end of game */
    {
        game g = game_default_solution();
        game_play_move(g, 2, 2, 1);
        // Undo that move
        game_undo(g);

        // The game should no longer be won
        if (!game_won(g)) {
            fprintf(stderr, "Test (5) Failed: puzzle isn't won after undo.\n");
            game_delete(g);
            return EXIT_FAILURE;
        }
        game_delete(g);
    }

    printf("All test_game_undo checks passed!\n");
    return EXIT_SUCCESS;
}

int test_game_redo() {
    // Initialisation d'un jeu 3x3 vide
    game g = game_new_empty_ext(3, 3, false);
    if (!g) {
        fprintf(stderr, "Failed to initialize game\n");
        return EXIT_FAILURE;
    }

    // Simulation d'un coup puis annulation
    game_play_move(g, 0, 0, EAST);  // Placer une pièce dans la case (0,0)
    shape played_shape = game_get_piece_shape(g, 0, 0);
    direction played_dir = game_get_piece_orientation(g, 0, 0);
    game_undo(g);  // Annuler le coup

    // Refaire le coup
    game_redo(g);

    // Vérification que l'état est revenu à celui du coup joué
    if (game_get_piece_shape(g, 0, 0) != played_shape || game_get_piece_orientation(g, 0, 0) != played_dir) {
        fprintf(stderr, "Redo failed: cell state not restored correctly\n");
        game_delete(g);
        return EXIT_FAILURE;
    }

    // Vérification que les autres cellules n'ont pas été modifiées
    if (game_get_piece_shape(g, 1, 1) != EMPTY || game_get_piece_orientation(g, 1, 1) != NORTH) {
        fprintf(stderr, "Redo failed: unexpected changes in other cells\n");
        game_delete(g);
        return EXIT_FAILURE;
    }

    printf("test_game_redo exécuté avec succès.\n");
    game_delete(g);
    return EXIT_SUCCESS;
}

int run_ext_tests(const char *testname) {
    if (strcmp(testname, "dummy") == 0) {
        return test_dummy();
    } else if (strcmp(testname, "game_new_empty") == 0) {
        return test_game_new_empty();
    } else if (strcmp(testname, "game_set_piece_shape") == 0) {
        return test_game_set_piece_shape();
    } else if (strcmp(testname, "game_set_piece_orientation") == 0) {
        return test_game_set_piece_orientation();
    } else if (strcmp(testname, "game_get_piece_shape") == 0) {
        return test_game_get_piece_shape();
    } else if (strcmp(testname, "game_get_piece_orientation") == 0) {
        return test_game_get_piece_orientation();
    } else if (strcmp(testname, "game_play_move") == 0) {
        return test_game_play_move();
    } else if (strcmp(testname, "game_reset_orientation") == 0) {
        return test_game_reset_orientation();
    } else if (strcmp(testname, "game_new_ext") == 0) {
        return test_game_new_ext();
    } else if (strcmp(testname, "game_new_empty_ext") == 0) {
        return test_game_new_empty_ext();
    } else if (strcmp(testname, "game_nb_rows") == 0) {
        return test_game_nb_rows();
    } else if (strcmp(testname, "game_nb_cols") == 0) {
        return test_game_nb_cols();
    } else if (strcmp(testname, "game_is_wrapping") == 0) {
        return test_game_is_wrapping();
    } else if (strcmp(testname, "game_undo") == 0) {
        return test_game_undo();
    } else if (strcmp(testname, "game_redo") == 0) {
        return test_game_redo();
    } else {
        return EXIT_FAILURE;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Erreur : aucun argument passé.\n");
        return EXIT_FAILURE;
    }
    return run_ext_tests(argv[1]);
}
