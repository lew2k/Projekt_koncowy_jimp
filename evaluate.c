#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "wczytywanie.h"

int wywolaj_evaluate(FILE *dictionary, FILE *plansza, FILE *answers) {
    char **slownik = NULL;
    char **board = NULL;

    int ind = 0;
    int rows = 0, columns = 0;
    char *litery = NULL;

    if (wczytaj_z_pliku(dictionary, plansza, &slownik, &ind, &board, &rows, &columns, &litery) != 0) {
        return 1;
    }

    char *linia = NULL;
    size_t cap = 0;

    while (getline(&linia, &cap, answers) != -1) {
        linia[strcspn(linia, "\r\n")] = '\0';
        if (linia[0] == '\0') {
            continue;
        }

        size_t max_len = strlen(linia) + 1;
        char *id = malloc(max_len);
        char *word = malloc(max_len);
        char *temp = malloc(max_len);
        if (id == NULL || word == NULL || temp == NULL) {
            free(id);
            free(word);
            free(temp);
            free(linia);
            return 1;
        }

        int i = 0;
        int j = 0;
        int indelem = 1;
        int czy_passerr = 0;

        int r = 0, c = 0, declared_score = 0;
        char dir = '\0';

        while (1) {
            if (linia[i] == ' ' || linia[i] == '\0') {
                if (j > 0) {
                    temp[j] = '\0';

                    if (indelem == 1) {
                        strcpy(id, temp);
                    } else if (indelem == 2) {
                        if (strcmp("PASS", temp) == 0 || strcmp("FORMAT_ERROR", temp) == 0) {
                            czy_passerr = 1;
                            break;
                        } else {
                            r = atoi(temp);
                        }
                    } else if (indelem == 3) {
                        c = atoi(temp);
                    } else if (indelem == 4) {
                        dir = temp[0];
                    } else if (indelem == 5) {
                        strcpy(word, temp);
                    } else if (indelem == 6) {
                        declared_score = atoi(temp);
                    }

                    j = 0;
                    indelem++;
                }

                if (linia[i] == '\0') {
                    break;
                }
            } else {
                temp[j++] = linia[i];
            }
            i++;
        }

        //mozliwe ze troche tu przekombinowalem ale idk
        //trzeba dopisac wypisanie odpowiedzi,sprawdzanie czy poprawny ruch, przejscie przez calosc tego itp itd
        //basically to co trzeba jeszcze
        //r to w ktorym row , c to w ktorym columnie, pass_er mowi czy jest PASS/FORMAT_ERROR 1-tak 0-nie
        //dir to kierunek 'H' albo 'V' 
        //declared_score nazwa mowi za siebie
        //word to slowo (litery podane)
        //mozesz tez do maina dopisac wywolanie check i check PASS albo jesli ci braknie czasu/checi 
        //mi napisz to dorobie

        free(temp);
        free(id);
        free(word);
    }

    free(linia);

    for (int i = 0; i < ind; i++) {
        free(slownik[i]);
    }
    free(slownik);
    free(litery);
    for (int i = 0; i < rows; i++) {
        free(board[i]);
    }
    free(board);

    return 0;
}
