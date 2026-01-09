#include <stdio.h>
#include "joueur.h"

void afficher_resultats(Joueur* joueurs, int nb_joueurs) {
    for (int i = 0; i < nb_joueurs; i++) {
        printf("%s : %d points\n", joueurs[i].nom, joueurs[i].score);
    }
}