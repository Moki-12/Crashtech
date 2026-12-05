#include <stdlib.h>
#include <stdio.h>
#include <string.h>
//#include "age_data.h"

#define ROSE    "\033[0;35m"
#define ROUGE   "\033[0;31m"
#define BLEU  "\033[36m"
#define JAUNE "\033[33m"
#define BLANC "\033[1;37m"
#define GRIS  "\033[90m"
#define VERT  "\033[32m"
#define RESET "\033[0m"

#define PAS_PCT_GENRE 0.2f

#define LARGEUR_BARRE_GENRE 20
#define LARGEUR_BARRE_TYPE 10

typedef struct chainon {
    int age;
    int tab[3][3]; // Pour chaque âge on conserve les effectifs selon les 3 types de personnes et les 3 genres.
    struct chainon *suivant;
} age_data;

typedef struct liste {
    age_data *tete;
} list_age;


void viderBuffer() {    // robustesse
    int c = 0;

    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}



age_data *creation(int a) {              // Crée un maillon correspondant à un nouvel âge.
    age_data *nv = malloc(sizeof(age_data));

    if (nv == NULL) {
        perror("Erreur allocation");
        exit(1);
    }
    nv->age = a;
    nv->suivant = NULL;

    // Tous les effectifs sont initialisés à zéro avant de commencer à compter.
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
    int indice_g = g - 1;     // Les valeurs du fichier commencent à 1 mais les indices du tableau qui commencent à 0.
    int indice_t = t - 1;
    if (indice_g >= 0 && indice_g < 3 && indice_t >= 0 && indice_t < 3) {
        a->tab[indice_t][indice_g]++;     // On incrémente la case correspondant à la combinaison du type et du genre.
    }
}

void ajouter(list_age *l, age_data *a) {
    if (l == NULL || a == NULL) {
        return;
    }
    // Le nouveau maillon devient la tête de la liste
    a->suivant = l->tete;
    l->tete = a;
}

age_data *verif_exist(list_age *l, int age) {  // Recherche un âge dans la liste et crée son maillon s'il n'existe pas.
    if (l == NULL) {
        exit(3);
    }
    age_data *p = l->tete;
    age_data *prece = NULL;

    while (p != NULL && p->age < age) {
        prece = p;
        p = p->suivant;
    }
    if (p != NULL && p->age == age) {  // Si l'âge existe déjà, on réutilise son maillon pour éviter les doublons.
        return p;
    }
    age_data *nv = creation(age);  // Sinon, le nouveau maillon est inséré à la bonne position pour conserver l'ordre croissant.
    nv->suivant = p;
    if (prece == NULL) {
        l->tete = nv;
    }
    else {
        prece->suivant = nv;
    }
    return nv;
}


