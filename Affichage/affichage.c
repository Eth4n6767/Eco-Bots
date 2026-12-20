#include <stdio.h>
#include <windows.h>

#include "affichage.h"

static void afficherGrilleInterne(t_robot robots[], int nb_robots, const t_drone *drone,
                                  TypeCase reserve[LIGNES][COLONNES]) {
    int i, j;

    for (i = 0; i < LIGNES; i++) {
        for (j = 0; j < COLONNES; j++) {
            char symbole;
            int indice_robot = trouverRobotSurCase(robots, nb_robots, i, j);

            if (drone != NULL && i == drone->y && j == drone->x) {
                symbole = 'O';
            } else if (indice_robot != -1) {
                symbole = (char)('1' + indice_robot);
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

void afficherGrille(t_robot robots[], int nb_robots, TypeCase reserve[LIGNES][COLONNES]) {
    afficherGrilleInterne(robots, nb_robots, NULL, reserve);
}

void afficherGrilleAvecDrone(t_robot robots[], int nb_robots, t_drone drone,
                             TypeCase reserve[LIGNES][COLONNES]) {
    afficherGrilleInterne(robots, nb_robots, &drone, reserve);
}

void afficherInterface(t_robot robots[], int nb_robots, int robot_selectionne,
                       const char *message, TypeCase reserve[LIGNES][COLONNES]) {
    afficherInterfaceAvecDrone(robots, nb_robots, robot_selectionne,
                               (t_drone){-1, -1, 0}, message, reserve);
}

void afficherInterfaceAvecDrone(t_robot robots[], int nb_robots, int robot_selectionne,
                                t_drone drone, const char *message,
                                TypeCase reserve[LIGNES][COLONNES]) {
    const t_robot *robot = &robots[robot_selectionne];
    CONSOLE_CURSOR_INFO curseur;
    COORD origine = {0, 0};

    curseur.dwSize = 1;
    curseur.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &curseur);
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), origine);

    printf("=== RESERVE DU ROBOT                         \n");
    printf("Robot : %d | Mode : %-6s | Charge : %-6s | Position : (%2d, %2d)       \n",
           robot_selectionne + 1,
           robot->mode == MODE_AUTO ? "AUTO" : "MANUEL",
           robot->robot_charge ? "DECHET" : "VIDE",
           robot->rx, robot->ry);

    afficherGrilleAvecDrone(robots, nb_robots, drone, reserve);

    printf("\n1-%d : Robots  D : Drone ou dechet  # : Obstacle  C : Centre  . : Libre\n", nb_robots);
    printf("[R] Robot suivant  [M] Mode  [Fleches] Robot  [ZQSD] Drone  [Echap] Quitter\n");
    printf("Etat : %-64.64s\n", message);
    fflush(stdout);
}
