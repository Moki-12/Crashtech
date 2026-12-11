#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "age_data"
 
#define ROSE    "\033[0;35m"
#define ROUGE   "\033[0;31m"
#define BLEU    "\033[36m"
#define JAUNE   "\033[33m"
#define BLANC   "\033[1;37m"
#define GRIS    "\033[90m"
#define VERT    "\033[32m"
#define RESET   "\033[0m"
 
#define LARGEUR_BARRE 20     // Largeur maximale d'une barre (en nombre de '#')
#define LARGEUR_BARRE_TYPE 10
#define AGE_MAX 120          // Au-dela, l'age est considere comme une donnee aberrante
 
typedef struct chainon {
    int age;
    int tab[3][3]; // Pour chaque age : effectifs selon le type (ligne) et le genre (colonne).
    struct chainon *suivant;
} age_data;
 
typedef struct liste {
    age_data *tete;
} list_age;
 
static void viderBuffer() {    // robustesse
    int c = 0;
    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}
 
age_data *creation(int a) {              // Cree un maillon correspondant a un nouvel age.
    age_data *nv = malloc(sizeof(age_data));
 
    if (nv == NULL) {
        perror("Erreur allocation");
        exit(1);
    }
    nv->age = a;
    nv->suivant = NULL;
 
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            nv->tab[i][j] = 0;
        }
    }
    return nv;
}
 
void remplir_chainon(age_data *a, int g, int t) {
    if (a == NULL) {
        return;
    }
    int indice_g = g - 1;     // Les valeurs du fichier commencent a 1, les indices a 0.
    int indice_t = t - 1;
    if (indice_g >= 0 && indice_g < 3 && indice_t >= 0 && indice_t < 3) {
        a->tab[indice_t][indice_g]++;
    }
}
 
age_data *verif_exist(list_age *l, int age) {  // Recherche un age et cree son maillon s'il n'existe pas.
    if (l == NULL) {
        exit(3);
    }
    age_data *p = l->tete;
    age_data *prece = NULL;
 
    while (p != NULL && p->age < age) {
        prece = p;
        p = p->suivant;
    }
    if (p != NULL && p->age == age) {
        return p;
    }
    age_data *nv = creation(age);  // Insertion a la bonne place : la liste reste triee par age croissant.
    nv->suivant = p;
    if (prece == NULL) {
        l->tete = nv;
    }
    else {
        prece->suivant = nv;
    }
    return nv;
}
 
void libere_liste(list_age *l) {
    if (l == NULL) {
        return;
    }
    age_data *p = l->tete;
    while (p != NULL) {
        age_data *suivant = p->suivant;
        free(p);
        p = suivant;
    }
    l->tete = NULL;
}
 
// Lit le fichier et remplit la liste. Retourne le nombre de lignes inutilisables
// (champ manquant, genre/type non renseigne, annee de naissance ou age aberrant).
long lire_fichier(const char *nom_fichier, list_age *l) {
    if (nom_fichier == NULL || l == NULL) {
        exit(2);
    }
 
    FILE *f = fopen(nom_fichier, "r");
    if (f == NULL) {
        perror("Erreur ouverture fichier");
        exit(2);
    }
 
    char ligne[256];
    long ignorees = 0;
 
    if (fgets(ligne, sizeof(ligne), f) == NULL) {   // Ligne d'en-tete
        fprintf(stderr, "Erreur : fichier vide\n");
        exit(2);
    }
 
    int annee, naissance, genre, type;
 
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        // %*[^;] saute un champ quel que soit son contenu (collision_id, vehicle_id alphanumerique, ...)
        if (sscanf(ligne, "%d;%*[^;];%*[^;];%*[^;];%d;%*[^;];%d;%d",
                   &annee, &type, &genre, &naissance) == 4) {
            int age = annee - naissance;
 
            if (naissance > 0 && age >= 0 && age <= AGE_MAX
                && type >= 1 && type <= 3 && genre >= 1 && genre <= 3) {
                age_data *a_d = verif_exist(l, age);
                remplir_chainon(a_d, genre, type);
            }
            else {
                ignorees++;
            }
        }
        else {
            ignorees++;
        }
    }
    fclose(f);
    return ignorees;
}
 
