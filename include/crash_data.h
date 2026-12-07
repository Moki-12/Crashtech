#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Codes couleur ANSI */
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

/* Structures de données */
typedef struct liste2 {     
    int type;
    int genre;
    int age;
    int gravite;
    struct liste2 *suivant;
} Liste_victimes;

typedef struct liste {
    int vehicule_id;
    int purpose;
    struct liste *suivant;
    Liste_victimes *l_vi;
} Liste_vehicules;

typedef struct chainon {
    int clé;
    struct chainon *gauche;
    struct chainon *droit;
    Liste_vehicules *l_ve;
    int equilibre; 
} Noeud;

typedef Noeud *pArbre;

/* Prototypes des fonctions - GestionVoici le fichier d'en-tête **`crash_data.h`** correspondant à votre code en C. Il rassemble toutes les définitions de structures, les constantes (codes couleurs et largeurs) ainsi que les prototypes des fonctions.

```c
#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Codes couleur ANSI */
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

/* Structures de données */
typedef struct liste2 {     
    int type;
    int genre;
    int age;
    int gravite;
    struct liste2 *suivant;
} Liste_victimes;

typedef struct liste {
    int vehicule_id;
    int purpose;
    struct liste *suivant;
    Liste_victimes *l_vi;
} Liste_vehicules;

typedef struct chainon {
    int clé;
    struct chainon *gauche;
    struct chainon *droit;
    Liste_vehicules *l_ve;
    int equilibre; 
} Noeud;

typedef Noeud *pArbre;

/* Prototypes des fonctions utilitaires et mathématiques */
int max_val(int a, int b);
int min_val(int a, int b);
int collée_chaine(int nb1, int nb2);
int calculer_cle(int annee, int id);
void vider_buffer(void);

/* Prototypes de manipulation des structures (Arbre AVL, Véhicules, Victimes) */
pArbre creerNoeud(int c);
Liste_victimes *creationl_vi(int t, int ge, int a, int gr);
Liste_vehicules *creationl_ve(int p, int v_id);

pArbre rotationgauche(pArbre a);
pArbre rotationdroit(pArbre a);
pArbre doublerotationgauche(pArbre a);
pArbre doublerotationdroit(pArbre a);
pArbre equilibrage(pArbre a);

pArbre ajouter_noeud(pArbre a, int c, int *h);
pArbre verif_existe(
