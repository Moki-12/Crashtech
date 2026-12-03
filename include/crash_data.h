#ifndef CRASH_DATA_H
#define CRASH_DATA_H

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


#endif