float calcul_pct(int valeur, int total) {
    if (total == 0) {
        return 0.0f;
    }
    return ((float)valeur / total) * 100.0f;
}
 
int calcul_total_filtre(age_data *a, int filtre_type, int filtre_genre) {
    if (a == NULL) {
        return 0;
    }
    int total = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if ((filtre_type == 0 || filtre_type == i + 1) && (filtre_genre == 0 || filtre_genre == j + 1)) {
                total += a->tab[i][j];
            }
        }
    }
    return total;
}
 
// Plus grand pourcentage affiche. Chaque genre est exprime par rapport a SON propre total
// (comme dans l'affichage), et seuls les genres affiches sont pris en compte.
float calcul_max_pct(list_age *l, int filtre_type, int filtre_genre, int total_h, int total_f) {
    if (l == NULL) {
        return 0.0f;
    }
    float max_pct = 0.0f;
    age_data *courant = l->tete;
    while (courant != NULL) {
        float pct_h = calcul_pct(calcul_total_filtre(courant, filtre_type, 1), total_h);
        float pct_f = calcul_pct(calcul_total_filtre(courant, filtre_type, 2), total_f);
        if ((filtre_genre == 0 || filtre_genre == 1) && pct_h > max_pct) {
            max_pct = pct_h;
        }
        if ((filtre_genre == 0 || filtre_genre == 2) && pct_f > max_pct) {
            max_pct = pct_f;
        }
        courant = courant->suivant;
    }
    return max_pct;
}

// Nombre de '#' : proportionnel au pourcentage, la plus grande barre fait LARGEUR_BARRE.
int calcul_blocs(float pct, float max_pct) {
    if (pct <= 0.0f || max_pct <= 0.0f) {
        return 0;
    }
    int blocs = (int)(pct / max_pct * LARGEUR_BARRE + 0.5f);
    if (blocs < 1) {
        blocs = 1;      // une valeur non nulle reste visible
    }
    if (blocs > LARGEUR_BARRE) {
        blocs = LARGEUR_BARRE;
    }
    return blocs;
}

char *nom_type_age(int t) {
    switch (t) {
        case 1: return "Conducteurs";
        case 2: return "Passagers";
        case 3: return "Pietons";
        default: return "Tous les types";
    }
}

char *nom_genre_age(int s) {
    switch (s) {
        case 1: return "Hommes";
        case 2: return "Femmes";
        default: return "Tous les genres";
    }
}

