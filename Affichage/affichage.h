#ifndef AFFICHAGE_H_INCLUDED
#define AFFICHAGE_H_INCLUDED

#include "../Simulation/simulation.h"

void afficherGrille(t_robot robot, TypeCase reserve[LIGNES][COLONNES]);
void afficherGrilleAvecDrone(t_robot robot, t_drone drone,
                             TypeCase reserve[LIGNES][COLONNES]);
void afficherInterface(t_robot robot, const char *message,
                       TypeCase reserve[LIGNES][COLONNES]);
void afficherInterfaceAvecDrone(t_robot robot, t_drone drone,
                                const char *message,
                                TypeCase reserve[LIGNES][COLONNES]);

#endif
