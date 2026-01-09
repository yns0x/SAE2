cmake_minimum_required(VERSION 4.0)
project(SAE2 C)

set(CMAKE_C_STANDARD 23)

add_executable(SAE2 main.c
        joueur.h
        commandes.h
        animaux.h
        ordre.h
        joueur.c
        commandes.c
        animaux.c
        ordre.c
        cartes.c
        cartes.h
)
