#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lire_fichier.h"
#include "age_data.h"

long traiter_ligne_age (ligne_fichier *l_f, list_age *l_a){
if (l_f == NULL){
return 0;
}
  long ignorées = 0; 
int age = l_f->année - l_f->naissance;
if (age >= 0 && age <= 110 && l_f->user_type >= 1 && l_f->user_type <= 3 && l_f->genre >= 1 && l_f->genre <= 3){
age_data *a = verif_exist (l_a, age);
remplir_chainon (a, l_f->genre, l_f->user_type);
}
  else {
    ignorées++; //compter le nombre de ligne ou l'age n'est pas intéressant
}
return ignorées;
}
