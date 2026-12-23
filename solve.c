#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "wczytywanie.h"
#include "evaluate.h"
#include "solve.h"

int solve(FILE *dictionary, FILE *plansza){

    char **slownik=NULL;
    char **board=NULL;

    int ind=0;
    int rows=0,columns=0;
    char *litery=NULL;

    if(wczytaj_z_pliku(dictionary,plansza,&slownik,&ind,&board,&rows,&columns,&litery)!=0){
        return 1;
    }

    int best_score=-1;
    int best_r = 0;
    int best_c = 0;
    char best_dir = 'H';
    char *best_slowo = NULL;

    for(int i = 0; i < ind;i++){
        for(int j = 0; j < rows;j++){
            for(int k = 0; k < columns;k++){
                int aktwynik=evaluate(board,rows,columns,litery,slownik,ind,j,k,'H',slownik[i]);
                if(aktwynik>best_score){
                    best_score=aktwynik;
                    best_r=j+1;
                    best_c=k+1;
                    best_dir='H';
                    best_slowo=slownik[i];
                }
                aktwynik=evaluate(board,rows,columns,litery,slownik,ind,j,k,'V',slownik[i]);
                if(aktwynik>best_score){
                    best_score=aktwynik;
                    best_r=j+1;
                    best_c=k+1;
                    best_dir='V';
                    best_slowo=slownik[i];
                }
            }
        }
    }
    
    if (best_score == -1) {
        printf("PASS\n");
    } else {
        printf("%d %d %c %s %d\n", best_r, best_c, best_dir, best_slowo, best_score);
    }




    for(int i = 0; i < ind;i++){
        free(slownik[i]);
    }
    free(slownik);
    free(litery);
    for(int i = 0; i < rows;i++){
        free(board[i]);
    }
    free(board);
    return 0;
}