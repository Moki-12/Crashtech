#ifndef YEAR_DATA_H
#define YEAR_DATA_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int annee;
    int accidents;
    int severite[4]; 
} year_data;

void init_tableau_annees(year_data *tab);
int charger_year_data(const char *nom_fichier, year_data *tab);
void menu_year_data(year_data *tab);

/*
void initTab (year_data *tab);
void viderBuffer();
int trouver_indice (year_data *tab, int année);
void menu(year_data *tab);
*/


#endif
