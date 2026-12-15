# Crazy Circus en C : SAÉ du semestre 1

> Version console multijoueur du jeu de société *Crazy Circus* : une carte montre deux podiums
> d'animaux, et le premier joueur qui trouve la suite d'ordres (`KI`, `LO`, `SO`, `NI`, `MA`)
> menant de la situation de départ à celle de la carte gagne le point.

SAÉ · BUT Informatique, semestre 1 · Janvier 2026

![C](https://img.shields.io/badge/C-00599C?style=flat&logo=c&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-064F8C?style=flat&logo=cmake&logoColor=white)

## Points techniques

- **Modélisation** : `Podium` (pile d'animaux), `Situation` (deux podiums), `Carte`, `Joueur`,
  ordres représentés par une énumération (`TypeOrdre`) plutôt que des chaînes.
- **Génération de toutes les situations possibles** par l'algorithme de Heap (permutations), puis
  constitution du paquet de cartes.
- **Configuration externe** : animaux et ordres disponibles lus dans `crazy.cfg`.
- **Saisie robuste** : lecture ligne à ligne avec `fgets` + `sscanf`, validation du joueur, de la
  longueur et des codes de la séquence, élimination pour le tour en cas d'erreur.
- **Mémoire** : allocations dynamiques vérifiées et libérées, accesseurs plutôt que variables
  globales, code découpé en modules (`cartes`, `ordre`, `joueur`, `commandes`, `animaux`) et
  documenté au format Doxygen.

## Lancer

```bash
cmake -B build && cmake --build build
./build/SAE2 Anna Bob Charlie        # un argument par joueur
```

À chaque tour, un joueur propose sa réponse sous la forme `NOM SEQUENCE`, par exemple
`Anna KILOSO`.

## État du dépôt

Ce dépôt est une archive partielle : le module `animaux.c` (vide ici) et le fichier de
configuration `crazy.cfg` n'ont pas été versionnés, donc le projet ne compile pas en l'état.
