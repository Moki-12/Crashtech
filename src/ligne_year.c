#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lire_fichier.h"
#include "year_data.h"

// rempli les cases du tableau avec les infos obtenus dans le fichier
void traiter_ligne_year (ligne_fichier *l, year_data *tab){
if (tab == NULL || l == NULL){
return;
}
int age = l->année - l->naissance;
int i = trouver_indice(tab, l->année); 
if (i == -1){
return;
}
// le plus grand collision_id pour une année cest son nombre d'accidents
else if (tab[i].accidents < l->collision_id){
tab[i].accidents = l->collision_id;
}
if (l->severity >= 1 && l->severity <=4){
tab[i].severite[l->severity-1]++;
}
}

