int main (int argc, int **argv){
  char mode [50];
char nom_fichier [50];
Ligne_fichier *l;
FILE *f = fopen (nom_fichier, "r");
char entete[50];
  fgets(f, 199, entete);
if ((lire_ligne_fichier(f, l)) == 1){
if ((strcmp (mode, "YEAR_DATA")) == 0){

}
else if ((strcmp(mode, "AGE_DATA")) == 0){

}
else if ((strcmp(mode, "CRASH_DATA")) == 0){

}
}
fclose(f);
return 0;
}
