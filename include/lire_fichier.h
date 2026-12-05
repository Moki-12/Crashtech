#ifndef LIRE_FICHIER_H
#define LIRE_FICHIER_H
#include "year_data.h"
#include "crash_data.h"
#include "age_data.h"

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
}ligne_ficher;

void lire_ligne_fichier (FILE *f, ligne_fichier *ligne_fichier);
void traiter_ligne_year (ligne_fichier *l, year_data *tab);
void traiter_ligne_crash (ligne_fichier *l, pArbre a);
void traiter_ligne_age (ligne_fichier *l_f, list_age, *l_a);

#endif
