#define _POSIX_C_SOURCE 200809L  
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void zwolnij_slownik(char ***slownik, int *ind) {
    if (*slownik == NULL) {
        return;
    }
    for (int i = 0; i < *ind; i++) {
        free((*slownik)[i]);
    }
    free(*slownik);
    *slownik = NULL;
    *ind = 0;
}

static void zwolnij_plansze(char ***board, int rows) {
    if (*board == NULL) {
        return;
    }
    for (int i = 0; i < rows; i++) {
        free((*board)[i]);
    }
    free(*board);
    *board = NULL;
}

int wczytaj_z_pliku(FILE *dictionary, FILE *plansza, char ***slownik, int *ind,
                    char ***board, int *rows, int *columns, char **litery) {
    char *linia = NULL;
    size_t pojemnosc = 0;

    *slownik = NULL;
    *ind = 0;
    *board = NULL;
    *litery = NULL;

    while (getline(&linia, &pojemnosc, dictionary) != -1) {
        linia[strcspn(linia, "\r\n")] = '\0';
        if (linia[0] == '\0') {
            continue;       
        }
        char **tmp = realloc(*slownik, (*ind + 1) * sizeof *tmp);
        if (tmp == NULL) {
            fprintf(stderr, "Brak pamieci\n");
            goto blad;
        }
        *slownik = tmp;
        (*slownik)[(*ind)++] = linia;
        linia = NULL;
        pojemnosc = 0;
    }
    if (ferror(dictionary)) {
        fprintf(stderr, "Blad odczytu slownika\n");
        goto blad;
    }

    if (fscanf(plansza, "%d %d", rows, columns) != 2 || *rows <= 0 || *columns <= 0) {
        fprintf(stderr, "Bledny rozmiar planszy\n");
        goto blad;
    }

    *board = calloc(*rows, sizeof **board);
    if (*board == NULL) {
        fprintf(stderr, "Brak pamieci\n");
        goto blad;
    }
    for (int i = 0; i < *rows; i++) {
        (*board)[i] = malloc(*columns * sizeof *(*board)[i]);
        if ((*board)[i] == NULL) {
            fprintf(stderr, "Brak pamieci\n");
            goto blad;
        }
        for (int j = 0; j < *columns; j++) {
            if (fscanf(plansza, " %c", &(*board)[i][j]) != 1) {
                fprintf(stderr, "Blad wczytywania planszy\n");
                goto blad;
            }
        }
    }

    while (getline(&linia, &pojemnosc, plansza) != -1) {
        linia[strcspn(linia, "\r\n")] = '\0';
        if (linia[strspn(linia, " \t")] != '\0') {
            *litery = linia;
            linia = NULL;
            break;
        }
    }

    free(linia);
    return 0;

blad:
    free(linia);
    zwolnij_plansze(board, *board ? *rows : 0);
    zwolnij_slownik(slownik, ind);
    return 1;
}