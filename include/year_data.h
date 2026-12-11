#ifndef YEAR_DATA_H
#define YEAR_DATA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "couleurs.h"

typedef struct {
    int annee;
    int accidents;
    int severite[4]; // chaque case represente une severite
} year_data;

//void viderBuffer(void);
void initTab(year_data *tab);
int trouver_indice(year_data *tab, int année);


void affichage(year_data *tab, int annee);
void menu_year(year_data *tab);

#endif /* YEAR_DATA_H */
