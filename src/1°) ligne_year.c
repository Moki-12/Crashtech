#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lire_fichier.h"
#include "year_data.h"

void traiter_ligne_year (ligne_fichier *l, year_data *tab){
if (tab == NULL || l == NULL){
return;
}
int age = l->année - l->naissance;
int i = trouver_indice(tab, l->année);
if (i == -1){
return;
}
else if (tab[i].accidents < l->collision_id){
tab[i].accidents = l->collision_id;
}
if (l->severity >= 1 && l->severity <=4){
tab[i].severite[l->severity-1]++;
}
}

