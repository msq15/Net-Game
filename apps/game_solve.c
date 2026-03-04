// game_solve.c for the game_solve executable

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "game.h"
#include "game_tools.h"
#include "game_aux.h"

int main(int argc, char *argv[]) {
    // Vérification du nombre d'arguments
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <option> <input> [<output>]\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Récupération des arguments
    // option : "-s" pour résoudre, "-c" pour compter les solutions
    char *option = argv[1];
    char *input_filename = argv[2];
    char *output_filename = (argc >= 4) ? argv[3] : NULL;

    // Chargement de l'instance du jeu à partir du fichier d'entrée
    game g = game_load(input_filename);
    if (g == NULL) {
        fprintf(stderr, "Erreur : Impossible de charger l'instance du jeu depuis '%s'\n", input_filename);
        return EXIT_FAILURE;
    }

    // Traitement selon l'option choisie
    if (strcmp(option, "-s") == 0) {
        // Option -s : Chercher une solution (première trouvée)
        if (game_solve(g)) {
            // Solution trouvée
            if (output_filename != NULL) {
                // Sauvegarde de la solution dans le fichier de sortie
                game_save(g, output_filename);
            } else {
                // Affichage de la solution sur la sortie standard
                game_print(g);
            }
        } else {
            // Aucune solution trouvée
            fprintf(stderr, "Aucune solution n'a été trouvée pour l'instance '%s'.\n", input_filename);
            game_delete(g);
            return EXIT_FAILURE;
        }
    } else if (strcmp(option, "-c") == 0) {
        // Option -c : Compter le nombre total de solutions possibles
        uint nb_solutions = game_nb_solutions(g);
        if (output_filename != NULL) {
            FILE *fp = fopen(output_filename, "w");
            if (fp == NULL) {
                fprintf(stderr, "Erreur : Impossible d'ouvrir '%s' en écriture.\n", output_filename);
                game_delete(g);
                return EXIT_FAILURE;
            }
            fprintf(fp, "%u\n", nb_solutions);
            fclose(fp);
        } else {
            printf("%u\n", nb_solutions);
        }
    } else {
        // Option invalide
        fprintf(stderr, "Option invalide '%s'. Utilisez -s pour résoudre ou -c pour compter les solutions.\n", option);
        game_delete(g);
        return EXIT_FAILURE;
    }

    // Libération des ressources et fin du programme
    game_delete(g);
    return EXIT_SUCCESS;
}
