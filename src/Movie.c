#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "include/Movie.h"

void PrintMovieInfo(Movie *Tab,Customer *client,int film_id_information){
    printf("Id du film: %d\n",Tab[film_id_information-1].Movie_ID);
    char *name = getNameOfMovieId(Tab[film_id_information-1].Movie_ID,MovieListPath);
    printf("Nom du film : %s\n",name);
    free(name);
    printf("Date de sortie du film : %d\n",Tab[film_id_information-1].YearOfRelease);

    int *a = GetNumberOfTimeViewedEachYearOfMovieId(&Tab[film_id_information-1],client);

    int *b = GetNoteEachYearOfMovieId(&Tab[film_id_information-1],client);

    int NombreDefoisVu = 0;

    int sommeDesNotes = 0;

    for (int i = 0; i < 3000; i++)
    {
        if (a[i]!=0 && b[i]!=0){
            printf("En %d la moyenne du film est %f avec %d vues\n",i,(double)b[i]/a[i],a[i]);
            NombreDefoisVu+=a[i];
            sommeDesNotes +=b[i];

        }
    }
    double Moy = (double)((double)Tab[film_id_information-1].noteGlobale/(double)Tab[film_id_information-1].NombreDefoisVu);
    
    printf("Moyenne globale %f en %d vues\n",Moy,Tab[film_id_information-1].NombreDefoisVu);

    free(a);

    free(b);

    return;
}

void StatMovieInfo(Movie *Tab,Customer *client,int film_id_information,char *PathStat){
    FILE *fptr;

    char path[1000] = {0};


    strcat(path,PathStat);

    strcat(path,"/MovieStat.txt");

    
    fptr = fopen(path,"w");
    
    fprintf(fptr,"%d;",Tab[film_id_information-1].Movie_ID);
    char *name = getNameOfMovieId(Tab[film_id_information-1].Movie_ID,MovieListPath);
    fprintf(fptr,"%s;",name);
    free(name);
    fprintf(fptr,"%d;",Tab[film_id_information-1].YearOfRelease);

    int *a = GetNumberOfTimeViewedEachYearOfMovieId(&Tab[film_id_information-1],client);

    int *b = GetNoteEachYearOfMovieId(&Tab[film_id_information-1],client);

    int k = 0;

    for (int i = 0; i < 3000; i++)
    {
        if (a[i]!=0 && b[i]!=0){
            k++;
        }
    }

    fprintf(fptr,"%d;",k);


    int NombreDefoisVu = 0;

    int sommeDesNotes = 0;

    for (int i = 0; i < 3000; i++)
    {
        if (a[i]!=0 && b[i]!=0){
            fprintf(fptr,"%d;%f;%d;",i,(double)b[i]/a[i],a[i]);
            NombreDefoisVu+=a[i];
            sommeDesNotes +=b[i];
        }
    }

    double Moy = (double)((double)Tab[film_id_information-1].noteGlobale/ (double)Tab[film_id_information-1].NombreDefoisVu);
    
    fprintf(fptr,"%f;%d",Moy,Tab[film_id_information-1].NombreDefoisVu);

    free(a);

    free(b);

    fclose(fptr);

    return;
}


char *getNameOfMovieId(int MovieId, char *Path){
    FILE *fptr = fopen(Path,"r");

    char buffer[1000];

    //on saute tout les id inférieurs dans le fichier dans 
    for (int i = 0; i < MovieId-1; i++)
    {
        int c;
        while ((c = fgetc(fptr)) != EOF && c != '\n');
    }
    

    int id,year;
    char *title = malloc(sizeof(char)*1000);

    fgets(buffer,1000,fptr);


    int a = sscanf(buffer,"%d,%d,%1000[^,]",&id,&year,title);
    // Erreur dans la ligne

    if (a==1){
        sscanf(buffer,"%d,NULL,%1000[^,]",&id,title);
    }


    //printf("%s\n",title);
    title[strcspn(title, "\r\n")] = '\0';

    fclose(fptr);
    return title;
}

int *GetNumberOfTimeViewedEachYearOfMovieId(Movie *film,Customer *client){
    int *tab = malloc(sizeof(int)*3000);

    for (int i = 0; i < 3000; i++)
    {
        tab[i] = 0;
    }

    for (int i = 0; i < NbrCustomer; i++)
    {
        if (client[i].CustomerId != -1 && client[i].CustomerId != -2){
            for (int j = 0; j < client[i].indice; j++){
                if (client[i].ListeNote[j].note != -1 && client[i].ListeNote[j].film_id == film->Movie_ID){
                    int b = client[i].ListeNote[j].annee;
                    int nannee = (b/100)/100; 
                    tab[nannee]++;
                }
            }
        }
    }
    return tab;
}

int *GetNoteEachYearOfMovieId(Movie *film,Customer *client){
    
    int *tab = malloc(sizeof(int)*3000);

    for (int i = 0; i < 3000; i++)
    {
        tab[i] = 0;
    }
    

    for (int i = 0; i < NbrCustomer; i++)
    {
        if (client[i].CustomerId != -1 && client[i].CustomerId != -2){
            for (int j = 0; j < client[i].indice; j++){
                if (client[i].ListeNote[j].note != -1 && client[i].ListeNote[j].film_id == film->Movie_ID){
                    int b = client[i].ListeNote[j].annee;
                    int nannee = (b/100)/100; 
                    tab[nannee]+=client[i].ListeNote[j].note;
                }
            }
        }
    }
    return tab;
}

double GetMoyenneMovie(int Movie_ID,Movie *film){
    // double Note = 0;
    // double Avis = 0;

    // for (int i = 0; i < NbrCustomer; i++)
    // {
    //     if (client[i].CustomerId != -1 && client[i].CustomerId != -2){
    //         for (int j = 0; j < client[i].indice; j++){
    //             if (client[i].ListeNote[j].film_id == Movie_ID && client[i].ListeNote[j].note != -1){
    //                 Note += client[i].ListeNote[j].note;
    //                 Avis++;
    //             }
    //         }
    //     }
    // }

    return (double)film[Movie_ID].noteGlobale/(double)film[Movie_ID].NombreDefoisVu;
}
