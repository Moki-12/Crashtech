#ifndef YEAR_DATA_H
#define YEAR_DATA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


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


typedef struct {
    int annee;
    int accidents;
    int severite[4]; // chaque case represente une severite
} year_data;

/* Prototypes des fonctions */
void viderBuffer(void);
void initTab(year_data *tab);
int trouver_indice(year_data *tab, int année);


void affichage(year_data *tab, int annee);
void menu_year(year_data *tab);

#endif /* YEAR_DATA_H */
