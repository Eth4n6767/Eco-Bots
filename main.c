#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#include "Simulation/simulation.h"
#include "Affichage/affichage.h"

int main(void) {
    TypeCase reserve[LIGNES][COLONNES];
    int quitter = 0;
    t_robot robot = {5, 5, MODE_MANUEL, 0};
    t_drone drone = {0, 9, 0};

    system("cls");
    initialiserReserve(reserve);
    revelerDechetsVoisins(&drone, reserve);
    afficherInterfaceAvecDrone(robot, drone, "Pret", reserve);

    while (!quitter) {
        int evenement = gererClavier(&robot, &drone, reserve);

        if (evenement == 1) {
            quitter = 1;
        } else if (evenement == 2) {
            afficherInterfaceAvecDrone(robot, drone, "Deplacement manuel", reserve);
        }

        if (robot.mode == MODE_AUTO &&
            deplacerRobotAuto(&robot, reserve)) {
            afficherInterfaceAvecDrone(robot, drone,
                                       "Deplacement automatique...", reserve);
        }

        Sleep(250);
    }

    return 0;
}
