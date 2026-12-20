#ifndef AFFICHAGE_H_INCLUDED
#define AFFICHAGE_H_INCLUDED

#include "../Simulation/simulation.h"

void afficherGrille(t_robot robots[], int nb_robots, TypeCase reserve[LIGNES][COLONNES]);
void afficherGrilleAvecDrone(t_robot robots[], int nb_robots, t_drone drone,
                             TypeCase reserve[LIGNES][COLONNES]);
void afficherInterface(t_robot robots[], int nb_robots, int robot_selectionne,
                       const char *message, TypeCase reserve[LIGNES][COLONNES]);
void afficherInterfaceAvecDrone(t_robot robots[], int nb_robots, int robot_selectionne,
                                t_drone drone, const char *message,
                                TypeCase reserve[LIGNES][COLONNES]);

#endif
