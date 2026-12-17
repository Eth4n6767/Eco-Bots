#include "affichage.h"
#include "simulation.c"

void afficherSimulation(Simulation sim) {
    afficherScores(sim);
    afficherGrille(sim);
    afficherLegende();
}

void afficherScores(Simulation sim) {
    couleur(15, 0); // Blanc sur fond noir
    printf("============================================================\n");
    printf("   ECOBOTS - SURVEILLANCE ET NETTOYAGE DE LA RESERVE        \n");
    printf("============================================================\n");
    printf("  Dechets collectes (Score) : %d\n", sim.dechets_collectes);
    printf("  Chargement du robot       : %d / %d\n", sim.robot.chargement, sim.robot.capacite_max);
    printf("============================================================\n\n");
}

void afficherGrille(Simulation sim) {
    int i, j;

    for (i = 0; i < LIGNES; i++) {
        printf("  "); // Marge à gauche pour centrer un peu
        for (j = 0; j < COLONNES; j++) {
           
            // 1. Priorité d'affichage : Le Drone (il vole au-dessus de tout)
            if (sim.drone.x == j && sim.drone.y == i) {
                couleur(11, 0); // Cyan clair
                printf("D ");
            }
            // 2. Ensuite le Robot
            else if (sim.robot.x == j && sim.robot.y == i) {
                couleur(14, 0); // Jaune
                printf("R ");
            }
            // 3. Sinon, on regarde le contenu de la case
            else {
                if (sim.grille[i][j].terrain == OBSTACLE) {
                    couleur(8, 0);  // Gris foncé
                    printf("# ");
                }
                else if (sim.grille[i][j].terrain == CENTRE_COLLECTE) {
                    couleur(10, 0); // Vert clair
                    printf("C ");
                }
                else if (sim.grille[i][j].dechet == DETECTE) {
                    couleur(12, 0); // Rouge clair (visible car détecté par le drone)
                    printf("! ");
                }
                else if (sim.grille[i][j].dechet == CACHE) {
                    // Un déchet caché ressemble à une case libre tant que le drone ne l'a pas vu !
                    
                    couleur(7, 0);
                    printf(". ");
                }
                else {
                    // Case libre vide
                    couleur(7, 0);  // Gris clair / Blanc
                    printf(". ");
                }
            }
        }
        printf("\n"); // Retour à la ligne à la fin de chaque rangée de la grille
    }
    couleur(15, 0); // On remet la couleur par défaut
    printf("\n");
}

void afficherLegende() {
    printf("----------------------- LEGENDE & COMMANDES -----------------------\n");
    printf("  [D] Drone       [R] Robot       [C] Centre de collecte\n");
    printf("  [#] Obstacle    [!] Dechet detecte    [.] Zone libre\n");
    printf("-------------------------------------------------------------------\n");
    printf("  Drone : Z/Q/S/D   |   Robot : I/J/K/L   |   Quitter : ECHAP\n");
    printf("-------------------------------------------------------------------\n");
}
