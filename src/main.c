#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "age_data.h"
#include "crash_data.h"
#include "lire_fichier.h"
#include "year_data.h"
#include "traiter_ligne.h"

int main (int argc, char **argv){
  char *mode = argv[1];
char *nom_fichier = argv[2];
ligne_fichier *l = malloc(sizeof(ligne_fichier));
  if (l == NULL){
    printf ("Erreur dynamique");
    return 0;
  }
  year_data tab[20];
  list_age *list_age = malloc(sizeof(list_age));
  if (list_age == NULL){
    printf ("Erreur dynamique");
    return 0;
  }
  pArbre racine = malloc(sizeof(Arbre));
  if (racine == NULL){
    printf ("Erreur dynamique");
    return 0;
  }
FILE *f = fopen (nom_fichier, "r");
  if ( f == NULL){
    printf("Erreur, le fichier n'existe pas");
    return 0;
  }
char entete[200];
  fgets(entete, 199, f);

if ((strcmp (mode, "YEAR_DATA")) == 0){
  initTab (tab);
  while ((lire_ligne_fichier(f, l)) == 1){
traiter_ligne_year (l, tab);
  }
  menu_year(tab);
}
else if ((strcmp(mode, "AGE_DATA")) == 0){
  long ignorées = 0;
  while ((lire_ligne_fichier(f, l)) == 1){
    ignorées += traiter_ligne_age (l, list_age);
  }
  menu_age (list_age, ignorées);
}
else if ((strcmp(mode, "CRASH_DATA")) == 0){
  while ((lire_ligne_fichier(f, l)) == 1){
traiter_ligne_crash (l, racine);
  }
  menu_crash (racine);
}
  else {
    printf ("Mode inconnue\n");
  }
fclose(f);
  free(list_age);
  free(l);
  free(racine);
return 0;
}
