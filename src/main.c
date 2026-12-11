#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "age_data.h"
#include "crash_data.h"
#include "lire_fichier.h"
#include "year_data.h"
#include "traiter_ligne.h"

int main (int argc, char **argv){
   // Pour vérifier si l'utilisateur écrit bien 2 arguments
   if (argc != 3){
    printf("Erreur : il faut exactement 2 arguments (le mode et le fichier de donnees) : %s <MODE> <fichier.csv>\n", argv[0]);
    printf("Pour rappel, les modes possibles sont : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
    return 1;
  }
  char *mode = argv[1];
char *nom_fichier = argv[2];
if (strcmp(mode, "YEAR_DATA") != 0 && strcmp(mode, "AGE_DATA") != 0 && strcmp(mode, "CRASH_DATA") != 0){
    printf("Erreur : le mode '%s' n'existe pas.\n", mode);
    printf("Modes possibles : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
    return 1;
}

// Définition du pointeur permettant de lire la structure
ligne_fichier *l = malloc(sizeof(ligne_fichier));
  if (l == NULL){
    printf ("Erreur dynamique");
    return 0;
  }

   // Définition du tableau statique pour le mode year_data
  year_data tab[20];
     
  // Définition de la liste pour le mode year_data
  list_age *liste_age = malloc(sizeof(list_age));
  liste_age->tete = NULL;
  if (liste_age == NULL){
    printf ("Erreur dynamique");
    return 0;
  }

// Définition de l'AVL pour le mode year_data
   pArbre racine = NULL;
   
FILE *f = fopen (nom_fichier, "r");
  if ( f == NULL){
    printf("Erreur, le fichier n'existe pas");
    return 0;
  }

// Passe l'entête 
char entete[200];
  fgets(entete, 199, f);

// Fais le mode year_data
if ((strcmp (mode, "YEAR_DATA")) == 0){
  initTab (tab);
  while ((lire_ligne_fichier(f, l)) == 1){
traiter_ligne_year (l, tab);
  }
  menu_year(tab);
}

// Fais le mode age_data
else if ((strcmp(mode, "AGE_DATA")) == 0){
  long ignorees = 0;
  while ((lire_ligne_fichier(f, l)) == 1){
    ignorees += traiter_ligne_age(l, liste_age);
  }
  menu_age (liste_age, ignorees);
  libere_liste(liste_age);   // libere les chainons
  free(liste_age);         // libere la structure de la liste
}
  
// Fais le mode crash_data
else if ((strcmp(mode, "CRASH_DATA")) == 0){
  while ((lire_ligne_fichier(f, l)) == 1){
traiter_ligne_crash (l, &racine);
  }
  menu_crash (racine);
}

  else {
    printf ("Mode inconnue\n");
  }
fclose(f);
  free(l);
   liberer_arbre(racine);
return 0;
}
