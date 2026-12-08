#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lire_fichier.h"
#include "crash_data.h"

void traiter_ligne_crash (ligne_fichier *l, pArbre a){
  if (a == NULL || l == NULL){
return;
  }
int age = l->année - l->naissance;
int c = collée_chaine (l->année, l->collision_id);
        pArbre existe_noeud = verif_existe(a, c);
        if (existe_noeud == NULL){
            int h = 0;
            *a = ajouter_noeud(a, c, &h);
         existe_noeud = verif_existe(a, c);   
        }
        Liste_vehicules *existe_vehicule;
        existe_vehicule = verif_vehicules(existe_noeud, l->vehicule_id);
        if (existe_vehicule != NULL){
            if (existe_vehicule->purpose == 0 || existe_vehicule->purpose == -1){
                existe_vehicule->purpose = purpose;
            }
        }
        else {
            existe_vehicule = ajouter_vehicule(&existe_noeud, l->purpose, l->vehicule_id);
        }
        Liste_victimes *nv_victime = ajouter_victime(&existe_vehicule, l->user_type, l->genre, age, l->severity);
}
