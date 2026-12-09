#ifndef AGE_DATA_H
#define AGE_DATA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RESET   "\033[0m"
#define BLEU    "\033[94m"
#define ROSE    "\033[95m"
#define GRIS    "\033[90m"
#define BLANC   "\033[97m"
#define JAUNE   "\033[93m"
#define VERT    "\033[92m"
#define ROUGE   "\033[91m"
#define ORANGE  "\033[38;5;208m"
#define CYAN    "\033[96m"

#define LARGEUR_BARRE 20        // Largeur maximale d'une barre en vue par genre (en nombre de '#')
#define LARGEUR_BARRE_TYPE 10   // Largeur maximale d'une barre en vue par type
#define AGE_MAX 120             // Au-dela, l'age est considere comme une donnee aberrante

#define PAS_PCT_GENRE 0.2f

typedef struct chainon_age {
    int age;
    int tab[3][3];
    struct chainon_age *suivant;
} age_data;

typedef struct liste_age {
    age_data *tete;
} list_age;


void viderBuffer();
age_data *creation(int a);
void remplir_chainon(age_data *a, int g, int t);
age_data *verif_exist(list_age *l, int age);
void libere_liste(list_age *l);
float calcul_pct(int valeur, int total);
int calcul_total_filtre(age_data *a, int filtre_type, int filtre_genre);
float calcul_max_pct(list_age *l, int filtre_type, int filtre_genre, int total_h, int total_f);
int calcul_blocs(float pct, float max_pct);
int calcul_blocs_type(float pct, float max_pct);
float calcul_max_pct_type(list_age *l, int filtre_type, int filtre_genre, int total_c, int total_p, int total_pi);
char *nom_type(int t);
char *nom_genre(int s);
void affichage_age(list_age *l, int filtre_type, int filtre_genre, long ignorees);
void affichage_type(list_age *l, int filtre_type, int filtre_genre, long ignorees);
void menu_age(list_age *l, long ignorees);

#endif

