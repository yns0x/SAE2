#pragma once

/**
 * @file orders.h
 * @brief Gestion des ordres donnés aux animaux (KI, LO, SO...).
 */

#define MAX_ORDRES 10 /**< Nombre maximum de types d'ordres configurables */

/**
 * @enum TypeOrdre
 * @brief Identifiants pour chaque type d'ordre possible avec INCONNU pour un ordre non-reconnus.
 * Cette manière permet de manipuler des int plutôt que des chaînes de caractères.
 */
typedef enum {
    ORDRE_KI, ORDRE_LO,ORDRE_SO,ORDRE_NI,ORDRE_MA, ORDRE_INCONNU
} TypeOrdre;

/**
 * @brief Charge la liste des codes d'ordres depuis la configuration.
 * @param nom_fichier Le chemin du fichier de configuration.
 */
void charger_commandes(const char* nom_fichier);

/**
 * @brief Convertit une chaîne de caractères en TypeOrdre.
 * @param code La chaîne de 2 caractères représentant l'ordre (ex: "KI").
 * @return Le TypeOrdre correspondant.
 */
TypeOrdre decoder_ordre(const char* code);

/**
 * @brief Récupère le code textuel d'un ordre (pour l'affichage).
 * @param index L'index de l'ordre.
 * @return La chaîne de caractères (ex: "KI"), NULL si l'index est invalide.
 */
const char* get_code_ordre(int index);

/**
 * @brief Récupère le nombre total d'ordres chargés.
 * @return Le nombre d'ordres.
 */
int get_nb_ordres(void);