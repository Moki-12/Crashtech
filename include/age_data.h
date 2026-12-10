
#ifndef AGE_DATA_H
#define AGE_DATA_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* Couleurs */
#define ROSE    "\033[0;35m"
#define ROUGE   "\033[0;31m"
#define BLEU    "\033[36m"
#define JAUNE   "\033[33m"
#define BLANC   "\033[1;37m"
#define GRIS    "\033[90m"
#define VERT    "\033[32m"
#define RESET   "\033[0m"

/* Constantes */
#define LARGEUR_BARRE 20
#define LARGEUR_BARRE_TYPE 10
#define AGE_MAX 120

/* Structures */
typedef struct chainon {
    int age;
    int tab[3][3];
    struct chainon *suivant;
} age_data;

typedef struct liste {
    age_data *tete;
} list_age;

void viderBuffer(void);
age_data *creation(int a);
void remplir_chainon(age_data *a, int g, int t);
age_data *verif_exist(list_age *l, int age);
void libere_liste(list_age *l);
float calcul_pct(int valeur, int total);
int calcul_total_filtre(age_data *a, int filtre_type, int filtre_genre);
float calcul_max_pct(list_age *l, int filtre_type,int filtre_genre, int total_h, int total_f);
int calcul_blocs(float pct, float max_pct);
int calcul_blocs_type(float pct, float max_pct);
float calcul_max_pct_type(list_age *l, int filtre_type, int filtre_genre, int total_c, int total_p, int total_pi);
char *nom_type(int t);
char *nom_genre(int s);
void affichage_genre(list_age *l, int filtre_type, int filtre_genre, long ignorees);
void affichage_type(list_age *l, int filtre_type, int filtre_genre, long ignorees);
void menu_age(list_age *l, long ignorees);

#endif
