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

/* Remplit positions avec toutes les cases libres, dans un ordre aleatoire
   (x = ligne, y = colonne). Renvoie le nombre de cases libres. */
static int melangerCasesLibres(TypeCase reserve[LIGNES][COLONNES],
                               Point positions[LIGNES * COLONNES]) {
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

    for (i = k - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = positions[i];
        positions[i] = positions[j];
        positions[j] = temp;
    }

    return k;
}

int genererDechets(TypeCase reserve[LIGNES][COLONNES], int nbDechets) {
    Point positions[LIGNES * COLONNES];
    int i;
    int nb_libres = melangerCasesLibres(reserve, positions);

    if (nbDechets < 0 || nbDechets > nb_libres) {
        return 0;
    }

    for (i = 0; i < nbDechets; i++) {
        reserve[positions[i].x][positions[i].y] = CASE_DECHET_CACHE;
    }

    return 1;
}

/* Renvoie 1 si toutes les cases sans obstacle communiquent entre elles.
   Parcourt la grille de proche en proche a partir d'une case sans obstacle. */
int grilleEstConnexe(TypeCase reserve[LIGNES][COLONNES]) {
    static const Point directions[4] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    Point file[LIGNES * COLONNES];
    int visitee[LIGNES][COLONNES] = {{0}};
    int i, j, debut = 0, fin = 0, nb_sans_obstacle = 0;

    for (i = 0; i < LIGNES; i++) {
        for (j = 0; j < COLONNES; j++) {
            if (reserve[i][j] != CASE_OBSTACLE) {
                if (nb_sans_obstacle == 0) {
                    file[fin].x = i;
                    file[fin].y = j;
                    fin++;
                    visitee[i][j] = 1;
                }
                nb_sans_obstacle++;
            }
        }
    }

    while (debut < fin) {
        Point position = file[debut++];

        for (i = 0; i < 4; i++) {
            int ligne = position.x + directions[i].x;
            int colonne = position.y + directions[i].y;

            if (ligne >= 0 && ligne < LIGNES &&
                colonne >= 0 && colonne < COLONNES &&
                !visitee[ligne][colonne] &&
                reserve[ligne][colonne] != CASE_OBSTACLE) {
                visitee[ligne][colonne] = 1;
                file[fin].x = ligne;
                file[fin].y = colonne;
                fin++;
            }
        }
    }

    return fin == nb_sans_obstacle;
}

/* Place des obstacles au hasard, jamais sur un robot ni sur le drone, et sans
   jamais isoler une partie de la grille. Renvoie le nombre d'obstacles places. */
int placerObstacles(TypeCase reserve[LIGNES][COLONNES], int nb_obstacles,
                    t_robot robots[], int nb_robots, const t_drone *drone) {
    Point positions[LIGNES * COLONNES];
    int i, nb_places = 0;
    int nb_libres = melangerCasesLibres(reserve, positions);

    for (i = 0; i < nb_libres && nb_places < nb_obstacles; i++) {
        int ligne = positions[i].x;
        int colonne = positions[i].y;

        if (trouverRobotSurCase(robots, nb_robots, ligne, colonne) != -1 ||
            (drone->y == ligne && drone->x == colonne)) {
            continue;
        }

        reserve[ligne][colonne] = CASE_OBSTACLE;
        if (grilleEstConnexe(reserve)) {
            nb_places++;
        } else {
            reserve[ligne][colonne] = CASE_LIBRE;
        }
    }

    return nb_places;
}

void initialiserReserve(TypeCase reserve[LIGNES][COLONNES], int nb_obstacles,
                        t_robot robots[], int nb_robots, const t_drone *drone) {
    srand((unsigned int)time(NULL));
    initialiserGrille(reserve);

    reserve[0][0] = CASE_CENTRE;

    if (placerObstacles(reserve, nb_obstacles, robots, nb_robots, drone) != nb_obstacles) {
        printf("Erreur : nombre d'obstacles invalide.\n");
    }

    if (!genererDechets(reserve, 10)) {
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

/* Renvoie l'indice du premier robot present sur la case, ou -1 s'il n'y en a pas. */
int trouverRobotSurCase(t_robot robots[], int nb_robots,
                        int ligne, int colonne) {
    int indice;

    for (indice = 0; indice < nb_robots; indice++) {
        if (robots[indice].rx == ligne && robots[indice].ry == colonne) {
            return indice;
        }
    }

    return -1;
}

/* Renvoie 1 si un robot peut entrer sur la case : dans la grille,
   sans obstacle et sans autre robot. Le centre accepte plusieurs robots. */
int caseAccessibleRobot(t_robot robots[], int nb_robots, int ligne, int colonne,
                        TypeCase reserve[LIGNES][COLONNES]) {
    return ligne >= 0 && ligne < LIGNES &&
           colonne >= 0 && colonne < COLONNES &&
           reserve[ligne][colonne] != CASE_OBSTACLE &&
           (reserve[ligne][colonne] == CASE_CENTRE ||
            trouverRobotSurCase(robots, nb_robots, ligne, colonne) == -1);
}

int deplacerRobotManuel(t_robot robots[], int nb_robots, int indice_robot,
                        int touche, TypeCase reserve[LIGNES][COLONNES]) {
    t_robot *robot = &robots[indice_robot];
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

    if (!caseAccessibleRobot(robots, nb_robots, nx, ny, reserve)) {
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


/* Renvoie 0 : rien, 1 : quitter, 2 : deplacement ou changement de mode,
   3 : changement du robot selectionne. */
int gererClavier(t_robot robots[], int nb_robots, int *robot_selectionne,
                 t_drone *drone, TypeCase reserve[LIGNES][COLONNES]) {
    t_robot *robot = &robots[*robot_selectionne];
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

    if (touche == 'r' || touche == 'R') {
        *robot_selectionne = (*robot_selectionne + 1) % nb_robots;
        return 3;
    }

    if (touche == 0 || touche == 224) {
        touche = _getch();
        if (robot->mode != MODE_MANUEL) {
            return 0;
        }
        return deplacerRobotManuel(robots, nb_robots, *robot_selectionne,
                                   touche, reserve) ? 2 : 0;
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

int deplacerRobotAuto(t_robot robots[], int nb_robots, int indice_robot,
                      TypeCase reserve[LIGNES][COLONNES]) {
    t_robot *robot = &robots[indice_robot];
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

    if (!caseAccessibleRobot(robots, nb_robots, nx, ny, reserve)) {
        nx = robot->rx;
        ny = robot->ry;

        if (dy != 0) {
            ny += dy > 0 ? 1 : -1;
        } else if (dx != 0) {
            nx += dx > 0 ? 1 : -1;
        }
    }

    if (!caseAccessibleRobot(robots, nb_robots, nx, ny, reserve)) {
        return 0;
    }

    robot->rx = nx;
    robot->ry = ny;
    verifierCollecteOuDepot(robot, reserve);
    return 1;
}
