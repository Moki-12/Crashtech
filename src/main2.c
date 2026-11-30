int main (int argc, int **argv){
  char mode [50];
char nom_fichier [50];
ligne_fichier *l;
  year_data tab[20];
  list_age *list_age = malloc(sizeof(list_age));
  pArbre racine = malloc(sizeof(Arbre));
FILE *f = fopen (nom_fichier, "r");
char entete[200];
  fgets(entete, 199, f);
if ((lire_ligne_fichier(f, l)) == 1){
if ((strcmp (mode, "YEAR_DATA")) == 0){
traiter_ligne_year (l, tab);
}
else if ((strcmp(mode, "AGE_DATA")) == 0){
traiter_ligne_age (l, list_age);
}
else if ((strcmp(mode, "CRASH_DATA")) == 0){
traiter_ligne_crash (l, racine);
}
}
fclose(f);
return 0;
}
