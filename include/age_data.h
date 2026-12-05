#ifndef AGE_DATA_H
#define AGE_DATA_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct chainon {
    int age;
    int tab[3][3];
    struct chainon *suivant;
} age_data;

typedef struct liste {
    age_data *tete;
} list_age;

int lire_fichier_age(char *nom_fichier, list_age *l);
void menu_age(list_age *l);
void libere_liste_age(list_age *l);

/*
void viderBuffer();
age_data *creation(int a);
void remplir_chainon(age_data *a, int g, int t);
void ajouter(list_age *l, age_data *a);
age_data *verif_exist(list_age *l, int age);
void libere_liste(list_age *l);
float calcul_pct(int valeur, int total);
int calcul_total_filtre(age_data *a, int filtre_type, int filtre_genre);
float calcul_max_pct(list_age *l, int filtre_type, int filtre_genre, int total_general);
int calcul_blocs_max(float pct, float max_pct, float pas_pct, int largeur_max);
char *nom_type(int t);
char *nom_genre(int s);
void afficher_colonne_barre(float pct, float pas_pct, int largeur_max, char *couleur);
void affichage(list_age *l, int filtre_type, int filtre_genre);
void menu(list_age *l);
*/

#endif
