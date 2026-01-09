#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ordre.h"

#pragma warning (disable : 4996)

char codes_ordres[MAX_ORDRES][3];
int nb_ordres = 0;

void charger_commandes(const char* nom_fichier) {
    FILE* f = fopen(nom_fichier, "r");
    if (!f) { perror("Erreur config commandes"); exit(1); }

    char ligne[256];
    while (fgets(ligne, sizeof(ligne), f)) {
        char* token = strtok(ligne, " \n\r");
        if (token && strcmp(token, "ORDRES") == 0) {
            while ((token = strtok(NULL, " \n\r")) != NULL) {
                if (nb_ordres < MAX_ORDRES) {
                    strncpy(codes_ordres[nb_ordres], token, 3);
                    codes_ordres[nb_ordres][2] = '\0';
                    nb_ordres++;
                }
            }
            break;
        }
    }
    fclose(f);
}

TypeOrdre decoder_ordre(const char* code) {
    for (int i = 0; i < nb_ordres; i++) {
        if (strncmp(code, codes_ordres[i], 2) == 0) {
            if (strcmp(codes_ordres[i], "KI") == 0) return ORDRE_KI;
            if (strcmp(codes_ordres[i], "LO") == 0) return ORDRE_LO;
            if (strcmp(codes_ordres[i], "SO") == 0) return ORDRE_SO;
            if (strcmp(codes_ordres[i], "NI") == 0) return ORDRE_NI;
            if (strcmp(codes_ordres[i], "MA") == 0) return ORDRE_MA;
        }
    }
    return ORDRE_INCONNU;
}

const char* get_code_ordre(int index) {
    if (index >= 0 && index < nb_ordres) {
        return codes_ordres[index];
    }
    return NULL;
}

int get_nb_ordres(void) {
    return nb_ordres;
}