void affichage_genre(list_age *l, int filtre_type, int filtre_genre, long ignorees) {
    if (l == NULL) {
        return;
    }
    int total_h = 0;
    int total_f = 0;
    int total_s = 0;
    age_data *courant = l->tete;

    // Totaux sur l'ensemble des ages (avec le filtre de type)
    while (courant != NULL) {
        total_h += calcul_total_filtre(courant, filtre_type, 1);
        total_f += calcul_total_filtre(courant, filtre_type, 2);
        total_s += calcul_total_filtre(courant, filtre_type, 3);
        courant = courant->suivant;
    }

    int total_general = total_h + total_f + total_s;
    int afficher_h = 0;
    int afficher_f = 0;
    if (filtre_genre == 0 || filtre_genre == 1) {
        afficher_h = 1;
    }
    if (filtre_genre == 0 || filtre_genre == 2) {
        afficher_f = 1;
    }

    float max_pct = calcul_max_pct(l, filtre_type, filtre_genre, total_h, total_f);
    float pas_pct = 0.0f;
    if (max_pct > 0.0f) {
        pas_pct = max_pct / LARGEUR_BARRE; // pourcentage represente par un '#'
    }

    printf("\n");
    printf("   ----------------------------------------------------------------------\n");
    printf("   |                          %sPYRAMIDE DES AGES%s                          |\n", ROUGE, RESET);
    printf("   ----------------------------------------------------------------------\n");
    printf("   Type    : %s\n", nom_type_age(filtre_type));
    printf("   Genre   : %s\n", nom_genre_age(filtre_genre));
    printf("   Echelle : %s1 # = %.2f %%%s (pourcentage du total de chaque genre)\n", JAUNE, pas_pct, RESET);
    printf("   ----------------------------------------------------------------------\n");
    printf("   %s           HOMMES            %s|     AGE     |%s          FEMMES           %s\n",
           BLEU, RESET, ROSE, RESET);
    printf("   ----------------------------------------------------------------------\n");

    courant = l->tete;

    while (courant != NULL) {
        int nb_h = calcul_total_filtre(courant, filtre_type, 1);
        int nb_f = calcul_total_filtre(courant, filtre_type, 2);

        int effectif_visible = 0;
        if (afficher_h) {
            effectif_visible += nb_h;
        }
        if (afficher_f) {
            effectif_visible += nb_f;
        }

        // On saute les ages sans aucune personne pour le filtre choisi
        if (effectif_visible == 0) {
            courant = courant->suivant;
            continue;
        }

        float pct_h = calcul_pct(nb_h, total_h);
        float pct_f = calcul_pct(nb_f, total_f);

        int bloc_h = 0;
        if (afficher_h) {
            bloc_h = calcul_blocs(pct_h, max_pct);
        }

        int bloc_f = 0;
        if (afficher_f) {
            bloc_f = calcul_blocs(pct_f, max_pct);
        }

        printf("   ");

        // Colonne hommes 
        if (afficher_h) {
            printf("%s%6.2f%%%s  ", BLEU, pct_h, RESET);
            int espaces_h = LARGEUR_BARRE - bloc_h - 1;
            if (espaces_h < 0) {
                espaces_h = 0;
            }
            for (int i = 0; i < espaces_h; i++) {
                printf(" ");
            }
            printf("%s", BLEU);
            for (int i = 0; i < bloc_h; i++) {
                printf("#");
            }
            printf("%s", RESET);
        }
        else {
            for (int i = 0; i < 8 + LARGEUR_BARRE; i++) {
                printf(" ");
            }
        }

        printf(" | %s%3d ans%s |", JAUNE, courant->age, RESET);

        // Colonne femmes 
        if (afficher_f) {
            printf(" %s", ROSE);
            for (int i = 0; i < bloc_f; i++) {
                printf("#");
            }
            printf("%s", RESET);
            int espaces_f = LARGEUR_BARRE - bloc_f + 1;
            for (int i = 0; i < espaces_f; i++) {
                printf(" ");
            }
            printf("%s%6.2f%%%s", ROSE, pct_f, RESET);
        }
        else {
            for (int i = 0; i < LARGEUR_BARRE + 8; i++) {
                printf(" ");
            }
        }
        printf("\n");
        courant = courant->suivant;
    }
    printf("   ----------------------------------------------------------------------\n");
    printf("   BILAN : %s\n", nom_type_age(filtre_type));
    if (filtre_genre == 0) {
        printf("   Nombre total : %d personnes\n", total_general);
        printf("   Total hommes : %5.1f %%\n", calcul_pct(total_h, total_general));
        printf("   Total femmes : %5.1f %%\n", calcul_pct(total_f, total_general));
        if (total_s > 0) {
            printf("   Autre / non renseigne : %5.1f %%\n", calcul_pct(total_s, total_general));
        }
    }
    else if (filtre_genre == 1) {
        printf("   Nombre total : %d hommes\n", total_h);
    }
    else if (filtre_genre == 2) {
        printf("   Nombre total : %d femmes\n", total_f);
    }
    printf("   %sLignes ignorees (donnees manquantes ou aberrantes) : %ld%s\n", GRIS, ignorees, RESET);
    printf("   ----------------------------------------------------------------------\n");
}






// Nombre de '#' pour la vue par type : la plus grande barre fait LARGEUR_BARRE_TYPE.
int calcul_blocs_type(float pct, float max_pct) {
    if (pct <= 0.0f || max_pct <= 0.0f) {
        return 0;
    }
    int blocs = (int)(pct / max_pct * LARGEUR_BARRE_TYPE + 0.5f);
    if (blocs < 1) {
        blocs = 1;      // une valeur non nulle reste visible
    }
    if (blocs > LARGEUR_BARRE_TYPE) {
        blocs = LARGEUR_BARRE_TYPE;
    }
    return blocs;
}

