
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define TITRE   "\033[1;36m"
#define AGE_COL "\033[1;33m"
#define BLEU    "\033[0;34m"
#define ROSE    "\033[0;35m"
#define ROUGE   "\033[0;31m"
#define VERT    "\033[0;32m"
#define RESET   "\033[0m"

#define PAS_PCT_GENRE 0.2f
#define PAS_PCT_TYPE 10.0f

#define LARGEUR_BARRE_GENRE 20
#define LARGEUR_BARRE_TYPE 10

typedef struct chainon {
    int age;
    int tab[3][3];
    struct chainon *suivant;
} age_data;

typedef struct liste {
    age_data *tete;
} list_age;


/* Vider le buffer */

void viderBuffer() {
    int c = 0;

    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}


/* Creation d'un chainon */

age_data *creation(int a) {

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


/* Remplissage du tableau */

void remplir_chainon(age_data *a, int g, int t) {

    if (a == NULL) {
        return;
    }

    int indice_g = g - 1;
    int indice_t = t - 1;

    if (indice_g >= 0 && indice_g < 3 &&
        indice_t >= 0 && indice_t < 3) {

        a->tab[indice_t][indice_g]++;
    }
}


/* Ajout d'un chainon */

void ajouter(list_age *l, age_data *a) {

    if (l == NULL || a == NULL) {
        return;
    }

    a->suivant = l->tete;
    l->tete = a;
}


/* Recherche d'un age et insertion triee */

age_data *verif_exist(list_age *l, int age) {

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

    age_data *nv = creation(age);

    nv->suivant = p;

    if (prece == NULL) {
        l->tete = nv;
    }
    else {
        prece->suivant = nv;
    }

    return nv;
}


/* Liberation de la liste */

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


/* Lecture du fichier CSV */

void lire_ficher(FILE *f, age_data *a_d,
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

    /* Ignorer l'en-tete */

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

        if (sscanf(ligne,
                   "%d;%*d;%*d;%*d;%d;%*d;%d;%d",
                   &annee, &types, &gender, &naissance) == 4) {

            age = annee - naissance;

            if (age >= 0 &&
                types >= 1 && types <= 3 &&
                gender >= 1 && gender <= 3) {

                a_d = verif_exist(l, age);

                remplir_chainon(a_d, gender, types);
            }
        }
    }

    fclose(f);
}


/* Calcul d'un pourcentage */

float calcul_pct(int valeur, int total) {

    if (total == 0) {
        return 0.0f;
    }

    return ((float)valeur / total) * 100.0f;
}


/* Calcul du total selon les filtres */

int calcul_total_filtre(age_data *a,
                        int filtre_type,
                        int filtre_genre) {

    if (a == NULL) {
        return 0;
    }

    int total = 0;

    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 3; j++) {

            if ((filtre_type == 0 || filtre_type == i + 1) &&
                (filtre_genre == 0 || filtre_genre == j + 1)) {

                total += a->tab[i][j];
            }
        }
    }

    return total;
}


/* Nom du type */

char *nom_type(int t) {

    switch (t) {

        case 1: return "Conducteurs";
        case 2: return "Passagers";
        case 3: return "Pietons";

        default: return "Tous les types";
    }
}


/* Nom du genre */

char *nom_genre(int s) {

    switch (s) {

        case 1: return "Hommes";
        case 2: return "Femmes";
        case 3: return "Sans genre";

        default: return "Tous les genres";
    }
}


/* Affichage d'une barre */

void afficher_colonne_barre(float pct,
                            float pas_pct,
                            int largeur_max,
                            char *couleur) {

    int bloc = (int)(pct / pas_pct);

    if (bloc < 0) {
        bloc = 0;
    }

    if (bloc > largeur_max) {
        bloc = largeur_max;
    }

    printf("%5.1f%% %s", pct, couleur);

    for (int i = 0; i < bloc; i++) {
        printf("#");
    }

    printf("%s", RESET);

    for (int i = bloc; i < largeur_max; i++) {
        printf(" ");
    }
}


/* PYRAMIDE DES AGES */

