#ifndef LIRE_FICHIER_H
#define LIRE_FICHIER_H

#include <stdio.h>
#include <stdlib.h>

/* Structure représentant les données d'une ligne du fichier CSV */
typedef struct {
    int année;
    int collision_id;
    int vehicule_id;
    int location;
    int user_type;
    int severity;
    int genre;
    int naissance;
    int purpose;
} ligne_fichier;

/* Prototype de la fonction de lecture */
int lire_ligne_fichier(FILE *f, ligne_fichier *l);

#endif /* LIRE_FICHIER_H */
