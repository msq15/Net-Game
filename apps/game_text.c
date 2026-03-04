// game_text.c for the game_text executable

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_private.h"
#include "game_tools.h"

int main(int argc, char *argv[]) {
    game g;

    // Chargement du jeu depuis un fichier ou création d'un jeu par défaut
    if (argc > 1) {
        g = game_load(argv[1]);
    } else {
        g = game_default();
    }

    char input[100];
    int i, j;

    while (!game_won(g)) {
        game_print(g);
        printf("Entrez une commande (h pour aide) : ");

        if (!fgets(input, sizeof(input), stdin)) {
            continue;
        }

        char c = input[0];
        switch (c) {
        case 'h':
            print_help();
            break;
        case 'r':
            game_reset_orientation(g);
            game_shuffle_orientation(g);
            break;
        case 'q':
            game_print(g);
            printf("shame\n");
            game_delete(g);
            return EXIT_SUCCESS;
        case 'c':
        case 'a':
            if (sscanf(input + 2, "%d %d", &i, &j) == 2) {
                if (i >= 0 && i < game_nb_rows(g) && j >= 0 && j < game_nb_cols(g)) {
                    game_play_move(g, i, j, (c == 'c') ? 1 : -1);
                }
            }
            break;
        case 'z':
            game_undo(g);
            break;
        case 'y':
            game_redo(g);
            break;
        case 's': {  // Sauvegarde
            char *filename = input + 2;
            filename[strcspn(filename, "\n")] = '\0';
            game_save(g, filename);
            printf("Game saved to %s\n", filename);
            break;
        }
        case 'l': {  // Chargement d'un fichier
            char *filename = input + 2;
            filename[strcspn(filename, "\n")] = '\0';

            game new_game = game_load(filename);
            if (!new_game) {
                printf("Erreur lors du chargement du fichier %s\n", filename);
            } else {
                game_delete(g);  // Libération de l'ancien jeu
                g = new_game;
                printf("Game loaded from %s\n", filename);
            }
            break;
        }
        case 'n': {
            uint solutions = game_nb_solutions(g);
            printf("Nombre total de solutions : %u\n", solutions);
            break;
        }
        case 'v': {
            if (game_solve(g)) {
                printf("Solution trouvée !\n");
                game_print(g);  // Afficher le jeu résolu
            } else {
                printf("Aucune solution trouvée.\n");
            }
            break;
        }
        }
    }

    game_print(g);
    printf("congratulation\n");
    game_delete(g);
    return EXIT_SUCCESS;
}
