#ifndef WCZYTYWANIE_H
#define WCZYTYWANIE_H

#include <stdio.h>

static void zwolnij_slownik(char ***slownik, int *ind);
static void zwolnij_plansze(char ***board, int rows);
int wczytaj_z_pliku(FILE *dictionary, FILE *plansza, char ***slownik, int *ind,
                    char ***board, int *rows, int *columns, char **litery);

#endif