#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//#include "crash_data.h"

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

// Fonctions utilitaires min/max pour l'AVL
int max_val(int a, int b) { return (a > b) ? a : b; }
int min_val(int a, int b) { return (a < b) ? a : b; }

pArbre creerNoeud (int c){
    pArbre nouveau = malloc(sizeof(Noeud));
    if (nouveau == NULL){
        return NULL;
    }
    nouveau->clé = c;
    nouveau->gauche = NULL;
    nouveau->droit = NULL;
    nouveau->equilibre = 0;
    nouveau->l_ve = NULL;
    return nouveau;
}

Liste_victimes *creationl_vi (int t, int ge, int a, int gr){
    Liste_victimes *nouveau = malloc(sizeof(Liste_victimes));
    if (nouveau == NULL){
        return NULL;
    }
    nouveau->type = t;
    nouveau->genre = ge;
    nouveau->age = a;
    nouveau->gravite = gr;
    nouveau->suivant = NULL;
    return nouveau;
}

Liste_vehicules *creationl_ve (int p, int v_id){
    Liste_vehicules *nouveau = malloc(sizeof(Liste_vehicules));
    if (nouveau == NULL){
        return NULL;
    }
    nouveau->purpose = p;
    nouveau->vehicule_id = v_id;
    nouveau->suivant = NULL;
    nouveau->l_vi = NULL;
    return nouveau;
}

pArbre rotationgauche (pArbre a){
    if (a == NULL){
        return NULL;
    }
    pArbre pivot;
    int eq_a;
    int eq_p;
    pivot = a->droit;
    a->droit = pivot->gauche;
    pivot->gauche = a;
    eq_a = a->equilibre;
    eq_p = pivot->equilibre;
    a->equilibre = eq_a - max_val(eq_p, 0) - 1;
    pivot->equilibre = min_val(min_val(eq_a - 2, eq_a + eq_p - 2), eq_p - 1);
    a = pivot;
    return a;
}

pArbre rotationdroit (pArbre a){
    if (a == NULL){
        return NULL;
    }
    pArbre pivot;
    int eq_a;
    int eq_p;
    pivot = a->gauche;
    a->gauche = pivot->droit;
    pivot->droit = a;
    eq_a = a->equilibre;
    eq_p = pivot->equilibre;
    a->equilibre = eq_a - min_val(eq_p, 0) + 1;
    pivot->equilibre = max_val(max_val(eq_a + 2, eq_a + eq_p + 2), eq_p + 1);
    a = pivot;
    return a;
}

pArbre doublerotationgauche (pArbre a){
    if (a == NULL){
        return NULL;
    }
    a->droit = rotationdroit(a->droit);
    return rotationgauche(a);
}

pArbre doublerotationdroit(pArbre a){
    if (a == NULL){
        return NULL;
    }
    a->gauche = rotationgauche(a->gauche);
    return rotationdroit(a);
}

pArbre equilibrage (pArbre a){
    if (a == NULL){
        return NULL;
    }
    if (a->equilibre >= 2){
        if (a->droit->equilibre >= 0){
            return rotationgauche(a);
        }
        else {
            return doublerotationgauche(a);
        }
    }
    else if (a->equilibre <= -2){
        if (a->gauche->equilibre <= 0){
            return rotationdroit(a);
        }
        else {
            return doublerotationdroit(a);
        }
    }
    return a;
}

pArbre ajouter_noeud (pArbre a, int c, int *h){
    if (a == NULL){
        *h = 1;
        return creerNoeud(c);
    }
    if (c < a->clé){
        a->gauche = ajouter_noeud(a->gauche, c, h);
        *h = -*h;
    }
    else if (c > a->clé){
        a->droit = ajouter_noeud(a->droit, c, h);
    }
    if (*h != 0){
        a->equilibre += *h;
        a = equilibrage(a);
        if (a->equilibre == 0){
            *h = 0;
        }
        else {
            *h = 1;
        }
    }
    return a;
}

pArbre verif_existe (pArbre a, int c){
    if (a == NULL || a->clé == c){
        return a;
    }
    else if (c < a->clé){
        return verif_existe(a->gauche, c);
    }
    else {
        return verif_existe(a->droit, c);
    }
}

int collée_chaine (int nb1, int nb2){
    char collée[30];
    sprintf (collée, "%d%d", nb1, nb2);
    int result = atoi(collée);
    return result;
}

// Alias pour correspondre au menu
int calculer_cle(int annee, int id) {
    return collée_chaine(annee, id);
}

Liste_vehicules *verif_vehicules (pArbre a, int v_id){
    if (a == NULL){
        return NULL;
    }
    Liste_vehicules *courant = a->l_ve;
    while (courant != NULL){
        if (courant->vehicule_id == v_id){
            return courant;
        }
        courant = courant->suivant;
    }
    return NULL;
}

Liste_vehicules *ajouter_vehicule(pArbre *accident, int purpose, int v_id){
    if (accident == NULL || *accident == NULL){
        return NULL;
    }
    Liste_vehicules *nv_vehicule = creationl_ve(purpose, v_id);
    if ((*accident)->l_ve == NULL){
        (*accident)->l_ve = nv_vehicule;
    }
    else {
        nv_vehicule->suivant = (*accident)->l_ve;
        (*accident)->l_ve = nv_vehicule;
    }
    return nv_vehicule;
}

