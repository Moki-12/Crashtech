#ifndef CRASH_DATA_H
#define CRASH_DATA_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct liste2 {
    int type;
    int genre;
    int age;
    int gravite;
    struct liste2 *suivant;
} Liste_victimes;

typedef struct liste {
    char *vehicule_id;
    int purpose;
    struct liste *suivant;
    Liste_victimes *l_vi;
} Liste_vehicules;

typedef struct chainon {
    int clé;
    struct chainon *gauche;
    struct chainon *droit;
    Liste_vehicules *l_ve;
} Noeud;

typedef Noeud *pArbre;


int calculer_cle(int annee, int collision_id);
pArbre rechercher_accident(pArbre a, long long cle);
int charger_crash_data(char *nom_fichier, pArbre *racine);
void afficher_accident(pArbre a);
void menu_crash(pArbre racine);
void liberer_arbre(pArbre a);

/*
int max_val(int a, int b);
int min_val(int a, int b);
pArbre creerNoeud (int c);
Liste_victimes *creationl_vi(int t, int ge, int a, int gr);
Liste_vehicules *creationl_ve(int p, int v_id);
Liste_vehicules *verif_vehicules(pArbre a, int v_id);
Liste_vehicules *ajouter_vehicule(pArbre *accident, int purpose, int v_id);
Liste_victimes *ajouter_victime(Liste_vehicules **vehicule, int type, int genre, int age, int gravite);
pArbre rotationgauche(pArbre a);
pArbre rotationdroit(pArbre a);
pArbre doublerotationgauche(pArbre a);
pArbre doublerotationdroit(pArbre a);
pArbre equilibrage(pArbre a);
pArbre ajouter_noeud(pArbre a, int c, int *h);
pArbre verif_existe(pArbre a, int c);
int collée_chaine(int nb1, int nb2);
int calculer_cle(int annee, int id);
void lire_fichier(FILE *f, pArbre *a, char *nom_fichier);
void vider_buffer();
pArbre rechercher_accident(pArbre a, int c);
void afficher_accident(pArbre a);
void menu(pArbre racine);
*/

#endif
