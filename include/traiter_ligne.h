#ifndef TRAITEMENT_LIGNES_H
#define TRAITEMENT_LIGNES_H

#include "lire_fichier.h"
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"

// les prototypes qui appelle les fonction permettant de lire le fichier en fonction du mode
void traiter_ligne_year(ligne_fichier *l, year_data *tab);
long traiter_ligne_age(ligne_fichier *l_f, list_age *l_a);
void traiter_ligne_crash(ligne_fichier *l, pArbre *a);

#endif 