Liste_victimes *ajouter_victime(Liste_vehicules **vehicule, int type, int genre, int age, int gravite){
    if (vehicule == NULL || *vehicule == NULL){
        return NULL;
    }
    Liste_victimes *nv_victime = creationl_vi(type, genre, age, gravite);
    if ((*vehicule)->l_vi == NULL){
        (*vehicule)->l_vi = nv_victime;
    }
    else {
        nv_victime->suivant = (*vehicule)->l_vi;
        (*vehicule)->l_vi = nv_victime;
    }
    return nv_victime;
}

/*void lire_fichier (FILE *f, pArbre *a, char *nom_fichier){
    if (f == NULL || nom_fichier == NULL){
        exit (1);
    }
    char ligne[200];
    int year;
    int collision_id;
    int c;
    int purpose;
    int v_id;
    int type;
    int age;
    int naissance;
    int gravite;
    int genre;
    
    // Lecture de l'en-tête
    if (fgets(ligne, 199, f) == NULL) {
        return;
    }
    
    while (fscanf (f, "%d;%d;%d;%*d;%d;%d;%d;%d;%d", &year, &collision_id, &v_id, &type, &gravite, &genre, &naissance, &purpose) == 8){
        age = year - naissance;
        c = collée_chaine(year, collision_id);
        pArbre existe_noeud = verif_existe(*a, c);
        if (existe_noeud == NULL){
            int h = 0;
            *a = ajouter_noeud(*a, c, &h);
            existe_noeud = verif_existe(*a, c);   
        }
        Liste_vehicules *existe_vehicule = verif_vehicules(existe_noeud, v_id);
        if (existe_vehicule != NULL){
            if (existe_vehicule->purpose == 0 || existe_vehicule->purpose == -1){
                existe_vehicule->purpose = purpose;
            }
        }
        else {
            existe_vehicule = ajouter_vehicule(&existe_noeud, purpose, v_id);
        }
        ajouter_victime(&existe_vehicule, type, genre, age, gravite);
    }
}*/

void vider_buffer() {
    int c = 0;
    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}

pArbre rechercher_accident(pArbre a, int c) {
    if (a == NULL || a->clé == c){
        return a;
    }
    else if (c < a->clé){
        return rechercher_accident(a->gauche, c);
    }
    else {
        return rechercher_accident(a->droit, c);
    }
}

void afficher_accident(pArbre a) {
    if (a == NULL) return;

    printf("\n========================================\n");
    printf(" DETAILS DE L'ACCIDENT (Cle : %d)\n", a->clé);
    printf("========================================\n");

    Liste_vehicules *v_courant = a->l_ve;
    int num_v = 1;
    while (v_courant != NULL) {
        printf("\n  [Vehicule %d]\n", num_v++);
        printf("   - ID Vehicule : %d\n", v_courant->vehicule_id);
        printf("   - Type de trajet (purpose) : %d\n", v_courant->purpose);
        
        Liste_victimes *vi_courant = v_courant->l_vi;
        if (vi_courant == NULL) {
            printf("     -> Aucune victime.\n");
        } else {
            printf("     -> Liste des victimes :\n");
            int num_vi = 1;
            while (vi_courant != NULL) {
                printf("        %d. Type : %d | Genre : %d | Age : %d ans | Gravite : %d\n",
                       num_vi++, vi_courant->type, vi_courant->genre, 
                       vi_courant->age, vi_courant->gravite);
                vi_courant = vi_courant->suivant;
            }
        }
        v_courant = v_courant->suivant;
    }
    printf("----------------------------------------\n");
}

void menu(pArbre racine){
    int choix = 0;
    int annee = 0;
    int id = 0;

    printf("============================\n");
    printf("RECHERCHE D'UN ACCIDENT\n");
    printf("============================\n");

    do{
        do{
            printf("\nAnnee de l'accident (2005-2024) : ");
            while (scanf("%d", &annee) != 1){
                vider_buffer();
                printf("Entree invalide : ");
            }
            if (annee < 2005 || annee > 2024){
                printf("L'annee doit etre entre 2005 et 2024.\n");
            }
        } while (annee < 2005 || annee > 2024);
        
        do{
            printf("Identifiant de l'accident : ");
            while (scanf("%d", &id) != 1){
                vider_buffer();
                printf("Entree invalide : ");
            }
            if (id < 0 || id > 99999999){
                printf("L'identifiant doit etre entre 0 et 99999999.\n");
            }
        } while (id < 0 || id > 99999999);
        
        pArbre trouve = rechercher_accident(racine, calculer_cle(annee, id));
        if (trouve == NULL){
            printf("\nAucun accident ne correspond a cette recherche.\n");
        }
        else{
            afficher_accident(trouve);
        }
        
        do{
            printf("\n1. Rechercher un autre accident\n2. Quitter\nChoix : ");
            while (scanf("%d", &choix) != 1){
                vider_buffer();
                printf("Entree invalide : ");
            }
            if (choix < 1 || choix > 2){
                printf("Le choix doit etre 1 ou 2.\n");
            }
        } while (choix < 1 || choix > 2);
    } while (choix == 1);
}

int main(int argc, char *argv[]){
    // Si on veut passer le fichier en argument unique ou utiliser un nom par défaut
    char *nom_fichier = "data.csv";
    if (argc >= 2) {
        nom_fichier = argv[1];
    }

    FILE *f = fopen(nom_fichier, "r");
    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", nom_fichier);
        printf("Utilisation : %s [fichier_donnees.csv]\n", argv[0]);
        return 1;
    }

    pArbre racine = NULL;

    printf("Chargement des donnees dans l'AVL depuis %s...\n", nom_fichier);
    lire_fichier(f, &racine, nom_fichier);
    fclose(f);

    // Lancement direct du menu de recherche (sans notion de mode)
    menu(racine);

    return 0;
}
