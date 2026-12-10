#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lire_fichier.h"
#include "crash_data.h"

void traiter_ligne_crash (ligne_fichier *l, pArbre *a){
  if (a == NULL || l == NULL){
return;
  }
int age = l->année - l->naissance;
int c = collée_chaine (l->année, l->collision_id); // creer la clé en collant l'année au collision_id
        pArbre existe_noeud = verif_existe(*a, c); // regarder si le noeud existe dans l'arbre
        if (existe_noeud == NULL){
            int h = 0;
            *a = ajouter_noeud(*a, c, &h); // ajouter le nouveau noeud dans l'arbre
         existe_noeud = verif_existe(*a, c); // on "nomme" ce nouveau noeud
        }
        Liste_vehicules *existe_vehicule;
        existe_vehicule = verif_vehicules(existe_noeud, l->vehicule_id); // regarde si le vehicule existe dans le noeud
  // si oui on vas juste modifier son purpose si il n'avait pas été renseigné
        if (existe_vehicule != NULL){
            if (existe_vehicule->purpose == 0 || existe_vehicule->purpose == -1){
                existe_vehicule->purpose = l->purpose; 
            }
        }
          // si non on vas l'ajouter a la liste de vehicule
        else {
            existe_vehicule = ajouter_vehicule(&existe_noeud, l->purpose, l->vehicule_id);
        }
  // rajouter les victimes dans le vehicule concerner
        Liste_victimes *nv_victime = ajouter_victime(&existe_vehicule, l->user_type, l->genre, age, l->severity);
}
