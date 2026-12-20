#include <stdio.h>
#include <windows.h>

#include "affichage.h"

static void afficherGrilleInterne(t_robot robot, const t_drone *drone,
                                  TypeCase reserve[LIGNES][COLONNES]) {
    int i, j;

    for (i = 0; i < LIGNES; i++) {
        for (j = 0; j < COLONNES; j++) {
            char symbole;

            if (drone != NULL && i == drone->y && j == drone->x) {
                symbole = 'O';
            } else if (i == robot.rx && j == robot.ry) {
                symbole = 'R';
            } else {
                switch (reserve[i][j]) {
                    case CASE_DECHET_CACHE:
                        symbole = '?';
                        break;
                    case CASE_DECHET_VISIBLE:
                        symbole = 'D';
                        break;
                    case CASE_OBSTACLE:
                        symbole = '#';
                        break;
                    case CASE_CENTRE:
                        symbole = 'C';
                        break;
                    case CASE_LIBRE:
                    default:
                        symbole = '.';
                        break;
                }
            }
            printf("%c ", symbole);
        }
        printf("\n");
    }
}

void afficherGrille(t_robot robot, TypeCase reserve[LIGNES][COLONNES]) {
    afficherGrilleInterne(robot, NULL, reserve);
}

void afficherGrilleAvecDrone(t_robot robot, t_drone drone,
                             TypeCase reserve[LIGNES][COLONNES]) {
    afficherGrilleInterne(robot, &drone, reserve);
}

void afficherInterface(t_robot robot, const char *message, TypeCase reserve[LIGNES][COLONNES]) {
    afficherInterfaceAvecDrone(robot, (t_drone){-1, -1, 0}, message, reserve);
}

void afficherInterfaceAvecDrone(t_robot robot, t_drone drone,
                                const char *message,
                                TypeCase reserve[LIGNES][COLONNES]) {
    CONSOLE_CURSOR_INFO curseur;
    COORD origine = {0, 0};

    curseur.dwSize = 1;
    curseur.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &curseur);
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), origine);

    printf("=== RESERVE DU ROBOT                         \n");
    printf("Mode : %-6s | Charge : %-6s | Position : (%2d, %2d)       \n",
           robot.mode == MODE_AUTO ? "AUTO" : "MANUEL",
           robot.robot_charge ? "DECHET" : "VIDE",
           robot.rx, robot.ry);

    afficherGrilleAvecDrone(robot, drone, reserve);

    printf("\nR : Robot  D : Drone ou dechet  # : Obstacle  C : Centre  . : Libre\n");
    printf("[M] Mode  [Fleches] Robot  [ZQSD] Drone  [Echap] Quitter\n");
    printf("Etat : %-64.64s\n", message);
    fflush(stdout);
}
