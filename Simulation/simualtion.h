#ifndef SIMULATION_H_INCLUDED
#define SIMULATION_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//Dimensions de la grille
#define NB_LIGNES 10
#define NB_COLONNES 10
#define NB_CASES (NB_LIGNES * NB_COLONNES)

//Types de cases 
typedef enum {
    CASE_VIDE,
    CASE_DECHET
} TypeCase;

//Structure representant une position 
typedef struct {
    int ligne;
    int colonne;
} Position;

#endif