// Plus grand pourcentage affiche dans la vue par type. 
float calcul_max_pct_type(list_age *l, int filtre_type, int filtre_genre, int total_c, int total_p, int total_pi) {
    if (l == NULL) {
        return 0.0f;
    }
    float max_pct = 0.0f;
    age_data *courant = l->tete;
    while (courant != NULL) {
        float pct_c = calcul_pct(calcul_total_filtre(courant, 1, filtre_genre), total_c);
        float pct_p = calcul_pct(calcul_total_filtre(courant, 2, filtre_genre), total_p);
        float pct_pi = calcul_pct(calcul_total_filtre(courant, 3, filtre_genre), total_pi);
        if ((filtre_type == 0 || filtre_type == 1) && pct_c > max_pct) {
            max_pct = pct_c;
        }
        if ((filtre_type == 0 || filtre_type == 2) && pct_p > max_pct) {
            max_pct = pct_p;
        }
        if ((filtre_type == 0 || filtre_type == 3) && pct_pi > max_pct) {
            max_pct = pct_pi;
        }
        courant = courant->suivant;
    }
    return max_pct;
}


void affichage_type(list_age *l, int filtre_type, int filtre_genre, long ignorees) {
    if (l == NULL) {
        return;
    }
    int total_c = 0;
    int total_p = 0;
    int total_pi = 0;
    age_data *courant = l->tete;

    // Totaux sur l'ensemble des ages (avec le filtre de genre)
    while (courant != NULL) {
        total_c += calcul_total_filtre(courant, 1, filtre_genre);
        total_p += calcul_total_filtre(courant, 2, filtre_genre);
        total_pi += calcul_total_filtre(courant, 3, filtre_genre);
        courant = courant->suivant;
    }

    int afficher_c = 0;
    int afficher_p = 0;
    int afficher_pi = 0;
    if (filtre_type == 0 || filtre_type == 1) {
        afficher_c = 1;
    }
    if (filtre_type == 0 || filtre_type == 2) {
        afficher_p = 1;
    }
    if (filtre_type == 0 || filtre_type == 3) {
        afficher_pi = 1;
    }
    int total_general = 0;
    if (afficher_c) {
        total_general += total_c;
    }
    if (afficher_p) {
        total_general += total_p;
    }
    if (afficher_pi) {
        total_general += total_pi;
    }
    float max_pct = calcul_max_pct_type(l, filtre_type, filtre_genre, total_c, total_p, total_pi);
    float pas_pct = 0.0f;
    if (max_pct > 0.0f) {
        pas_pct = max_pct / LARGEUR_BARRE_TYPE; // pourcentage represente par un '#'
    }
    printf("\n");
    printf("   ------------------------------------------------------------------------\n");
    printf("   |                         %sREPARTITION PAR TYPE%s                         |\n", ROUGE, RESET);
    printf("   ------------------------------------------------------------------------\n");
    printf("   Type    : %s\n", nom_type_age(filtre_type));
    printf("   Genre   : %s\n", nom_genre_age(filtre_genre));
    printf("   Echelle : %s1 # = %.2f %%%s (pourcentage du total de chaque type)\n", JAUNE, pas_pct, RESET);
    printf("   ------------------------------------------------------------------------\n");
    printf("   %s  AGE  %s |", BLANC, RESET);
    if (afficher_c) {
        printf(" %s%-19s%s ", VERT, "Conducteurs", RESET);
    }
    else {
        for (int i = 0; i < 21; i++) {
            printf(" ");
        }
    }
    if (afficher_p) {
        printf(" %s%-19s%s ", BLEU, "Passagers", RESET);
    }
    else {
        for (int i = 0; i < 21; i++) {
            printf(" ");
        }
    }
    if (afficher_pi) {
        printf(" %s%-19s%s ", ROUGE, "Pietons", RESET);
    }
    else {
        for (int i = 0; i < 21; i++) {
            printf(" ");
        }
    }
    printf("\n");
    printf("   ------------------------------------------------------------------------\n");

    courant = l->tete;
    while (courant != NULL) {
        int nb_c = calcul_total_filtre(courant, 1, filtre_genre);
        int nb_p = calcul_total_filtre(courant, 2, filtre_genre);
        int nb_pi = calcul_total_filtre(courant, 3, filtre_genre);

        int effectif_visible = 0;
        if (afficher_c) {
            effectif_visible += nb_c;
        }
        if (afficher_p) {
            effectif_visible += nb_p;
        }
        if (afficher_pi) {
            effectif_visible += nb_pi;
        }

        // On saute les ages sans aucune personne pour le filtre choisi
        if (effectif_visible == 0) {
            courant = courant->suivant;
            continue;
        }
        float pct_c = calcul_pct(nb_c, total_c);
        float pct_p = calcul_pct(nb_p, total_p);
        float pct_pi = calcul_pct(nb_pi, total_pi);
        int bloc_c = 0;
        if (afficher_c) {
            bloc_c = calcul_blocs_type(pct_c, max_pct);
        }
        int bloc_p = 0;
        if (afficher_p) {
            bloc_p = calcul_blocs_type(pct_p, max_pct);
        }
        int bloc_pi = 0;
        if (afficher_pi) {
            bloc_pi = calcul_blocs_type(pct_pi, max_pct);
        }
        printf("   %s%3d ans%s |", JAUNE, courant->age, RESET);

        // Colonne conducteurs
        if (afficher_c) {
            printf(" %s%6.2f%%%s ", VERT, pct_c, RESET);
            printf("%s", VERT);
            for (int i = 0; i < bloc_c; i++) {
                printf("#");
            }
            printf("%s", RESET);
            for (int i = 0; i < LARGEUR_BARRE_TYPE - bloc_c; i++) {
                printf(" ");
            }
            printf("  ");
        }
        else {
            for (int i = 0; i < 21; i++) {
                printf(" ");
            }
        }

        // Colonne passagers
        if (afficher_p) {
            printf(" %s%6.2f%%%s ", BLEU, pct_p, RESET);
            printf("%s", BLEU);
            for (int i = 0; i < bloc_p; i++) {
                printf("#");
            }
            printf("%s", RESET);
            for (int i = 0; i < LARGEUR_BARRE_TYPE - bloc_p; i++) {
                printf(" ");
            }
            printf("  ");
        }
        else {
            for (int i = 0; i < 21; i++) {
                printf(" ");
            }
        }

        // Colonne pietons
        if (afficher_pi) {
            printf(" %s%6.2f%%%s ", ROUGE, pct_pi, RESET);
            printf("%s", ROUGE);
            for (int i = 0; i < bloc_pi; i++) {
                printf("#");
            }
            printf("%s", RESET);
            for (int i = 0; i < LARGEUR_BARRE_TYPE - bloc_pi; i++) {
                printf(" ");
            }
            printf("  ");
        }
        else {
            for (int i = 0; i < 21; i++) {
                printf(" ");
            }
        }
        printf("\n");
        courant = courant->suivant;
    }
    printf("   ------------------------------------------------------------------------\n");
    printf("   BILAN : %s - %s\n", nom_type_age(filtre_type), nom_genre_age(filtre_genre));
    printf("   Nombre total : %d personnes\n", total_general);
    if (filtre_type == 0) {
        printf("   Total conducteurs : %5.1f %%\n", calcul_pct(total_c, total_general));
        printf("   Total passagers   : %5.1f %%\n", calcul_pct(total_p, total_general));
        printf("   Total pietons     : %5.1f %%\n", calcul_pct(total_pi, total_general));
    }
    printf("   %sLignes ignorees (donnees manquantes ou aberrantes) : %ld%s\n", GRIS, ignorees, RESET);
    printf("   ------------------------------------------------------------------------\n");
}





 
void menu_age(list_age *l, long ignorees) {
    if (l == NULL) {
        return;
    }
    int choix = 0;
    int filtre_genre = 0;
    int filtre_type = 0;
 
    printf("%s-------------------------------------------------%s\n", BLEU, RESET);
    printf("%s|                                               |%s\n", BLEU, RESET);
    printf("%s|%s            %sBIENVENUE SUR CRASH TECH%s          %s|%s\n", BLEU, RESET, BLANC, RESET, BLEU, RESET);
    printf("%s|                                               |%s\n", BLEU, RESET);
    printf("%s-------------------------------------------------%s\n", BLEU, RESET);
    printf("%sMode selectionne%s : AGE_DATA - statistiques par age\n", GRIS, RESET);


    do {/*
        // Choix de la vue : par genre ou par type de personne
        do {
            printf("\n%sAffichage de la repartition%s\n", BLANC, RESET);
            printf("  %s1%s - Par genre (hommes / femmes)\n", JAUNE, RESET);
            printf("  %s2%s - Par type de personne (conducteurs / passagers / pietons)\n", JAUNE, RESET);
            printf("%sVotre choix%s : ", VERT, RESET);
 
            while (scanf("%d", &vue) != 1) {
                viderBuffer();
                printf("Entree invalide : ");
            }
            viderBuffer();
            if (vue < 1 || vue > 2) {
                printf("Erreur : entrez 1 ou 2.\n");
            }
        } while (vue < 1 || vue > 2);*/
 
        // Filtre sur le genre
        do {
            printf("\n%sGenre de la personne%s\n", BLANC, RESET);
            printf("  %s0%s - Tous\n", JAUNE, RESET);
            printf("  %s1%s - Hommes\n", JAUNE, RESET);
            printf("  %s2%s - Femmes\n", JAUNE, RESET);
            printf("%sVotre choix%s : ", VERT, RESET);
 
            while (scanf("%d", &filtre_genre) != 1) {
                viderBuffer();
                printf("Entree invalide :");
            }
            viderBuffer();
            if (filtre_genre < 0 || filtre_genre > 2) {
                printf("Erreur : entrez un chiffre entre 0 et 2.\n");
            }
        } while (filtre_genre < 0 || filtre_genre > 2);
 
        // Filtre sur le type de personne
        do {
            printf("\n%sType de personne%s\n", BLANC, RESET);
            printf("  %s0%s - Tous\n", JAUNE ,RESET);
            printf("  %s1%s - Conducteurs\n", JAUNE ,RESET);
            printf("  %s2%s - Passagers\n", JAUNE, RESET);
            printf("  %s3%s - Pietons\n", JAUNE, RESET);
            printf("%sVotre choix%s : ", VERT, RESET);
 
            while (scanf("%d", &filtre_type) != 1) {
                viderBuffer();
                printf("Entree invalide : ");
            }
            viderBuffer();
            /*if (filcy_crash_tech_big_shuffled.csvtre_type < 0 || filtre_type > 3) {
                printf("Erreur : entrez un chiffre entre 0 et 3.\n");
            }*/
        } while (filtre_type < 0 || filtre_type > 3);
 
        if (filtre_genre != 0) {
      affichage_type(l, filtre_type, filtre_genre, ignorees);
  
        }
        else {
            affichage_genre(l, filtre_type, filtre_genre, ignorees);
        }
 
        do {
            printf("\nSouhaitez-vous consulter d'autres statistiques ?\n");
            printf("  1 - Oui\n");
            printf("  2 - Non (quitter)\n");
            printf("%sVotre choix%s : ", VERT, RESET);
            while (scanf("%d", &choix) != 1) {
                viderBuffer();
                printf("Entree invalide. Choix (1 ou 2) : ");
            }
            viderBuffer();
            if (choix != 1 && choix != 2) {
                printf("Erreur : entrez 1 ou 2.\n");
            }
        } while (choix != 1 && choix != 2);
    } while (choix == 1);
}

 
/*int main(int argc, char **argv) {
    char *nom_fichier;
 
    if (argc == 2) {
        nom_fichier = argv[1];
    }
    else if (argc == 3 && strcmp(argv[1], "AGE_DATA") == 0) {
        nom_fichier = argv[2];
    }
    else {
        fprintf(stderr, "Usage : %s AGE_DATA <fichier.csv>\n", argv[0]);
        return 1;
    }
 
    list_age *Liste = malloc(sizeof(list_age));
    if (Liste == NULL) {
        perror("Erreur allocation liste");
        return 1;
    }
    Liste->tete = NULL;
    long ignorees = lire_fichier(nom_fichier, Liste);
    menu_age(Liste, ignorees);
    libere_liste(Liste);
    free(Liste);
    return 0;
}*/
 
