// tests conducted by Yahya Elkayla

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>

#include "game.h"
#include "game_ext.h"
#include "game_aux.h"
#include "game_tools.h"

int test_dummy() {
    printf("test_dummy exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_get_ajacent_square() {
    game g = game_new_empty();
    uint i_next, j_next;

    bool result = game_get_ajacent_square(g, 0, 0, EAST, &i_next, &j_next);
    assert(result == true);
    assert(i_next == 0);
    assert(j_next == 1);

    result = game_get_ajacent_square(g, 0, 4, EAST, &i_next, &j_next);
    assert(result == false);

    game_delete(g);

    game g_ext = game_new_empty_ext(5, 5, true);

    // Test valid adjacent square
    result = game_get_ajacent_square(g_ext, 0, 0, EAST, &i_next, &j_next);
    assert(result == true);
    assert(i_next == 0);
    assert(j_next == 1);

    // Test wrapping behavior
    result = game_get_ajacent_square(g_ext, 0, 4, EAST, &i_next, &j_next);
    assert(result == true);
    assert(i_next == 0);
    assert(j_next == 0);  // Should wrap around

    game_delete(g_ext);
    printf("test_game_get_ajacent_square exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_has_half_edge() {
    game g = game_default();
    if (g == NULL) {
        fprintf(stderr, "Erreur: Impossible de créer le jeu.\n");
        return EXIT_FAILURE;
    }
    // Test SEGMENT with NORTH orientation
    game_set_piece_shape(g, 0, 0, SEGMENT);
    game_set_piece_orientation(g, 0, 0, NORTH);
    if (!game_has_half_edge(g, 0, 0, NORTH) || !game_has_half_edge(g, 0, 0, SOUTH)) {
        game_delete(g);
        return EXIT_FAILURE;
    } else if (game_has_half_edge(g, 0, 0, EAST) || game_has_half_edge(g, 0, 0, WEST)) {
        game_delete(g);
        return EXIT_FAILURE;
    }

    // Test SEGMENT with EAST orientation
    game_set_piece_orientation(g, 0, 0, EAST);
    if (game_has_half_edge(g, 0, 0, NORTH) || game_has_half_edge(g, 0, 0, SOUTH)) {
        game_delete(g);
        return EXIT_FAILURE;
    } else if (!game_has_half_edge(g, 0, 0, EAST) || !game_has_half_edge(g, 0, 0, WEST)) {
        game_delete(g);
        return EXIT_FAILURE;
    }

    // Test ENDPOINT in each direction
    game_set_piece_shape(g, 0, 0, ENDPOINT);
    game_set_piece_orientation(g, 0, 0, NORTH);
    if (!game_has_half_edge(g, 0, 0, NORTH) || game_has_half_edge(g, 0, 0, EAST) || game_has_half_edge(g, 0, 0, WEST) ||
        game_has_half_edge(g, 0, 0, SOUTH)) {
        game_delete(g);
        return EXIT_FAILURE;
    }

    // Test CROSS with various orientations
    game_set_piece_shape(g, 0, 0, CROSS);
    game_set_piece_orientation(g, 0, 0, NORTH);
    assert(game_has_half_edge(g, 0, 0, NORTH) == true);
    assert(game_has_half_edge(g, 0, 0, EAST) == true);
    assert(game_has_half_edge(g, 0, 0, SOUTH) == true);
    assert(game_has_half_edge(g, 0, 0, WEST) == true);

    game_delete(g);
    printf("test_game_has_half_edge exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_check_edge(void) {
    game g = game_new_empty();
    if (g == NULL) {
        fprintf(stderr, "Erreur: Impossible de créer un jeu vide.\n");
        return EXIT_FAILURE;
    }

    game_set_piece_shape(g, 0, 0, SEGMENT);
    game_set_piece_orientation(g, 0, 0, EAST);
    game_set_piece_shape(g, 0, 1, SEGMENT);
    game_set_piece_orientation(g, 0, 1, WEST);

    int test1 = (game_check_edge(g, 0, 0, EAST) == MATCH);
    int test2 = (game_check_edge(g, 0, 0, NORTH) == NOEDGE);

    game_delete(g);

    if (test1 && test2) {
        printf("test_game_check_edge exécuté avec succès.\n");
        return EXIT_SUCCESS;
    } else {
        return EXIT_FAILURE;
    }
}

int test_game_is_well_paired() {
    game g1 = game_default();
    if (g1 == NULL) {
        fprintf(stderr, "Erreur: Impossible de créer le jeu par défaut.\n");
        return EXIT_FAILURE;
    }
    if (game_is_well_paired(g1)) {
        game_delete(g1);
        return EXIT_FAILURE;
    }

    game_delete(g1);  // éviter la fuite

    game g2 = game_default_solution();
    if (g2 == NULL) {
        fprintf(stderr, "Erreur: Impossible de créer le jeu solution.\n");
        return EXIT_FAILURE;
    }
    if (!game_is_well_paired(g2)) {
        game_delete(g2);
        return EXIT_FAILURE;
    }
    game_delete(g2);  // Libération avant d'allouer un autre jeu

    game g_ext = game_new_empty_ext(5, 5, true);
    if (g_ext == NULL) {
        fprintf(stderr, "Erreur: Impossible de créer un jeu vide avec extension.\n");
        return EXIT_FAILURE;
    }

    // Ajout valeurs à la grille non well paired
    game_set_piece_shape(g_ext, 0, 0, SEGMENT);
    game_set_piece_orientation(g_ext, 0, 0, EAST);
    game_set_piece_shape(g_ext, 0, 1, SEGMENT);
    game_set_piece_orientation(g_ext, 0, 1, WEST);
    game_set_piece_shape(g_ext, 1, 0, SEGMENT);
    game_set_piece_orientation(g_ext, 1, 0, EAST);
    game_set_piece_shape(g_ext, 1, 1, SEGMENT);
    game_set_piece_orientation(g_ext, 1, 1, WEST);

    if (game_is_well_paired(g_ext)) {
        game_delete(g_ext);
        return EXIT_FAILURE;
    }

    game_delete(g_ext);
    printf("test_game_is_well_paired exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_is_connected() {
    game result = game_default_solution();
    if (result == NULL) {
        fprintf(stderr, "Erreur: Impossible de créer le jeu solution.\n");
        return EXIT_FAILURE;
    }

    int g = game_is_connected(result);

    game g2 = game_default();
    game_set_piece_shape(g2, 0, 0, SEGMENT);
    game_set_piece_shape(g2, 2, 2, SEGMENT);

    game g_ext = game_new_empty_ext(2, 2, true);

    g = g && !game_is_connected(g2) && game_is_connected(g_ext);

    game_delete(result);
    game_delete(g2);
    game_delete(g_ext);

    if (g) {
        printf("test_game_is_connected exécuté avec succès.\n");
        return EXIT_SUCCESS;
    } else {
        return EXIT_FAILURE;
    }
}

int test_game_new(void) {
    shape shapes[DEFAULT_SIZE * DEFAULT_SIZE] = {EMPTY, ENDPOINT, SEGMENT, EMPTY, EMPTY, EMPTY, EMPTY, CORNER, EMPTY,
                                                 TEE,   EMPTY,    EMPTY,   EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,  EMPTY,
                                                 EMPTY, EMPTY,    EMPTY,   EMPTY, EMPTY, EMPTY, EMPTY};

    direction orientations[DEFAULT_SIZE * DEFAULT_SIZE] = {NORTH, EAST,  SOUTH, NORTH, NORTH, NORTH, NORTH, WEST,  NORTH,
                                                           SOUTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH,
                                                           NORTH, NORTH, NORTH, NORTH, NORTH, NORTH, NORTH};

    game g = game_new(shapes, orientations);
    if (g == NULL) {
        fprintf(stderr, "Erreur: Impossible de créer un jeu.\n");
        return EXIT_FAILURE;
    }
    game_delete(g);
    printf("test_game_new exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_print() {
    game g = game_new_empty();
    game_set_piece_shape(g, 0, 0, ENDPOINT);
    printf("Test de l'impression du jeu.\n");
    game_print(g);
    game_delete(g);
    return EXIT_SUCCESS;
}

int test_game_save() {
    // Test 1: Test with default game
    game g1 = game_default();
    game_save(g1, "test_save_default.txt");
    game g1_loaded = game_load("test_save_default.txt");
    assert(game_equal(g1, g1_loaded, true));
    game_delete(g1);
    game_delete(g1_loaded);

    // Test 2: Test with empty game
    game g2 = game_new_empty();
    game_save(g2, "test_save_empty.txt");
    game g2_loaded = game_load("test_save_empty.txt");
    assert(game_equal(g2, g2_loaded, true));
    game_delete(g2);
    game_delete(g2_loaded);

    // Test 3: Test with custom game with various shapes and orientations
    game g3 = game_new_empty_ext(3, 3, false);
    game_set_piece_shape(g3, 0, 0, CORNER);
    game_set_piece_orientation(g3, 0, 0, NORTH);
    game_set_piece_shape(g3, 1, 1, TEE);
    game_set_piece_orientation(g3, 1, 1, EAST);
    game_set_piece_shape(g3, 2, 2, SEGMENT);
    game_set_piece_orientation(g3, 2, 2, WEST);

    game_save(g3, "test_save_custom.txt");
    game g3_loaded = game_load("test_save_custom.txt");
    assert(game_equal(g3, g3_loaded, true));
    game_delete(g3);
    game_delete(g3_loaded);

    // Test 4: Test with wrapping option
    game g4 = game_new_empty_ext(4, 4, true);
    game_set_piece_shape(g4, 0, 0, ENDPOINT);
    game_set_piece_orientation(g4, 0, 0, SOUTH);
    game_save(g4, "test_save_wrapping.txt");
    game g4_loaded = game_load("test_save_wrapping.txt");
    assert(game_equal(g4, g4_loaded, true));
    assert(game_is_wrapping(g4_loaded) == true);
    game_delete(g4);
    game_delete(g4_loaded);

    printf("test_game_save OK\n");
    return EXIT_SUCCESS;
}

int test_game_load() {
    // Test 1: Load default game file
    game g_default = game_default();
    game_save(g_default, "test_default.txt");
    game g_loaded = game_load("test_default.txt");
    assert(g_loaded != NULL);
    assert(game_equal(g_default, g_loaded, true));
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            assert(game_get_piece_shape(g_default, i, j) == game_get_piece_shape(g_loaded, i, j));
            assert(game_get_piece_orientation(g_default, i, j) == game_get_piece_orientation(g_loaded, i, j));
        }
    }
    game_delete(g_default);
    game_delete(g_loaded);

    // Test 2: Load game with different dimensions
    game g_dim = game_new_empty_ext(6, 4, false);
    game_save(g_dim, "test_dimensions.txt");
    game g_dim_loaded = game_load("test_dimensions.txt");
    assert(g_dim_loaded != NULL);
    assert(game_nb_rows(g_dim_loaded) == 6);
    assert(game_nb_cols(g_dim_loaded) == 4);
    assert(game_equal(g_dim, g_dim_loaded, true));
    game_delete(g_dim);
    game_delete(g_dim_loaded);

    // Test 3: Load game with all possible piece shapes
    game g_shapes = game_new_empty_ext(2, 3, false);
    shape shapes[] = {EMPTY, ENDPOINT, SEGMENT, CORNER, TEE, CROSS};
    direction dirs[] = {NORTH, EAST, SOUTH, WEST, NORTH, EAST};
    for (int i = 0; i < 6; i++) {
        game_set_piece_shape(g_shapes, i / 3, i % 3, shapes[i]);
        game_set_piece_orientation(g_shapes, i / 3, i % 3, dirs[i]);
    }
    game_save(g_shapes, "test_shapes.txt");
    game g_shapes_loaded = game_load("test_shapes.txt");
    assert(g_shapes_loaded != NULL);
    assert(game_equal(g_shapes, g_shapes_loaded, true));
    game_delete(g_shapes);
    game_delete(g_shapes_loaded);

    printf("test_game_load OK\n");
    return EXIT_SUCCESS;
}

int run_tools_tests(const char *testname) {
    if (strcmp(testname, "dummy") == 0) {
        return test_dummy();
    } else if (strcmp(testname, "game_get_ajacent_square") == 0) {
        return test_game_get_ajacent_square();
    } else if (strcmp(testname, "game_has_half_edge") == 0) {
        return test_game_has_half_edge();
    } else if (strcmp(testname, "game_check_edge") == 0) {
        return test_game_check_edge();
    } else if (strcmp(testname, "game_is_well_paired") == 0) {
        return test_game_is_well_paired();
    } else if (strcmp(testname, "game_is_connected") == 0) {
        return test_game_is_connected();
    } else if (strcmp(testname, "game_new") == 0) {
        return test_game_new();
    } else if (strcmp(testname, "game_print") == 0) {
        return test_game_print();
    } else if (strcmp(testname, "game_load") == 0) {
        return test_game_load();
    } else if (strcmp(testname, "game_save") == 0) {
        return test_game_save();
    } else {
        return EXIT_FAILURE;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Erreur : aucun argument passé.\n");
        return EXIT_FAILURE;
    }
    return run_tools_tests(argv[1]);
}
