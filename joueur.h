#pragma once
#include <stdbool.h>
#include "animaux.h"

/**
 * @struct Joueur
 * @brief Informations sur un joueur.
 */
typedef struct {
    char nom[TAILLE_NOM];
    int score;
    bool peut_jouer;
} Joueur;

/**
 * @brief Affiche le tableau des scores à la fin de la partie.
 *
 * @param joueurs Tableau des joueurs.
 * @param nb_joueurs Nombre de joueurs.
 */
void afficher_resultats(Joueur* joueurs, int nb_joueurs);