void traiter_ligne_year (FILE *f, ligne_fichier *l, year_data *tab){
if (f == NULL || l == NULL){
exit;
}
int age = l->année - l->naissance;
int i = trouver_indice(tab, age);
if (i == -1){
continue;
}
else if (tab[i]->accidents < l->collision_id){
tab[i}->accidents = l->collision_id);
}
if (l->severity >= 1 && l->severity <=4){
tab[i]->severite[l->severity-1]++;
}
}

