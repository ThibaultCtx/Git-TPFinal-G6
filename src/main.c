/*
 * Game of Life — programme principal
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "grid.h"
#include "rules.h"
#include "display.h"

static int runSimulation(Cell **grid, int *generation)
{
    int steps;

    do {
        steps = askInt("Nombre de générations (1 à 1000) : ");
        if (feof(stdin)) {
            return 1;
        }
        if (steps < 1 || steps > 1000) {
            printf("Veuillez entrer un nombre entre 1 et 1000.\n");
        }
    } while (steps < 1 || steps > 1000);

    for (int step = 0; step < steps; step++) {
        Cell **previous = copyGrid(grid);
        if (previous == NULL) {
            return -1;
        }

        if (nextGeneration(grid) != 0) {
            freeGrid(previous);
            return -1;
        }

        (*generation)++;
        printGrid(grid, *generation);

        if (countAliveCells(grid) == 0) {
            printf("Population éteinte à la génération %d.\n", *generation);
            freeGrid(previous);
            break;
        }

        if (gridsAreEqual(previous, grid)) {
            printf("Population stable depuis la génération %d.\n", *generation - 1);
            freeGrid(previous);
            break;
        }

        freeGrid(previous);
    }

    return 0;
}

int main(void)
{
    srand((unsigned int) time(NULL));

    Cell **grid = createRandomGrid();
    if (grid == NULL) {
        fprintf(stderr, "Erreur : impossible d'allouer la grille.\n");
        return EXIT_FAILURE;
    }

    int generation = 0;
    int option = -1;

    printGrid(grid, generation);

    while (option != 0) {
        printMenu();
        option = askInt("Votre choix : ");

        switch (option) {
            case 0:
                printf("Au revoir !\n");
                break;
            case 1:
                if (nextGeneration(grid) != 0) {
                    fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                    option = 0;
                    break;
                }
                generation++;
                printGrid(grid, generation);
                break;
            case 2: {
                int status = runSimulation(grid, &generation);
                if (status < 0) {
                    fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                    option = 0;
                } else if (status > 0) {
                    option = 0;
                }
                break;
            }
            default:
                printf("Option inconnue.\n");
                break;
        }
    }

    freeGrid(grid);
    return EXIT_SUCCESS;
}
