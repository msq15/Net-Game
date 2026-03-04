// game_random.c for the game_random executable

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <assert.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

int main(int argc, char *argv[]) {
    // Vérification du nombre d'arguments.
    // On attend au minimum 7 arguments (le nom du programme + 6 paramètres)
    // et un 8ème optionnel pour le nom du fichier de sauvegarde.
    if (argc < 7 + 1) {
        fprintf(stderr, "Usage: %s <nb_rows> <nb_cols> <wrapping> <nb_empty> <nb_extra> <shuffle> [<filename>]\n", argv[0]);
        return EXIT_FAILURE;
    }
    // Lire les arguments
    uint nb_rows = atoi(argv[1]);
    uint nb_cols = atoi(argv[2]);
    bool wrapping = (strcmp(argv[3], "true") == 0);
    uint nb_empty = atoi(argv[4]);
    uint nb_extra = atoi(argv[5]);
    bool shuffle  = (strcmp(argv[6], "true") == 0);

    char *filename = NULL;
    if (argc >= 8) {
        filename = argv[7];
    }

    // Initialisation du générateur de nombres aléatoires.
    // En production, on utilise time(NULL) pour avoir une graine différente à chaque exécution.
    srand(time(NULL));

    // Génération du jeu aléatoire en appelant la fonction game_random().
    game g = game_random(nb_rows, nb_cols, wrapping, nb_empty, nb_extra);
    if (!g) {
        fprintf(stderr, "Erreur lors de la génération du jeu.\n");
        return EXIT_FAILURE;
    }

    // Mélange des orientations si l'argument shuffle est true.
    if (shuffle) {
    game_shuffle_orientation(g);
    }

    // Affichage du jeu dans le terminal.
    game_print(g);

    // Sauvegarde du jeu dans un fichier si un nom de fichier est fourni.
    if (filename) {
        game_save(g, filename);
        printf("Jeu sauvegardé dans le fichier %s\n", filename);
    }

    // Libération des ressources
    game_delete(g);

    return EXIT_SUCCESS;
}
