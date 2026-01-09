#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "commandes.h"
#include "ordre.h"


// Désactivation des warnings spécifiques à Visual Studio (scanf, etc.)
#pragma warning (disable : 4996 6031)

int main(int argc, char* argv[]) {
    // Initialisation du générateur aléatoire
    srand((unsigned int)time(NULL));

    // --- 1. INITIALISATION ---
    // Chargement de la configuration (Animaux et Commandes)
    charger_animaux("crazy.cfg");
    charger_commandes("crazy.cfg");

    // --- 2. GESTION DES JOUEURS ---
    // Vérification des arguments (Les noms des joueurs doivent être passés en paramètres)
    if (argc < 2) {
        printf("Erreur : Lancez le programme avec les noms des joueurs.\n");
        printf("Exemple : %s Anna Bob Charlie\n", argv[0]);
        return 0;
    }

    int nb_joueurs = argc - 1;
    // Allocation dynamique pour les joueurs
    Joueur* joueurs = (Joueur*)malloc(sizeof(Joueur) * nb_joueurs);
    if (joueurs == NULL) {
        perror("Erreur allocation joueurs");
        return 1;
    }

    // Initialisation des joueurs
    for (int i = 0; i < nb_joueurs; i++) {
        strncpy(joueurs[i].nom, argv[i + 1], TAILLE_NOM - 1);
        joueurs[i].nom[TAILLE_NOM - 1] = '\0';
        joueurs[i].score = 0;
        joueurs[i].peut_jouer = true;
    }

    // --- 3. PRÉPARATION DU JEU ---
    // Génération de toutes les situations possibles (Algorithme de Heap)
    // Utilisation de l'accesseur get_nb_animaux() au lieu de la variable globale
    generer_toutes_situations(get_nb_animaux());

    int nb_situations = get_nb_situations();

    // Calcul de la taille du paquet (Max 500 ou carré du nombre de situations)
    long taille_estimee = (long)nb_situations * nb_situations;
    int taille_paquet = (MAX_CARTES < taille_estimee) ? MAX_CARTES : 50;

    Carte* paquet = (Carte*)malloc(sizeof(Carte) * taille_paquet);
    if (paquet == NULL) {
        perror("Erreur allocation paquet");
        free(joueurs);
        return 1;
    }

    // Création des cartes (Duels Départ -> Arrivée)
    for (int i = 0; i < taille_paquet; i++) {
        // Tirage aléatoire des situations via l'accesseur get_situation()
        paquet[i].depart = get_situation(rand() % nb_situations);
        paquet[i].arrivee = get_situation(rand() % nb_situations);

        // On s'assure que Départ != Arrivée
        while (comparer_situations(&paquet[i].depart, &paquet[i].arrivee)) {
            paquet[i].arrivee = get_situation(rand() % nb_situations);
        }
    }

    // Mélange du paquet (Fisher-Yates)
    melanger_cartes(paquet, taille_paquet);

    // Affichage des informations de début de partie
    printf("Bienvenue au Crazy Circus ! %d cartes prêtes.\n", taille_paquet);
    printf("Commandes disponibles : ");
    for (int i = 0; i < get_nb_ordres(); i++) {
        printf("%s ", get_code_ordre(i));
    }
    printf("\n");

    // --- 4. BOUCLE PRINCIPALE DU JEU ---
    int idx_carte = 0;
    bool partie_en_cours = true;

    while (partie_en_cours && idx_carte < taille_paquet) {
        Carte carte_actuelle = paquet[idx_carte];
        bool tour_fini = false;

        // Réactivation de tous les joueurs pour le nouveau tour
        int joueurs_actifs = nb_joueurs;
        for (int i = 0; i < nb_joueurs; i++) {
            joueurs[i].peut_jouer = true;
        }

        printf("\n--- TOUR %d ---\n", idx_carte + 1);
        afficher_duel(&carte_actuelle.depart, &carte_actuelle.arrivee);

        // Boucle d'un tour (tant que personne ne trouve et qu'il reste des joueurs actifs)
        while (!tour_fini && joueurs_actifs > 0) {
            char entree[100];
            char nom_j[TAILLE_NOM];
            char sequence[100];

            printf("> ");
            // Utilisation de fgets pour lire toute la ligne (plus sûr que scanf)
            if (fgets(entree, sizeof(entree), stdin) == NULL) {
                partie_en_cours = false;
                break;
            }

            // Analyse de la commande : NOM SEQUENCE
            int items = sscanf(entree, "%s %s", nom_j, sequence);

            // Gestion des commandes spéciales
            if (items < 1) continue; // Ligne vide
            if (items == 1 && strcmp(nom_j, "EXIT") == 0) {
                partie_en_cours = false;
                break;
            }
            if (items < 2) {
                printf("Format invalide. Attendu : NOM SEQUENCE\n");
                continue;
            }

            // Recherche du joueur
            int id_j = -1;
            for (int i = 0; i < nb_joueurs; i++) {
                if (strcmp(joueurs[i].nom, nom_j) == 0) {
                    id_j = i;
                    break;
                }
            }

            // Vérifications joueur
            if (id_j == -1) {
                printf("Joueur inconnu (%s).\n", nom_j);
                continue;
            }
            if (!joueurs[id_j].peut_jouer) {
                printf("%s est éliminé pour ce tour.\n", nom_j);
                continue;
            }

            // --- VÉRIFICATION DE LA SÉQUENCE ---
            Situation temp = carte_actuelle.depart; // Copie pour simulation
            bool sequence_valide = true;
            int len = (int)strlen(sequence);

            // Une séquence doit avoir une longueur paire (ex: "KILO" = 4 chars)
            if (len % 2 != 0) {
                printf("Séquence invalide (longueur impaire).\n");
                sequence_valide = false;
            } else {
                // Exécution pas à pas des ordres
                for (int i = 0; i < len; i += 2) {
                    // Extraction du code de 2 lettres (ex: "KI")
                    char code[3] = { sequence[i], sequence[i + 1], '\0' };
                    TypeOrdre ordre = decoder_ordre(code);

                    if (ordre == ORDRE_INCONNU) {
                        printf("Ordre inconnu : %s\n", code);
                        sequence_valide = false;
                        break;
                    }
                    executer_ordre(&temp, ordre);
                }
            }

            // --- RÉSULTAT DU COUP ---
            if (!sequence_valide) {
                // Erreur de syntaxe ou ordre inconnu -> Élimination
                joueurs[id_j].peut_jouer = false;
                joueurs_actifs--;
                printf("%s ne peut plus jouer durant ce tour\n", nom_j);
            }
            else if (comparer_situations(&temp, &carte_actuelle.arrivee)) {
                // Victoire !
                printf("Bravo %s ! Tu gagnes le point.\n", nom_j);
                joueurs[id_j].score++;
                tour_fini = true;
                idx_carte++; // On passe à la carte suivante
            }
            else {
                // Echec : Séquence valide mais mauvais résultat -> Élimination
                printf("La séquence ne conduit pas à la situation attendue\n");
                joueurs[id_j].peut_jouer = false;
                joueurs_actifs--;
                printf("%s ne peut plus jouer durant ce tour\n", nom_j);
            }
        }

        // Si personne n'a trouvé et tout le monde est éliminé
        if (!tour_fini && joueurs_actifs == 0 && partie_en_cours) {
            printf("Personne n'a trouvé. On change de carte.\n");
            idx_carte++;
        }
    }

    // --- FIN DE PARTIE ---
    afficher_resultats(joueurs, nb_joueurs);

    free(joueurs);
    free(paquet);

    return 0;
}