#include "simulation.h"
#include <conio.h>
#include <ctype.h>

void initialiserGrille(TypeCase reserve[LIGNES][COLONNES]) {
    int i, j;

    for (i = 0; i < LIGNES; i++) {
        for (j = 0; j < COLONNES; j++) {
            reserve[i][j] = CASE_LIBRE;
        }
    }
}

int genererDechets(TypeCase reserve[LIGNES][COLONNES], int nbDechets) {
    Point positions[LIGNES * COLONNES];
    Point temp;
    int i, j, k = 0;

    for (i = 0; i < LIGNES; i++) {
        for (j = 0; j < COLONNES; j++) {
            if (reserve[i][j] == CASE_LIBRE) {
                positions[k].x = i;
                positions[k].y = j;
                k++;
            }
        }
    }

    if (nbDechets < 0 || nbDechets > k) {
        return 0;
    }

    for (i = k - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = positions[i];
        positions[i] = positions[j];
        positions[j] = temp;
    }

    for (i = 0; i < nbDechets; i++) {
        reserve[positions[i].x][positions[i].y] = CASE_DECHET_CACHE;
    }

    return 1;
}

void initialiserReserve(TypeCase reserve[LIGNES][COLONNES]) {
    srand((unsigned int)time(NULL));
    initialiserGrille(reserve);

    reserve[0][0] = CASE_CENTRE;
    reserve[1][2] = CASE_OBSTACLE;
    reserve[2][2] = CASE_OBSTACLE;
    reserve[3][5] = CASE_OBSTACLE;
    reserve[4][5] = CASE_OBSTACLE;
    reserve[5][5] = CASE_OBSTACLE;
    reserve[7][3] = CASE_OBSTACLE;
    reserve[7][4] = CASE_OBSTACLE;

    if (!genererDechets(reserve, 3)) {
        printf("Erreur : nombre de dechets invalide.\n");
    }
}

void verifierCollecteOuDepot(t_robot *robot,
                             TypeCase reserve[LIGNES][COLONNES]) {
    if (!robot->robot_charge && reserve[robot->rx][robot->ry] == CASE_DECHET_VISIBLE) {
        reserve[robot->rx][robot->ry] = CASE_LIBRE;
        robot->robot_charge = 1;
    } else if (robot->robot_charge &&
               reserve[robot->rx][robot->ry] == CASE_CENTRE) {
        robot->robot_charge = 0;
    }
}

int deplacerRobotManuel(t_robot *robot, int touche,
                        TypeCase reserve[LIGNES][COLONNES]) {
    int nx = robot->rx;
    int ny = robot->ry;

    switch (touche) {
        case R_HAUT:
            nx--;
            break;
        case R_BAS:
            nx++;
            break;
        case R_GAUCHE:
            ny--;
            break;
        case R_DROITE:
            ny++;
            break;
        default:
            return 0;
    }

    if (nx < 0 || nx >= LIGNES || ny < 0 || ny >= COLONNES ||
        reserve[nx][ny] == CASE_OBSTACLE) {
        return 0;
    }

    robot->rx = nx;
    robot->ry = ny;
    verifierCollecteOuDepot(robot, reserve);
    return 1;
}

/* Rend visibles les dechets caches dans les huit cases autour du drone.
   La case du drone lui-meme n'est pas verifiee. */
void revelerDechetsVoisins(const t_drone *drone,
                           TypeCase reserve[LIGNES][COLONNES]) {
    int decalage_ligne, decalage_colonne;

    for (decalage_ligne = -1; decalage_ligne <= 1; decalage_ligne++) {
        for (decalage_colonne = -1; decalage_colonne <= 1; decalage_colonne++) {
            int ligne = drone->y + decalage_ligne;
            int colonne = drone->x + decalage_colonne;

            if (decalage_ligne == 0 && decalage_colonne == 0) {
                continue;
            }

            if (ligne >= 0 && ligne < LIGNES &&
                colonne >= 0 && colonne < COLONNES &&
                reserve[ligne][colonne] == CASE_DECHET_CACHE) {
                reserve[ligne][colonne] = CASE_DECHET_VISIBLE;
            }
        }
    }
}

