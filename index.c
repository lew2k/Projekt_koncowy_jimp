#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv){
    if(argc<4){
        fprintf(stderr,"Podano za malo argumentow");
        return 1;
    }
    const char *tryb=argv[1];
    FILE *dictionary = fopen(argv[2],"r");
    if(dictionary==NULL){
        fprintf(stderr,"Nie mozna wczytac dictionary");
        return 1;
    }
    FILE *plansza = fopen(argv[3],"r");
    if(plansza==NULL){
        fprintf(stderr,"Nie mozna wczytac planszy");
        fclose(dictionary);
        return 1;
    }
    if(strcmp(tryb,"solve")==0 && argc==4){



        fclose(dictionary);
        fclose(plansza);
        return 0;
    }
    FILE *answers;
    if(strcmp(tryb,"evaluate")==0 && argc==5){
        answers=fopen(argv[4],"r");
        if(answers==NULL){
            fprintf(stderr,"Nie mozna wczytac answers");
            fclose(dictionary);
            fclose(plansza);
            return 1;
        }



        fclose(dictionary);
        fclose(plansza);
        fclose(answers);
        return 0;
    }
    int r;
    int c;
    char kierunek;
    if(strcmp(tryb, "check") == 0 && argc == 5 && strcmp(argv[4], "PASS") == 0){


        fclose(dictionary);
        fclose(plansza);
        return 0;
    }
    if(strcmp(tryb,"check")==0 && argc==8){
        int dl = strlen(argv[7]);
        char *napis = malloc(dl+1);
        if(napis==NULL){
            fprintf(stderr,"brak pamieci");
            fclose(dictionary);
            fclose(plansza);
            return 1;
        }
        strcpy(napis,argv[7]);
        r=atoi(argv[4]);
        c=atoi(argv[5]);
        kierunek=argv[6][0];



        fclose(dictionary);
        fclose(plansza);
        free(napis);
        return 0;
    }
    fprintf(stderr,"Podano niepoprawny tryb");
    fclose(dictionary);
    fclose(plansza);
    return 1;
}