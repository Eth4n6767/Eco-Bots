#include "simualtion.h"

//1. INITIALISATION DE LA GRILLE
void initialiserGrille(TypeCase grille[NB_LIGNES][NB_COLONNES]) {
    int i, j;

    for (i = 0; i < NB_LIGNES; i++) {
        for (j = 0; j < NB_COLONNES; j++) {
            grille[i][j] = CASE_VIDE;
        }
    }
}

//2. APPARITION DES DECHETS
int genererDechets(TypeCase grille[NB_LIGNES][NB_COLONNES], int nbDechets) {
    Position positions[NB_CASES];
    Position temp;
    int i, j, k;

    //Verification du nombre de dechets
    if (nbDechets < 0 || nbDechets > NB_CASES) {
        return 0;
    }

    // Enregistrement de toutes les positions
    k = 0;
    for (i = 0; i < NB_LIGNES; i++) {
        for (j = 0; j < NB_COLONNES; j++) {
            positions[k].ligne = i;
            positions[k].colonne = j;
            k++;
        }
    }

    // Melange aleatoire des positions
    for (i = NB_CASES - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = positions[i];
        positions[i] = positions[j];
        positions[j] = temp;
    }

    //Placement des dechets
    for (i = 0; i < nbDechets; i++) {
        int ligne = positions[i].ligne;
        int colonne = positions[i].colonne;

        grille[ligne][colonne] = CASE_DECHET;
    }

    return 1;
}


// 3. INITIALISATION COMPLETE 

void initialiserJeu(TypeCase grille[NB_LIGNES][NB_COLONNES], int nbDechets) {
    // Initialisation du generateur aleatoire
    srand((unsigned int)time(NULL));

    //Creation d'une grille vide 
    initialiserGrille(grille);

    // Apparition des dechets
    if (!genererDechets(grille, nbDechets)) {
        printf("Erreur : nombre de dechets invalide.");
    }
}
