#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//#include "crash_data.h"


#define RESET "\033[0m"
#define BLEU "\033[94m"
#define ROSE "\033[95m"
#define GRIS "\033[90m"
#define BLANC "\033[97m"
#define JAUNE "\033[93m"
#define VERT "\033[92m"
#define ROUGE "\033[91m"
#define ORANGE "\033[38;5;208m"
#define CYAN "\033[96m"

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

int max_val(int a, int b) {
    if (a > b){
        return a;
    }
    return b;
}

int min_val(int a, int b) { 
    if (a<b){
        return a;
    }
    return b;
 }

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
    if (nv_vehicule == NULL){
        return NULL;
    }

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
    if (nv_victime == NULL){
        return NULL;
    }
// si il n'y avait pas de victimes associer à la voiture la tête de cette liste vas pointer sur cette nouvelle victime
    if ((*vehicule)->l_vi == NULL){
        (*vehicule)->l_vi = nv_victime;
    }
        //sinon on vas empiler la nouvelle victime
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


const char *nom_type(int type) {
    switch (type) {
        case 1: return "Conducteur";
        case 2: return "Passager";
        case 3: return "Pieton";
        default: return "Autre";
    }
}

const char *nom_genre(int genre) {
    switch (genre) {
        case 1: return "Homme";
        case 2: return "Femme";
        default: return "Inconnu";
    }
}

const char *nom_purpose(int purpose) {
    switch (purpose) {
        case -1:
        case 0: return "Non renseigne";
        case 1: return "Domicile-travail";
        case 2: return "Domicile-ecole";
        case 3: return "Courses";
        case 4: return "Deplacement professionnel";
        case 5: return "Loisirs";
        case 6: return "Autres";
        default: return "Autres";
    }
}

//Remplacement de l'ancien affichage numérique par un affichage détaillé et coloré de l'accident
void afficher_accident(pArbre a, int annee, int id) {
    if (a == NULL) {
        return;
    }
    int nb_vehicules = 0;
    int nb_victimes = 0;
    int nb_tues = 0;
    int nb_graves = 0;
    int nb_legers = 0;
    int nb_indemnes = 0;
    Liste_vehicules *v_courant = a->l_ve;

    // Calcul du nombre de vehicules, de victimes et des differentes gravites
    while (v_courant != NULL) {
        nb_vehicules++;
        Liste_victimes *vi_courant = v_courant->l_vi;
        while (vi_courant != NULL) {
            nb_victimes++;
            if (vi_courant->gravite == 1) {
                nb_indemnes++;
            }
            else if (vi_courant->gravite == 2) {
                nb_tues++;
            }
            else if (vi_courant->gravite == 3) {
                nb_graves++;
            }
            else if (vi_courant->gravite == 4) {
                nb_legers++;
            }
            vi_courant = vi_courant->suivant;
        }
        v_courant = v_courant->suivant;
    }

    // En-tete de l'accident aligne avec le reste du contenu
    printf("\n");
    printf("   %s──────────────────────────────%s\n", ROUGE, RESET);
    printf("   %s| %s %sACCIDENT %d . %08d%s %s |%s\n", ROUGE, RESET, BLANC, annee, id, RESET, ROUGE, RESET);
    printf("   %s──────────────────────────────%s\n\n", ROUGE, RESET);

    // Affichage des vehicules et de leurs victimes
    v_courant = a->l_ve;
    int num_v = 1;

    while (v_courant != NULL) {
        printf("   %s▶%s %sVehicule %d%s %s.%s %s%s%s\n", CYAN, RESET, JAUNE, num_v++, RESET, GRIS, RESET, BLANC, nom_purpose(v_courant->purpose), RESET);
        Liste_victimes *vi_courant = v_courant->l_vi;
        if (vi_courant == NULL) {
            printf("   Aucune victime.\n");
        }
        while (vi_courant != NULL) {
            printf("   - %-12s %-7s %3d ans   ", nom_type(vi_courant->type), nom_genre(vi_courant->genre), vi_courant->age);
            if (vi_courant->gravite == 1) {
                printf("%s● Indemne%s\n", VERT, RESET);
            }
            else if (vi_courant->gravite == 2) {
                printf("%s● Tue%s\n", ROUGE, RESET);
            }
            else if (vi_courant->gravite == 3) {
                printf("%s● Blesse grave%s\n", ORANGE, RESET);
            }
            else if (vi_courant->gravite == 4) {
                printf("%s● Blesse leger%s\n", JAUNE, RESET);
            }
            else {
                printf("%s● Gravite inconnue%s\n", GRIS, RESET);
            }
            vi_courant = vi_courant->suivant;
        }

        // Deux lignes d'ecart entre chaque vehicule
        printf("\n\n");
        v_courant = v_courant->suivant;
    }

    // Total des victimes et resume des gravites a la toute fin
    if (nb_victimes <= 1) {
        printf("   %sTotal des victimes : %d victime%s\n", BLANC, nb_victimes, RESET);
    }
    else {
        printf("   %sTotal des victimes : %d victimes%s\n", BLANC, nb_victimes, RESET);
    }
    printf("   %s● %d tue(s)%s    ", ROUGE, nb_tues, RESET);
    printf("%s● %d grave(s)%s    ", ORANGE, nb_graves, RESET);
    printf("%s● %d leger(s)%s    ", JAUNE, nb_legers, RESET);
    printf("%s● %d indemne(s)%s\n\n", VERT, nb_indemnes, RESET);
}

