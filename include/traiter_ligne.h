#ifndef TRAITEMENT_LIGNES_H
#define TRAITEMENT_LIGNES_H

#include "lire_fichier.h"
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"

/* Prototypes des fonctions de traitement par ligne */
void traiter_ligne_year(ligne_fichier *l, year_data *tab);
void traiter_ligne_age(ligne_fichier *l_f, list_age *l_a);
void traiter_ligne_crash(ligne_fichier *l, pArbre a);

#endif /* TRAITEMENT_LIGNES_H */
