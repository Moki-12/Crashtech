#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "year_data.h"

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
    printf("\n");
    printf("%s●%s %-25s %10d\n", ROUGE, RESET, "Tues", tab[p].severite[1]);
    printf("%s●%s %-25s %10d\n", ORANGE, RESET, "Blesses graves", tab[p].severite[2]);
    printf("%s●%s %-25s %10d\n", JAUNE, RESET, "Blesses legers", tab[p].severite[3]);
    printf("%s●%s %-25s %10d\n", VERT, RESET, "Indemnes", tab[p].severite[0]);

    int total = tab[p].severite[0] + tab[p].severite[1] + tab[p].severite[2] + tab[p].severite[3];
    printf( "\nTOTAL DES VICTIMES : %-11s %10d %s \n", ROUGE, total, RESET);
}

void menu_year (year_data *tab){
    if(tab == NULL){
        exit(6);
    }
    int annee;
    int choix;

    printf("%s ─────────────────────────────────────────────────%s\n", BLEU, RESET);
    printf("%s|                                                |%s\n", BLEU, RESET);
    printf("%s|%s            %sBIENVENUE SUR CRASH TECH%s            %s|%s\n", BLEU, RESET, BLANC, RESET, BLEU ,RESET);
    printf("%s|                                                |%s\n", BLEU, RESET);
    printf("%s ─────────────────────────────────────────────────%s\n", BLEU, RESET);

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
                choix = -1; // -1 pour quitter car 0 déjà utilisé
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