// Remplacement de l'ancien menu par le menu coloré du deuxième code
void menu_crash(pArbre racine){
    if (racine == NULL){
        printf("Aucune donnee disponible dans le fichier.\n");
        return;
    }

    int choix = 0;
    int annee = 0;
    int id = 0;

    printf("%s─────────────────────────────────────────────────%s\n", BLEU, RESET);
    printf("%s|                                                |%s\n", BLEU, RESET);
    printf("%s|            %sBIENVENUE SUR CRASH TECH%s            |%s\n", BLEU, BLANC, RESET, RESET);
    printf("%s|                                                |%s\n", BLEU, RESET);
    printf("%s─────────────────────────────────────────────────%s\n", BLEU, RESET);

    printf("%sMode selectionne%s : CRASH_DATA - recherche d'accident\n", GRIS, RESET);

    do{
        do{
            printf("\n%sAnnee de l'accident%s (2005-2024)\n", BLANC, RESET);
            printf("%sVotre choix%s : ", VERT, RESET);
            while (scanf("%d", &annee) != 1){
                vider_buffer();
                printf("Entree invalide : ");
            }
            vider_buffer();
            if (annee < 2005 || annee > 2024){
                printf("Erreur : l'annee doit etre entre 2005 et 2024.\n");
            }
        } while (annee < 2005 || annee > 2024);

        do{
            printf("\n%sIdentifiant de l'accident%s\n", BLANC, RESET);
            printf("%sVotre choix%s : ", VERT, RESET);

            while (scanf("%d", &id) != 1){
                vider_buffer();
                printf("Entree invalide : ");
            }
            vider_buffer();
            if (id < 0 || id > 99999999){
                printf("Erreur : l'identifiant doit etre entre 0 et 99999999.\n");
            }
        } while (id < 0 || id > 99999999);

        pArbre trouve = rechercher_accident(racine, calculer_cle(annee, id));

        if (trouve == NULL){
            printf("\n%sAucun accident ne correspond a cette recherche.%s\n", ORANGE, RESET);
        }
        else {
            afficher_accident(trouve, annee, id);
        }

        do{
            printf("\nSouhaitez-vous effectuer une autre recherche ?\n");
            printf("  %s1%s - Oui\n", JAUNE, RESET);
            printf("  %s2%s - Non (quitter)\n", JAUNE, RESET);
            printf("%sVotre choix%s : ", VERT, RESET);
            while (scanf("%d", &choix) != 1){
                vider_buffer();
                printf("Entree invalide. Choix (1 ou 2) : ");
            }
            vider_buffer();
            if (choix != 1 && choix != 2){
                printf("Erreur : entrez 1 ou 2.\n");
            }
        } while (choix != 1 && choix != 2);
    } while (choix == 1);
}

// Ajout de la libération des listes de victimes et de véhicules
void liberer_listes(Liste_vehicules *l) {
    while (l != NULL) {
        Liste_vehicules *suivant_v = l->suivant;
        Liste_victimes *vi = l->l_vi;
        while (vi != NULL) {
            Liste_victimes *suivant_vi = vi->suivant;
            free(vi);
            vi = suivant_vi;
        }
        free(l);
        l = suivant_v;
    }
}

// Libération récursive de tous les nœuds de l'AVL et de leurs listes associées
void liberer_arbre(pArbre a) {
    if (a == NULL){
        return;
    }
    liberer_arbre(a->gauche);
    liberer_arbre(a->droit);
    liberer_listes(a->l_ve);
    free(a);
}

/*int main(int argc, char *argv[]){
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

    // Libération de l'AVL avant la fin du programme
    liberer_arbre(racine);
    return 0;
}
*/