int deplacerDroneManuel(t_drone *drone, int touche,
                        TypeCase reserve[LIGNES][COLONNES]) {
    int nx = drone->x;
    int ny = drone->y;

    touche = tolower(touche);
    switch (touche) {
        case D_HAUT:
            ny--;
            break;
        case D_BAS:
            ny++;
            break;
        case D_GAUCHE:
            nx--;
            break;
        case D_DROITE:
            nx++;
            break;
        default:
            return 0;
    }

    if (nx < 0 
        || nx >= LIGNES 
        || ny < 0 
        || ny >= COLONNES 
        || reserve[ny][nx] == CASE_OBSTACLE) {
        return 0;
    }

    drone->x = nx;
    drone->y = ny;
    revelerDechetsVoisins(drone, reserve);
    return 1;
}


int gererClavier(t_robot *robot, t_drone *drone,
                 TypeCase reserve[LIGNES][COLONNES]) {
    int touche;

    if (!_kbhit()) {
        return 0;
    }

    touche = _getch();
    if (touche == 27) {
        return 1;
    }

    if (touche == 'm' || touche == 'M') {
        robot->mode = robot->mode == MODE_AUTO ? MODE_MANUEL : MODE_AUTO;
        return 2;
    }

    if (touche == 0 || touche == 224) {
        touche = _getch();
        if (robot->mode != MODE_MANUEL) {
            return 0;
        }
        return deplacerRobotManuel(robot, touche, reserve) ? 2 : 0;
    }

    return deplacerDroneManuel(drone, touche, reserve) ? 2 : 0;
}

int trouverCiblePlusProche(int sx, int sy, TypeCase type_cible,
                           int *cx, int *cy,
                           TypeCase reserve[LIGNES][COLONNES]) {
    int i, j;
    int trouve = 0;
    int meilleure_dist = LIGNES * COLONNES;

    for (i = 0; i < LIGNES; i++) {
        for (j = 0; j < COLONNES; j++) {
            if (reserve[i][j] == type_cible) {
                int dx = sx - i;
                int dy = sy - j;
                int distance;

                if (dx < 0) dx = -dx;
                if (dy < 0) dy = -dy;
                distance = dx + dy;

                if (distance < meilleure_dist) {
                    meilleure_dist = distance;
                    *cx = i;
                    *cy = j;
                    trouve = 1;
                }
            }
        }
    }

    return trouve;
}

int deplacerRobotAuto(t_robot *robot,
                      TypeCase reserve[LIGNES][COLONNES]) {
    int cx = -1;
    int cy = -1;
    int nx = robot->rx;
    int ny = robot->ry;
    int dx;
    int dy;
    TypeCase cible = robot->robot_charge ? CASE_CENTRE : CASE_DECHET_VISIBLE;

    if (!trouverCiblePlusProche(robot->rx, robot->ry, cible,
                                &cx, &cy, reserve)) {
        return 0;
    }
    dx = cx - robot->rx;
    dy = cy - robot->ry;

    if (dx != 0) {
        nx += dx > 0 ? 1 : -1;
    } else if (dy != 0) {
        ny += dy > 0 ? 1 : -1;
    } else {
        return 0;
    }

    if (nx < 0 || nx >= LIGNES || ny < 0 || ny >= COLONNES ||
        reserve[nx][ny] == CASE_OBSTACLE) {
        nx = robot->rx;
        ny = robot->ry;

        if (dy != 0) {
            ny += dy > 0 ? 1 : -1;
        } else if (dx != 0) {
            nx += dx > 0 ? 1 : -1;
        }
    }

    if (nx < 0 || nx >= LIGNES || ny < 0 || ny >= COLONNES ||
        reserve[nx][ny] == CASE_OBSTACLE) {
        return 0;
    }

    robot->rx = nx;
    robot->ry = ny;
    verifierCollecteOuDepot(robot, reserve);
    return 1;
}
