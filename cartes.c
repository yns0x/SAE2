#include <stdio.h>
#include <stdlib.h>
#include "cartes.h"
#include "animaux.h"

Situation g_situations_possibles[MAX_SITUATIONS];
int g_nb_situations = 0;

void enregistrer_situation(int* perm, int n) {
    for (int coupure = 0; coupure <= n; coupure++) {
        Situation s = { 0 };
        for (int i = 0; i < coupure; i++) s.bleu.animaux[i] = perm[i];
        s.bleu.nb_animaux = coupure;
        for (int i = coupure; i < n; i++) s.rouge.animaux[i - coupure] = perm[i];
        s.rouge.nb_animaux = n - coupure;

        if (g_nb_situations < MAX_SITUATIONS) {
            g_situations_possibles[g_nb_situations++] = s;
        }
    }
}

void generer_toutes_situations(int n) {
    int p[MAX_ANIMAUX];
    for(int i=0; i<n; i++) p[i] = i;

    enregistrer_situation(p, n);

    int c[MAX_ANIMAUX] = {0};
    int i = 0;
    while (i < n) {
        if (c[i] < i) {
            int swap_idx = (i % 2 == 0) ? 0 : c[i];
            int temp = p[swap_idx];
            p[swap_idx] = p[i];
            p[i] = temp;
            enregistrer_situation(p, n);
            c[i]++;
            i = 0;
        } else {
            c[i] = 0;
            i++;
        }
    }
}

void melanger_cartes(Carte* paquet, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Carte temp = paquet[i];
        paquet[i] = paquet[j];
        paquet[j] = temp;
    }
}

bool comparer_situations(const Situation* s1, const Situation* s2) {
    if (s1->bleu.nb_animaux != s2->bleu.nb_animaux) return false;
    if (s1->rouge.nb_animaux != s2->rouge.nb_animaux) return false;

    for (int i = 0; i < s1->bleu.nb_animaux; i++)
        if (s1->bleu.animaux[i] != s2->bleu.animaux[i]) return false;
    for (int i = 0; i < s1->rouge.nb_animaux; i++)
        if (s1->rouge.animaux[i] != s2->rouge.animaux[i]) return false;
    return true;
}

void afficher_duel(const Situation* depart, const Situation* arrivee) {
    printf("\n");
    int h_max = g_nb_animaux;

    for (int i = h_max - 1; i >= 0; i--) {
        if (i < depart->bleu.nb_animaux) printf("%-10s", g_animaux[depart->bleu.animaux[i]].nom);
        else printf("%-10s", "");
        printf("  ");
        if (i < depart->rouge.nb_animaux) printf("%-10s", g_animaux[depart->rouge.animaux[i]].nom);
        else printf("%-10s", "");

        if (i == 0) printf("  ==>  ");
        else        printf("       ");

        if (i < arrivee->bleu.nb_animaux) printf("%-10s", g_animaux[arrivee->bleu.animaux[i]].nom);
        else printf("%-10s", "");
        printf("  ");
        if (i < arrivee->rouge.nb_animaux) printf("%-10s", g_animaux[arrivee->rouge.animaux[i]].nom);
        else printf("%-10s", "");
        printf("\n");
    }
    printf("----        ----         ----        ----\n");
    printf("BLEU        ROUGE        BLEU        ROUGE\n");
    printf("\n");
}