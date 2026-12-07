#ifndef AGE_DATA_H
#define AGE_DATA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Codes couleur ANSI */
#define ROSE    "\033[0;35m"
#define ROUGE   "\033[0;31m"
#define BLEU    "\033[36m"
#define JAUNE   "\033[33m"
#define BLANC   "\033[1;37m"
#define GRIS    "\033[90m"
#define VERT    "\033[32m"
#define RESET   "\033[0m"

#define PAS_PCT_GENRE 0.2f

#define LARGEUR_BARRE_GENRE 20
#define LARGEUR_BARRE_TYPE  10

/* Structures de données */
typedef struct chainon {
    int age;
    int tab[3][3]; // Pour chaque âge on conserve les effectifs selon les 3 types de personnes et les 3 genres.
    struct chainon *suivant;
} age_data;

typedef struct liste {
    age_data *tete;
} list_age;

/* Prototypes des fonctions */
void viderBuffer(void);
age_data *creation(int a);
void remplir_chainon(age_data *a, int g, int t);
void ajouter(list_age *l, age_data *a);
age_data *verif_exist(list_age *l, int age);
void libere_liste(list_age *l);

/* Note : Décommentez la ligne ci-dessous si vous implémentez la lecture de fichier */
/* void lire_ficher(FILE *f, age_data *a_d, char *nom_fichier, list_age *l); */

float calcul_pct(int valeur, int total);
int calcul_total_filtre(age_data *a, int filtre_type, int filtre_genre);
float calcul_max_pct(list_age *l, int filtre_type, int filtre_genre, int total_general);
int calcul_blocs_max(float pct, float max_pct, float pas_pct, int largeur_max);

char *nom_type(int t);
char *nom_genre(int s);

void afficher_colonne_barre(float pct, float pas_pct, int largeur_max, char *couleur);
void affichage(list_age *l, int filtre_type, int filtre_genre);
void menu(list_age *l);

#endif