void libere_liste(list_age *l) {  // Libère les maillons créés dynamiquement.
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




/*void lire_ficher(FILE *f, age_data *a_d,
                 char *nom_fichier, list_age *l) {

    if (nom_fichier == NULL || l == NULL) {
        exit(2);
    }

    f = fopen(nom_fichier, "r");

    if (f == NULL) {
        perror("Erreur ouverture fichier");
        exit(2);
    }

    char ligne[200];


    if (fgets(ligne, sizeof(ligne), f) == NULL) {
        fclose(f);
        return;
    }
    int age;
    int annee;
    int naissance;
    int gender;
    int types;

    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        if (sscanf(ligne, "%d;%*d;%*d;%*d;%d;%*d;%d;%d",&annee, &types, &gender, &naissance) == 4) {
            age = annee - naissance;

            if (age >= 0 && types >= 1 && types <= 3 && gender >= 1 && gender <= 3) {
                a_d = verif_exist(l, age);
                remplir_chainon(a_d, gender, types);
            }
        }
    }
    fclose(f);
}*/


float calcul_pct(int valeur, int total) { // Convertit un effectif en pourcentage par rapport au total choisi.
    if (total == 0) {
        return 0.0f;
    }
    return ((float)valeur / total) * 100.0f; // Résultat en décimal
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

float calcul_max_pct(list_age *l, int filtre_type, int filtre_genre, int total_general) {
    if (l == NULL || total_general <= 0) {
        return 0.0f;
    }
    float max_pct = 0.0f;
    age_data *courant = l->tete;
    while (courant != NULL) {
        int nb_h = calcul_total_filtre(courant, filtre_type, 1);
        int nb_f = calcul_total_filtre(courant, filtre_type, 2);

        // On recherche le plus grand pourcentage observé afin de proportionner toutes les barres à une même échelle.
        float pct_h = calcul_pct(nb_h, total_general);
        float pct_f = calcul_pct(nb_f, total_general);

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

int calcul_blocs_max(float pct, float max_pct, float pas_pct, int largeur_max) {
    if (pct <= 0.0f || max_pct <= 0.0f || largeur_max <= 0) {
        return 0;
    }

    // On détermine le nombre de blocs correspondant à la largeur maximale.
    int blocs_max = (int)(max_pct / pas_pct);
    if (blocs_max < 1) {
        blocs_max = 1;
    }
    if (blocs_max > largeur_max) {
        blocs_max = largeur_max;
    }

    // Chaque barre est proportionnelle au maximum : une valeur égale au maximum occupe toute la largeur disponible.
    int blocs = (int)((pct / max_pct) * blocs_max);
    if (blocs == 0 && pct >= pas_pct) {
        blocs = 1;
    }
    if (blocs > largeur_max) {
        blocs = largeur_max;
    }
    return blocs;
}

char *nom_type(int t) { 
    switch (t) {
        case 1: return "Conducteurs";
        case 2: return "Passagers";
        case 3: return "Pietons";
        default: return "Tous les types";
    }
}

char *nom_genre(int s) { 
    switch (s) {
        case 1: return "Hommes";
        case 2: return "Femmes";
        case 3: return "Sans genre";
        default: return "Tous les genres";
    }
}

void afficher_colonne_barre(float pct, float pas_pct, int largeur_max, char *couleur) {
    int bloc = (int)(pct / pas_pct);
    if (bloc < 0) {
        bloc = 0;
    }
    if (bloc > largeur_max) { // Limite le nombre de # pour éviter que la barre dépasse la largeur prévue.
        bloc = largeur_max;
    }
    printf("%5.1f%% %s", pct, couleur);
    for (int i = 0; i < bloc; i++) {
        printf("#");
    }
    printf("%s", RESET);

    // Les espaces restants permettent de conserver une largeur identique pour toutes les lignes.
    for (int i = bloc; i < largeur_max; i++) {
        printf(" ");
    }
}

void affichage(list_age *l, int filtre_type, int filtre_genre) {
    if (l == NULL) {
        return;
    }
    int total_h = 0;
    int total_f = 0;
    age_data *courant = l->tete;

    // On calcule les totaux sur l'ensemble des âges 
    while (courant != NULL) {
        total_h += calcul_total_filtre(courant, filtre_type, 1);
        total_f += calcul_total_filtre(courant, filtre_type, 2);
        courant = courant->suivant;
    }

    int total_general = total_h + total_f;
    float max_pct = calcul_max_pct(l, filtre_type, filtre_genre, total_general);

    printf("\n");
    printf("   ──────────────────────────────────────────────────────────────\n");
    printf("   |                 %sPYRAMIDE DES AGES%s\n                     |", ROUGE, RESET);         
    printf("   ───────────────────────────────────────────────────────────────\n");
    printf("   Type : %s\n", nom_type(filtre_type));
    printf("   --------------------------------------------------------------\n");
    printf("           %sHOMMES%s          AGE          %sFEMMES%s          (1# = 0.2%)\n", BLEU, RESET, ROSE, RESET);
    printf("   --------------------------------------------------------------\n");

    courant = l->tete;

    while (courant != NULL) {
        int nb_h = calcul_total_filtre(courant, filtre_type, 1);
        int nb_f = calcul_total_filtre(courant, filtre_type, 2);

        float pct_h = calcul_pct(nb_h, total_general);
        float pct_f = calcul_pct(nb_f, total_general);

        int bloc_h = calcul_blocs_max(pct_h, max_pct, PAS_PCT_GENRE, LARGEUR_BARRE_GENRE);
        int bloc_f = calcul_blocs_max(pct_f, max_pct, PAS_PCT_GENRE, LARGEUR_BARRE_GENRE);

        printf("   ");

        if (filtre_genre == 0 || filtre_genre == 1) {

            // On soustrait bloc_h à la largeur totale pour placer les # à droite de la colonne des hommes.
            for (int i = 0; i < LARGEUR_BARRE_GENRE - bloc_h; i++) {
                printf(" ");
            }
            printf("%s", BLEU);
            for (int i = 0; i < bloc_h; i++) {
                printf("#");
            }
            printf("%s", RESET);
        }
        else {
            // Si les hommes ne sont pas sélectionnés, on réserve tout de même leur emplacement pour garder l'alignement.
            for (int i = 0; i < LARGEUR_BARRE_GENRE; i++) {
                printf(" ");
            }
        }

        printf(" | %s%3d ans%s | ", JAUNE, courant->age, RESET);

        if (filtre_genre == 0 || filtre_genre == 2) {
            printf("%s", ROSE);
            for (int i = 0; i < bloc_f; i++) {
                printf("#");
            }
            printf("%s", RESET);
        }

        // On complète la partie droite avec des espaces pour que la colonne des femmes conserve une largeur fixe.
        for (int i = bloc_f; i < LARGEUR_BARRE_GENRE; i++) {
             printf(" ");
    }
    }
    // Si les femmes ne sont pas sélectionnées, on réserve leur emplacement dans l'affichage.
    else {
            for (int i = 0; i < LARGEUR_BARRE_GENRE; i++) {
                printf(" ");
            }
        }

        printf("\n");
        courant = courant->suivant;
    }


    printf("   --------------------------------------------------------------\n");
    printf("   Total par type : %s\n", nom_type(filtre_type));
    printf("   Total hommes     : %5.1f %%\n", calcul_pct(total_h, total_general));
    printf("   Total femmes     : %5.1f %%\n", calcul_pct(total_f, total_general));
    printf("   --------------------------------------------------------------\n");
    printf("   TOTAL GENERAL    : %d personnes\n", total_general);
    printf("   ==============================================================\n");
}

/* 

printf("   --------------------------------------------------------------\n");
printf("   BILAN : %s\n", nom_type(filtre_type));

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
printf("   --------------------------------------------------------------\n");
*/


void menu(list_age *l) {
    if (l == NULL) {
        return;
    }
    int choix = 0;
    int filtre_genre = 0;
    int filtre_type = 0;

    printf("%s─────────────────────────────────────────────────%s\n", BLEU, RESET);
    printf("%s|                                                |%s\n", BLEU, RESET);
    printf("%s|            BIENVENUE SUR CRASH TECH            |%s\n", BLEU, RESET);
    printf("%s|                                                |%s\n", BLEU, RESET);
    printf("%s─────────────────────────────────────────────────%s\n", BLEU, RESET);
    printf("  %sMode selectionne%s : AGE_DATA - statistiques par age\n", GRIS, RESET);

    do {
        do {
            printf("\n%sGenre de la personne%s\n", BLANC, RESET);
            printf("  %s0%s - Tous\n", JAUNE, RESET);
            printf("  %s1%s - Hommes\n", JAUNE, RESET);
            printf("  %s2%s - Femmes\n", JAUNE, RESET);
            printf("%sVotre choix%s : ", VERT, RESET);

            while (scanf("%d", &filtre_genre) != 1) {
                viderBuffer();
                printf("%sEntree invalide%s : ", GRIS, RESET);
            }
            viderBuffer();
            if (filtre_genre < 0 || filtre_genre > 2) {
                printf("%sErreur : entrez un chiffre entre 0 et 2.%s\n", GRIS, RESET);
            }
        } while (filtre_genre < 0 || filtre_genre > 2);

        do {
            printf("\n%sType de personne%s\n", BLANC, RESET);
            printf("  %s0%s - Tous\n", JAUNE, RESET);
            printf("  %s1%s - Conducteurs\n", JAUNE, RESET);
            printf("  %s2%s - Passagers\n", JAUNE, RESET);
            printf("  %s3%s - Pietons\n", JAUNE, RESET);
            printf("%sVotre choix%s : ", VERT, RESET);

            while (scanf("%d", &filtre_type) != 1) {
                viderBuffer();
                printf("%sEntree invalide%s : ", GRIS, RESET);
            }
            viderBuffer();
            if (filtre_type < 0 || filtre_type > 3) {
                printf("%sErreur : entrez un chiffre entre 0 et 3.%s\n", GRIS, RESET);
            }
        } while (filtre_type < 0 || filtre_type > 3);

        affichage(l, filtre_type, filtre_genre);

        do {
            printf("\nSouhaitez-vous consulter d'autres statistiques ?\n");
            printf("  1 - Oui\n");
            printf("  2 - Non (quitter)\n");
            printf("%sVotre choix%s : ", VERT, RESET);
            while (scanf("%d", &choix) != 1) {
                viderBuffer();
                printf("%sEntree invalide. Choix (1 ou 2)%s : ", GRIS, RESET);
            }
            viderBuffer();
            if (choix != 1 && choix != 2) {
                printf("%sErreur : entrez 1 ou 2.%s\n", GRIS, RESET);
            }
        } while (choix != 1 && choix != 2);
    } while (choix == 1);
}

int main(int argc, char **argv) {
    char *nom_fichier;

    if (argc == 2) {
        nom_fichier = argv[1];
    }
    else if (argc == 3 &&
             strcmp(argv[1], "AGE_DATA") == 0) {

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
    lire_ficher(NULL, NULL, nom_fichier, Liste);
    menu(Liste);
    libere_liste(Liste);
    free(Liste);
    return 0;
}
