#pragma once
#include <stdbool.h>
#include "animaux.h"

enum {
    HAUTEUR_PODIUM = MAX_ANIMAUX,
    MAX_SITUATIONS = 200, /**< Estimation large du nombre de permutations */
    MAX_CARTES = 500      /**< Taille maximale du paquet de cartes */
};

/**
 * @struct Podium
 * @brief Représente un podium (pile d'animaux).
 */
typedef struct {
    int animaux[HAUTEUR_PODIUM]; /**< Indices des animaux (0 = Bas de la pile) */
    int nb_animaux;              /**< Nombre d'animaux sur ce podium */
} Podium;

/**
 * @struct Situation
 * @brief Représente l'état complet du jeu à un instant T (2 podiums).
 */
typedef struct {
    Podium bleu;  /**< Podium de gauche (Bleu) */
    Podium rouge; /**< Podium de droite (Rouge) */
} Situation;

/**
 * @struct Carte
 * @brief Une carte de jeu : situation de départ et situation à atteindre.
 */
typedef struct {
    Situation depart;
    Situation arrivee;
} Carte;

/** @brief Tableau stockant toutes les situations générées par l'algorithme de Heap. */
extern Situation g_situations_possibles[MAX_SITUATIONS];
/** @brief Nombre de situations trouvées. */
extern int g_nb_situations;

/**
 * @brief Génère toutes les configurations possibles des animaux sur les podiums.
 *
 * Utilise l'algorithme de Heap pour les permutations et génère les coupures
 * pour répartir les animaux entre les deux podiums.
 *
 * @param nb_animaux Le nombre d'animaux en jeu.
 */
void generer_toutes_situations(int nb_animaux);

/**
 * @brief Mélange un paquet de cartes de manière aléatoire.
 *
 * Utilise l'algorithme de Fisher-Yates (Knuth Shuffle).
 *
 * @param paquet Le tableau de cartes à mélanger.
 * @param n Le nombre de cartes.
 */
void melanger_cartes(Carte* paquet, int n);

/**
 * @brief Compare deux situations pour savoir si elles sont identiques.
 * @param s1 Première situation.
 * @param s2 Deuxième situation.
 * @return true si identiques, false sinon.
 */
bool comparer_situations(const Situation* s1, const Situation* s2);

/**
 * @brief Affiche graphiquement un duel (Départ ==> Arrivée).
 * Respecte le formatage strict du sujet (espaces).
 */
void afficher_duel(const Situation* depart, const Situation* arrivee);