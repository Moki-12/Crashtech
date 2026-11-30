void traiter_ligne_age (FILE *f, ligne_fichier *l){
if (f == NULL || l == NULL){
exit;
}
int age = l->année - l->naissance;
if (age >= 0 && l->user_type >= 1 && l->user_type <= 3 && l->genre >= 1 && l->genre <= 3){
age_data *a = verif_exist (l, age);
remplir_chainon (a, l->genre, l->user_type);
}
}
