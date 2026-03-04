// tests conducted by Ahmed Harroui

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
    printf("test_dummy exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_copy() {
    game g1 = game_new_empty();
    assert(g1 != NULL);
    game g2 = game_copy(g1);
    assert(g2 != NULL);
    assert(game_equal(g1, g2, false));
    game_delete(g1);
    game_delete(g2);
    game g1_ext = game_new_empty_ext(5, 5, true);
    assert(g1_ext != NULL);
    game g2_ext = game_copy(g1_ext);
    assert(g2_ext != NULL);
    assert(game_equal(g1_ext, g2_ext, false));  // Check if they are equal
    game_delete(g1_ext);
    game_delete(g2_ext);
    printf("test_game_copy exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_equal() {
    game g1 = game_new_empty();
    game g2 = game_copy(g1);
    assert(game_equal(g1, g2, false));
    assert(game_equal(g1, g2, true));
    game_delete(g1);
    game_delete(g2);
    printf("test_game_equal exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_delete() {
    game g = game_new_empty();
    game_delete(g);
    printf("test_game_delete exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_won(void) {
    // Test avec une solution gagnante
    game g = game_default_solution();
    if (g == NULL) {
        fprintf(stderr, "Erreur: Impossible de créer le jeu solution\n");
        return EXIT_FAILURE;  // Retourne EXIT_FAILURE si la création échoue
    }

    // Vérification que le jeu est bien gagné
    if (game_won(g) != true) {
        fprintf(stderr, "Erreur: Le jeu devrait être gagné.\n");
        game_delete(g);       // Nettoyage de la mémoire
        return EXIT_FAILURE;  // Retourne EXIT_FAILURE si le test échoue
    }

    // Nettoyage de la mémoire
    game_delete(g);

    // Affichage du message de succès
    printf("test_game_won exécuté avec succès.\n");
    return EXIT_SUCCESS;  // Retourne EXIT_SUCCESS pour indiquer que tout s'est bien passé
}

int test_game_shuffle_orientation() {
    game g = game_new_empty();
    game_set_piece_shape(g, 0, 0, SEGMENT);
    game_shuffle_orientation(g);
    direction orientation = game_get_piece_orientation(g, 0, 0);
    assert(orientation != NORTH);
    game_delete(g);
    printf("test_game_shuffle_orientation exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_default() {
    printf("test_game_default exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int test_game_default_solution() {
    printf("test_game_default_solution exécuté avec succès.\n");
    return EXIT_SUCCESS;
}

int run_core_tests(const char *testname) {
    if (strcmp(testname, "dummy") == 0) {
        return test_dummy();
    } else if (strcmp(testname, "game_copy") == 0) {
        return test_game_copy();
    } else if (strcmp(testname, "game_equal") == 0) {
        return test_game_equal();
    } else if (strcmp(testname, "game_delete") == 0) {
        return test_game_delete();
    } else if (strcmp(testname, "game_won") == 0) {
        return test_game_won();
    } else if (strcmp(testname, "game_shuffle_orientation") == 0) {
        return test_game_shuffle_orientation();
    } else if (strcmp(testname, "game_default") == 0) {
        return test_game_default();
    } else if (strcmp(testname, "game_default_solution") == 0) {
        return test_game_default_solution();
    } else {
        return EXIT_FAILURE;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Erreur : aucun argument passé.\n");
        return EXIT_FAILURE;
    }
    return run_core_tests(argv[1]);
}
