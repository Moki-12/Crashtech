#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//#include "year_data.h"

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

typedef struct {
    int annee;
    int accidents;
    int severite[4];
} year_data;

//robustesse
static void viderBuffer() {
    int c = 0;
    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}

//initialiser le tableau à vide
void initTab (year_data *tab){
    for (int i=0; i<20; i++){
        tab[i].annee = 2005 + i;
        tab[i].accidents = 0;
        for (int j=0; j<4; j++){
            tab[i].severite[j] = 0;
        }
    }
}

//cherche la case dans le tableau correspondant à l'année
int trouver_indice (year_data *tab, int année){
    if (tab == NULL){
        return -1;
    }
    for (int i=0; i<20; i++){
        if (tab[i].annee == année){
            return i;
        }
    }
    return -1;
}

//lit le fichier et rempli le tableau en fonction des informations
/*void lire_fichier_année_accidents(FILE *f, year_data *tab, char *nom_fichier){

    if (nom_fichier == NULL || tab == NULL){
        exit(2);
    }

    f = fopen(nom_fichier, "r");

    if (f == NULL){
        perror("Erreur ouverture fichier");
        exit(2);
    }

    char ligne[200];
    int annee_fichier;
    int accident_act;
    int victime;

    int annee_prec = -1;
    int accident_prec = -1;

    fgets(ligne, sizeof(ligne), f); // Ignore l'en-tête

    while (fgets(ligne, sizeof(ligne), f) != NULL){

        if (sscanf(ligne, "%d;%d;%*d;%*d;%*d;%d",
                   &annee_fichier,
                   &accident_act,
                   &victime) != 3){
            continue;
        }

        int i = trouver_indice(tab, annee_fichier);

        if (i == -1){
            continue;
        }
        if (accident_act > tab[i].accidents){
        tab[i].accidents = accident_act;
        }
        // Comptage des accidents
        if (annee_fichier != annee_prec ||
            accident_act != accident_prec){

            annee_prec = annee_fichier;
            accident_prec = accident_act;
        }

        // Comptage des victimes par sévérité
        if (victime >= 1 && victime <= 4){
            tab[i].severite[victime - 1]++;
        }
    }

    fclose(f);
}*/



void affichage (year_data *tab, int annee){
    if (tab == NULL){
        exit(4);
    }
    int p = annee - 2005;
    if(p <0 || p>= 20){
        printf("L'année est hors de portée.\n");
        exit(5);
    }
    printf("\n%sAnnée %d%s\n\n", ROUGE, annee, RESET);
    printf("%s▶%s %-25s %10d\n", CYAN, RESET, "Nombre d'accidents", tab[p].accidents);
    printf("%s●%s %-25s %10d\n", ROUGE, RESET, "Tues", tab[p].severite[1]);
    printf("%s●%s %-25s %10d\n", ORANGE, RESET, "Blesses graves", tab[p].severite[2]);
    printf("%s●%s %-25s %10d\n", JAUNE, RESET, "Blesses legers", tab[p].severite[3]);
    printf("%s●%s %-25s %10d\n", VERT, RESET, "Indemnes", tab[p].severite[0]);

    int total = tab[p].severite[0] + tab[p].severite[1] + tab[p].severite[2] + tab[p].severite[3];
    printf("%s\n%-25s %10d%s\n", ROUGE, RESET, "%sTOTAL DES VICTIMES%s", total);
}

void menu_year (year_data *tab){
    if(tab == NULL){
        exit(6);
    }
    int annee;
    int choix;

    printf("%s─────────────────────────────────────────────────%s\n", BLEU, RESET);
    printf("%s|                                                |%s\n", BLEU, RESET);
    printf("%s|            %sBIENVENUE SUR CRASH TECH%s            |%s\n", BLEU, BLANC, RESET, RESET);
    printf("%s|                                                |%s\n", BLEU, RESET);
    printf("%s─────────────────────────────────────────────────%s\n", BLEU, RESET);

    printf("\n%sMode : %sYEAR_DATA%s - statistiques par année\n", GRIS, BLANC, RESET);

    do{
        do{
            printf("\n%sQuelle année souhaitez-vous consulter ?%s (2005-2024)\n", BLANC, RESET);
            printf("%sVotre choix%s : ", VERT, RESET);
            if (scanf("%d", &annee) != 1){
                viderBuffer();
                printf("Entrée invalide.\n");
                annee = 0;
            }
            else{
                printf("%s", RESET);
                viderBuffer();
            }

            if (annee < 2005 || annee > 2024){
                printf("L'année doit être comprise entre 2005 et 2024.\n");
            }
        }while(annee < 2005 || annee > 2024);

        affichage(tab, annee);

        do{
            printf("\nSouhaitez-vous consulter une autre année ?\n");
            printf("  %s1%s - Oui\n", JAUNE, RESET);
            printf("  %s0%s - Non (quitter)\n", JAUNE, RESET);
            printf("%sVotre choix%s : ", VERT, RESET);
            printf("%s", BLANC);
            if (scanf("%d", &choix) != 1){
                printf("%s", RESET);
                viderBuffer();
                choix = -1;
                printf("Erreur : entrez 1 ou 0.\n");
            }
            else{
                printf("%s", RESET);
                viderBuffer();
            }

            if (choix != 1 && choix != 0){
                printf("Erreur : entrez 1 ou 0.\n");
            }
        }while(choix != 1 && choix != 0);

    }while(choix == 1);
}



/*int main (int arc, char **argv){
    year_data tab[20];
    FILE *f = fopen(argv[1], "r");
initTab(tab);
lire_fichier_année_accidents (f, tab, argv[1]);
menu(tab);
    return 0;
}*/
