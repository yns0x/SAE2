#pragma once

/**
 * @file animals.h
 * @brief Gestion des animaux du cirque (Chargement et Stockage).
 */

enum {
    MAX_ANIMAUX = 5,   /**< Nombre maximum d'animaux gérés */
    TAILLE_NOM = 50    /**< Taille maximale du nom d'un animal */
};

/**
 * @struct Animal
 * @brief Représente un animal du cirque.
 */
typedef struct {
    char nom[TAILLE_NOM]; /**< Le nom de l'animal (ex: LION) */
} Animal;

/** @brief Tableau global stockant les animaux disponibles. */
extern Animal g_animaux[MAX_ANIMAUX];

/** @brief Nombre réel d'animaux chargés. */
extern int g_nb_animaux;

/**
 * @brief Charge la liste des animaux depuis le fichier de configuration.
 *
 * Lit la ligne commençant par "ANIMAUX" dans le fichier spécifié
 * et remplit le tableau global g_animaux.
 *
 * @param nom_fichier Le chemin du fichier de configuration (.cfg).
 */
void charger_animaux(const char* nom_fichier);