#ifndef LIRE_FICHIER_H
#define LIRE_FICHIER_H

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

lire_ligne_fichier (f, ligne_fichier);
