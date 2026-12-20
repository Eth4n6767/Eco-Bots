#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#include "Simulation/simulation.h"
#include "Affichage/affichage.h"

int main(void) {
    TypeCase reserve[LIGNES][COLONNES];
    int quitter = 0;
    t_robot robots[] = {
        {0, LIGNES - 1, MODE_MANUEL, 0},
        {COLONNES - 1, LIGNES - 1, MODE_MANUEL, 0},
        {COLONNES - 1, 0, MODE_MANUEL, 0}};
    int nb_robots = sizeof(robots) / sizeof(robots[0]);
    int robot_selectionne = 0;
    int i;

    t_drone drone = {COLONNES / 2, LIGNES / 2, 0};

    system("cls");
    initialiserReserve(reserve, NB_OBSTACLES_DEFAUT, robots, nb_robots, &drone);
    revelerDechetsVoisins(&drone, reserve);
    afficherInterfaceAvecDrone(robots, nb_robots, robot_selectionne, drone, "Pret", reserve);

    while (!quitter) {
        int evenement = gererClavier(robots, nb_robots, &robot_selectionne,
                                     &drone, reserve);

        if (evenement == 1) {
            quitter = 1;
        } else if (evenement == 2) {
            afficherInterfaceAvecDrone(robots, nb_robots, robot_selectionne, drone,
                                       "Deplacement manuel", reserve);
        } else if (evenement == 3) {
            afficherInterfaceAvecDrone(robots, nb_robots, robot_selectionne, drone,
                                       "Changement de robot", reserve);
        }

        for (i = 0; i < nb_robots; i++) {
            if (robots[i].mode == MODE_AUTO &&
                deplacerRobotAuto(robots, nb_robots, i, reserve)) {
                afficherInterfaceAvecDrone(robots, nb_robots, robot_selectionne, drone,
                                           "Deplacement automatique...", reserve);
            }
        }

        Sleep(250);
    }

    return 0;
}
