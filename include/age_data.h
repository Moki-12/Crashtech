#ifndef AGE_DATA_H
#define AGE_DATA_H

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

#endif