void affichage_genre(list_age *l,
                     int filtre_type,
                     int filtre_genre) {

    if (l == NULL) {
        return;
    }

    int total_h = 0;
    int total_f = 0;
    int total_s = 0;

    age_data *courant = l->tete;

    /* Calcul des trois totaux */

    while (courant != NULL) {

        total_h += calcul_total_filtre(courant, filtre_type, 1);

        total_f += calcul_total_filtre(courant, filtre_type, 2);

        total_s += calcul_total_filtre(courant, filtre_type, 3);

        courant = courant->suivant;
    }

    /* Le total general comprend les trois genres */

    int total_general = total_h + total_f + total_s;

    printf("\n");
    printf("==============================================================\n");

    printf("%s                    PYRAMIDE DES AGES%s\n",
           TITRE, RESET);

    printf("==============================================================\n");

    printf("Type : %s\n", nom_type(filtre_type));

    printf("--------------------------------------------------------------\n");

    printf("       %sHOMMES%s          AGE          %sFEMMES%s\n",
           BLEU, RESET, ROSE, RESET);

    printf("--------------------------------------------------------------\n");

    courant = l->tete;

    while (courant != NULL) {

        int nb_h = calcul_total_filtre(courant, filtre_type, 1);

        int nb_f = calcul_total_filtre(courant, filtre_type, 2);

        float pct_h = calcul_pct(nb_h, total_general);

        float pct_f = calcul_pct(nb_f, total_general);

        int bloc_h = (int)(pct_h / PAS_PCT_GENRE);

        int bloc_f = (int)(pct_f / PAS_PCT_GENRE);

        if (bloc_h > LARGEUR_BARRE_GENRE) {
            bloc_h = LARGEUR_BARRE_GENRE;
        }

        if (bloc_f > LARGEUR_BARRE_GENRE) {
            bloc_f = LARGEUR_BARRE_GENRE;
        }

        /* HOMMES : barre a gauche */

        if (filtre_genre == 0 || filtre_genre == 1) {

            for (int i = 0;
                 i < LARGEUR_BARRE_GENRE - bloc_h;
                 i++) {

                printf(" ");
            }

            printf("%s", BLEU);

            for (int i = 0; i < bloc_h; i++) {
                printf("#");
            }

            printf("%s", RESET);
        }
        else {

            for (int i = 0; i < LARGEUR_BARRE_GENRE; i++) {
                printf(" ");
            }
        }

        /* AGE AU CENTRE */

        printf(" | %3d ans | ", courant->age);

        /* FEMMES : barre a droite */

        if (filtre_genre == 0 || filtre_genre == 2) {

            printf("%s", ROSE);

            for (int i = 0; i < bloc_f; i++) {
                printf("#");
            }

            printf("%s", RESET);
        }

        printf("\n");

        courant = courant->suivant;
    }

    printf("--------------------------------------------------------------\n");

    /* Pourcentages calcules sur le total des trois genres */

    printf("Total hommes     : %5.1f %%\n",
           calcul_pct(total_h, total_general));

    printf("Total femmes     : %5.1f %%\n",
           calcul_pct(total_f, total_general));

    printf("Total sans genre : %5.1f %%\n",
           calcul_pct(total_s, total_general));

    printf("--------------------------------------------------------------\n");

    printf("TOTAL GENERAL    : %d personnes\n", total_general);

    printf("==============================================================\n");
}


/* REPARTITION PAR TYPE */

