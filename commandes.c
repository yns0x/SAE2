#include <assert.h>
#include <stdio.h>
#include "acrobatics.h"

void empiler(Podium* p, int id_animal) {
    assert(p != NULL);
    assert(p->nb_animaux < HAUTEUR_PODIUM);
    p->animaux[p->nb_animaux] = id_animal;
    p->nb_animaux++;
}

int depiler(Podium* p) {
    assert(p != NULL);
    assert(p->nb_animaux > 0);
    p->nb_animaux--;
    return p->animaux[p->nb_animaux];
}

void action_KI(Situation* s) {
    if (s->bleu.nb_animaux > 0) {
        int animal = depiler(&s->bleu);
        empiler(&s->rouge, animal);
    }
}

void action_LO(Situation* s) {
    if (s->rouge.nb_animaux > 0) {
        int animal = depiler(&s->rouge);
        empiler(&s->bleu, animal);
    }
}

void action_SO(Situation* s) {
    if (s->bleu.nb_animaux > 0 && s->rouge.nb_animaux > 0) {
        int a_bleu = depiler(&s->bleu);
        int a_rouge = depiler(&s->rouge);
        empiler(&s->bleu, a_rouge);
        empiler(&s->rouge, a_bleu);
    }
}

void action_NI(Situation* s) {
    if (s->bleu.nb_animaux >= 2) {
        int bas = s->bleu.animaux[0];
        for (int i = 0; i < s->bleu.nb_animaux - 1; i++) {
            s->bleu.animaux[i] = s->bleu.animaux[i + 1];
        }
        s->bleu.animaux[s->bleu.nb_animaux - 1] = bas;
    }
}

void action_MA(Situation* s) {
    if (s->rouge.nb_animaux >= 2) {
        int bas = s->rouge.animaux[0];
        for (int i = 0; i < s->rouge.nb_animaux - 1; i++) {
            s->rouge.animaux[i] = s->rouge.animaux[i + 1];
        }
        s->rouge.animaux[s->rouge.nb_animaux - 1] = bas;
    }
}

void executer_ordre(Situation* s, TypeOrdre ordre) {
    switch (ordre) {
        case ORDRE_KI: action_KI(s); break;
        case ORDRE_LO: action_LO(s); break;
        case ORDRE_SO: action_SO(s); break;
        case ORDRE_NI: action_NI(s); break;
        case ORDRE_MA: action_MA(s); break;
        default: break;
    }
}