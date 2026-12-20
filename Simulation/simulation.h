#ifndef SIMULATION_H_INCLUDED
#define SIMULATION_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LIGNES 20
#define COLONNES 20
#define NB_OBSTACLES_DEFAUT ((LIGNES * COLONNES) / (LIGNES + COLONNES))

typedef enum {
    CASE_LIBRE,
    CASE_DECHET_VISIBLE,
    CASE_DECHET_CACHE,
    CASE_OBSTACLE,
    CASE_CENTRE
} TypeCase;

typedef enum {
    R_HAUT = 72,
    R_BAS = 80,
    R_GAUCHE = 75,
    R_DROITE = 77
} Direction_Robot;

typedef enum {
    MODE_MANUEL,
    MODE_AUTO
} ModeRobot;

typedef struct Robot{
    int rx, ry;
    int mode;
    int robot_charge;
} t_robot;



typedef struct {
    int x;
    int y;
} Point;

typedef struct Drone{
    int x, y;
    int drone_charge;
} t_drone;

typedef enum {
    D_HAUT = 'z',
    D_BAS = 's',
    D_GAUCHE = 'q',
    D_DROITE = 'd'
} Direction_Drone;



void initialiserReserve(TypeCase reserve[LIGNES][COLONNES], int nb_obstacles,
                        t_robot robots[], int nb_robots, const t_drone *drone);
int grilleEstConnexe(TypeCase reserve[LIGNES][COLONNES]);
int placerObstacles(TypeCase reserve[LIGNES][COLONNES], int nb_obstacles,
                    t_robot robots[], int nb_robots, const t_drone *drone);
void initialiserGrille(TypeCase reserve[LIGNES][COLONNES]);
int genererDechets(TypeCase reserve[LIGNES][COLONNES], int nbDechets);
void verifierCollecteOuDepot(t_robot *robot, TypeCase reserve[LIGNES][COLONNES]);
int trouverRobotSurCase(t_robot robots[], int nb_robots, int ligne, int colonne);
int caseAccessibleRobot(t_robot robots[], int nb_robots, int ligne, int colonne, TypeCase reserve[LIGNES][COLONNES]);
int deplacerRobotManuel(t_robot robots[], int nb_robots, int indice_robot, int touche, TypeCase reserve[LIGNES][COLONNES]);
void revelerDechetsVoisins(const t_drone *drone, TypeCase reserve[LIGNES][COLONNES]);
int deplacerDroneManuel(t_drone *drone, int touche, TypeCase reserve[LIGNES][COLONNES]);
int gererClavier(t_robot robots[], int nb_robots, int *robot_selectionne, t_drone *drone, TypeCase reserve[LIGNES][COLONNES]);
int trouverCiblePlusProche(int sx, int sy, TypeCase type_cible, int *cx, int *cy, TypeCase reserve[LIGNES][COLONNES]);
int deplacerRobotAuto(t_robot robots[], int nb_robots, int indice_robot, TypeCase reserve[LIGNES][COLONNES]);

#endif