void affichage_type(list_age *l,
                    int filtre_type,
                    int filtre_genre) {

    if (l == NULL) {
        return;
    }

    int total_retenu = 0;

    age_data *courant = l->tete;

    while (courant != NULL) {

        total_retenu += calcul_total_filtre(
            courant, filtre_type, filtre_genre
        );

        courant = courant->suivant;
    }

    printf("\n");
    printf("==================================================================\n");

    printf("%s REPARTITION PAR TYPE - %-21s%s\n",
           TITRE, nom_genre(filtre_genre), RESET);

    printf("==================================================================\n");

    printf("%s  AGE      | CONDUCTEURS       PASSAGERS         PIETONS%s\n",
           ROUGE, RESET);

    printf("------------------------------------------------------------------\n");

    courant = l->tete;

    while (courant != NULL) {

        int total_age = calcul_total_filtre(courant, 0, filtre_genre);

        int nb_cond = calcul_total_filtre(courant, 1, filtre_genre);

        int nb_pass = calcul_total_filtre(courant, 2, filtre_genre);

        int nb_piet = calcul_total_filtre(courant, 3, filtre_genre);

        float pct_cond = calcul_pct(nb_cond, total_age);

        float pct_pass = calcul_pct(nb_pass, total_age);

        float pct_piet = calcul_pct(nb_piet, total_age);

        printf(" %s%3d ans%s | ",
               AGE_COL, courant->age, RESET);

        if (filtre_type == 0 || filtre_type == 1) {

            afficher_colonne_barre(
                pct_cond, PAS_PCT_TYPE,
                LARGEUR_BARRE_TYPE, BLEU
            );
        }
        else {
            printf("       %-*s", LARGEUR_BARRE_TYPE, "");
        }

        printf("  ");

        if (filtre_type == 0 || filtre_type == 2) {

            afficher_colonne_barre(
                pct_pass, PAS_PCT_TYPE,
                LARGEUR_BARRE_TYPE, ROSE
            );
        }
        else {
            printf("       %-*s", LARGEUR_BARRE_TYPE, "");
        }

        printf("  ");

        if (filtre_type == 0 || filtre_type == 3) {

            afficher_colonne_barre(
                pct_piet, PAS_PCT_TYPE,
                LARGEUR_BARRE_TYPE, VERT
            );
        }
        else {
            printf("       %-*s", LARGEUR_BARRE_TYPE, "");
        }

        putchar('\n');

        courant = courant->suivant;
    }

    printf("------------------------------------------------------------------\n");

    printf("Victimes retenues : %d\n", total_retenu);

    printf("==================================================================\n");
}


/* MENU */

void menu(list_age *l) {

    if (l == NULL) {
        return;
    }

    int choix = 0;
    int filtre_genre = 0;
    int filtre_type = 0;

    printf("============================\n");
    printf("    STATISTIQUES PAR AGE\n");
    printf("============================\n");

    do {

        /* Choix du genre */

        do {

            printf("\nChoisissez le genre de la personne :\n");

            printf(" -0 Tous\n");
            printf(" -1 Homme\n");
            printf(" -2 Femme\n");
            printf(" -3 Sans genre\n");

            printf("Choix : ");

            while (scanf("%d", &filtre_genre) != 1) {
                viderBuffer();
                printf("Entree invalide : ");
            }

            viderBuffer();

            if (filtre_genre < 0 || filtre_genre > 3) {
                printf("Erreur : entrez un chiffre entre 0 et 3.\n");
            }

        } while (filtre_genre < 0 || filtre_genre > 3);


        /* Choix du type */

        do {

            printf("\nChoisissez le type de personne :\n");

            printf(" -0 Tous\n");
            printf(" -1 Conducteur\n");
            printf(" -2 Passager\n");
            printf(" -3 Pieton\n");

            printf("Choix : ");

            while (scanf("%d", &filtre_type) != 1) {
                viderBuffer();
                printf("Entree invalide : ");
            }

            viderBuffer();

            if (filtre_type < 0 || filtre_type > 3) {
                printf("Erreur : entrez un chiffre entre 0 et 3.\n");
            }

        } while (filtre_type < 0 || filtre_type > 3);


        /* Choix de l'affichage */

        if (filtre_type == 0 && filtre_genre != 0) {

            affichage_type(l, filtre_type, filtre_genre);
        }
        else {

            affichage_genre(l, filtre_type, filtre_genre);
        }


        /* Continuer ou quitter */

        do {

            printf("\nSouhaitez-vous consulter d'autres statistiques ?\n");

            printf(" -1 Oui\n");
            printf(" -2 Non (quitter)\n");

            printf("Choix : ");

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


/* MAIN */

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

        fprintf(stderr,
                "Usage : %s AGE_DATA <fichier.csv>\n",
                argv[0]);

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
