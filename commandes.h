#pragma once
#include "cartes.h"    // Pour les structures Podium et Situation
#include "ordre.h"   // Pour TypeOrdre

/**
 * @brief Ajoute un animal au sommet d'un podium (Empiler).
 * @param p Le podium cible.
 * @param id_animal L'identifiant de l'animal.
 */
void empiler(Podium* p, int id_animal);

/**
 * @brief Retire l'animal au sommet d'un podium (Dépiler).
 * @param p Le podium cible.
 * @return L'identifiant de l'animal retiré.
 */
int depiler(Podium* p);

/**
 * @brief Exécute un ordre spécifique sur une situation donnée.
 *
 * Modifie la situation en place selon l'ordre (KI, LO, etc.).
 *
 * @param s Pointeur vers la situation à modifier.
 * @param ordre L'ordre à exécuter (enum).
 */
void executer_ordre(Situation* s, TypeOrdre ordre);