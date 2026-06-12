#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#include "include/Parser.h"
#include "include/Movie.h"
#include "include/Customer.h"
#include "include/debug.h"


/**
 * @brief Get the Number Of line object
 * 
 * @param fileName 
 * @return int 
 */


int GetNumberOfline(char *fileName){
    FILE *input = fopen(fileName,"r");
    if(input==NULL){
        printf("Error GetNumberOfline(char *fileName) in Parser.c : Failed to open file\n");
        return -1;
    }
    char buffer[1000];
    int a = 0;
    while (fgets(buffer,1000,input)!=NULL)
    {
        a++;
    }
    fclose(input);
    return a;
}


/**
 * @brief Parse les informations du clients dans la structure  
 * 
 * @param movie_index 
 * @param M_info 
 * @param i 
 */

void ParseMovieInfo(Movie *film,char *M_info,int i){
    
    
    if (strlen(M_info)<2){
        printf("Impossible de parse la ligne : %d",i);
        return;
    }

    int id = -1;
    int year = 0;
    char title[1000];


    int a = sscanf(M_info,"%d,%d,%1000[^,]",&id,&year,title);

    if (a == 1){
        year = -1;
        sscanf(M_info,"%d,NULL,%1000[^,]",&id,title);
    }

    film[i].Movie_ID = id;

    film[i].YearOfRelease = year;

    film[i].noteGlobale = 0;

    film[i].NombreDefoisVu = 0;

    return;
}

/**
 * @brief Get the Movie Data object
 * 
 * @param fileName 
 * @return Movie* 
 */

Movie *GetMovieData(char *fileName){
    printf("[INFO]: Debut du parsage des films\n");
    FILE *input = fopen(fileName,"r");
    if(input==NULL){
        printf("Error GetMovieData(char *fileName) in Parser.c : Failed to open file\n");
        return NULL;
    }

    //int NumberOfMovie = GetNumberOfline(fileName);

    if (Number_Movie == -1){
        printf("Error GetNumberOfline in Parser.c : Return -1 \n");
        fclose(input);
        return NULL;
    }

    Movie *TabOfMovie = malloc(sizeof(Movie)*Number_Movie);

    if (TabOfMovie == NULL){
        printf("Error in allocating TabOfMovie in Parser.c");
        fclose(input);
        return NULL;
    }

    char buffer[1000];

    int i = 0;

    while (fgets(buffer,1000,input)!=NULL || i < Number_Movie)
    {
        buffer[strcspn(buffer, "\r\n")] = '\0'; //permet de "nettoyer" la sortie du buffer et avoir une belle ligne
        ParseMovieInfo(TabOfMovie,buffer,i);
        i++;
    }

    //free(TabOfMovie);

    fclose(input);
    printf("[INFO]: Fin du parsage des films\n");
    return TabOfMovie;
}

/**
 * @brief Fonction principale pour parser les clients a partir de la ligne client
 * 
 * @param client_info 
 * @param c_info 
 * @param idFilm 
 * @param TabOfMovie 
 */

void ParseCustomerInfo(Customer *client_info,char *c_info,int idFilm,Movie *TabOfMovie){
    int id,note,jour,mois,annee;


    sscanf(c_info,"%d,%d,%d-%d-%d",&id,&note,&annee,&mois,&jour);


    if (client_info[id].CustomerId == -1){
        // on le cree
        client_info[id].CustomerId = id;
        TabOfMovie[idFilm-1].NombreDefoisVu++;
        TabOfMovie[idFilm-1].noteGlobale+=note;
        client_info[id].tailleListe = 64;
        client_info[id].ListeNote = malloc(sizeof(Note)*client_info[id].tailleListe);
        if (client_info[id].ListeNote == NULL){
            client_info[id].CustomerId = -1;
            printf("Erreur lors du parsage des clients pas assez de memoire disponible\n");
            return;
        }
        for (int i = 0; i < client_info[id].tailleListe; i++)
        {
            client_info[id].ListeNote[i].film_id = -1;
        }
        
        client_info[id].indice = 0;
        client_info[id].ListeNote[client_info[id].indice].film_id = idFilm;
        client_info[id].ListeNote[client_info[id].indice].note = note;
        //client_info[id].ListeNote[client_info[id].indice].jour = jour;
        //client_info[id].ListeNote[client_info[id].indice].mois = mois;
        int date = 0;
        date = annee;
        date = date *100;
        date +=mois;
        date = date*100;
        date +=jour;
        
        client_info[id].ListeNote[client_info[id].indice].annee = date;
        // printf("Date de la note: %d\n",client_info[id].ListeNote[client_info[id].indice].annee);
        client_info[id].indice++;
        return;
    }
    
    //Maj du client

    if(client_info[id].indice >= client_info[id].tailleListe-2){
        client_info[id].tailleListe = client_info[id].tailleListe * 2;
        client_info[id].ListeNote = realloc(client_info[id].ListeNote,sizeof(Note)*client_info[id].tailleListe);
        if (client_info[id].ListeNote == NULL){
            client_info[id].tailleListe = -1;
            printf("Erreur lors du parsage des clients pas assez de memoire disponible\n");
            return;
        }
    }
    TabOfMovie[idFilm-1].NombreDefoisVu++;
    TabOfMovie[idFilm-1].noteGlobale+=note;
    
    client_info[id].ListeNote[client_info[id].indice].film_id = idFilm;
    client_info[id].ListeNote[client_info[id].indice].note = note;
    
    //client_info[id].ListeNote[client_info[id].indice].jour = jour;
    //client_info[id].ListeNote[client_info[id].indice].mois = mois;
    int date = 0;
    date = annee;
    date = date *100;
    date +=mois;
    date = date*100;
    date +=jour;
    client_info[id].ListeNote[client_info[id].indice].annee = date;
    client_info[id].indice++;
    return;
}


/**
 * @brief Get the Customer Data From Each Movie object
 * 
 * @param TabOfMovie 
 * @return Customer* 
 */

Customer *GetCustomerDataFromEachMovie(Movie *TabOfMovie,Customer **globalPtr,bool PathOverride){
    printf("[INFO]: Debut du parsage des clients\n");
    int NumberOfMovie = 0;
    char ligne[200] = "../../data/dataset/movie_titles.txt";
    if (PathOverride==1){
        strcpy(ligne,"../../data/dataset/movie_titles.txt");
    }
    
    NumberOfMovie = GetNumberOfline(ligne);
    

    Customer *TabOfCustomer = malloc(sizeof(Customer)*NbrCustomer);
    
    if (TabOfCustomer == NULL){
        printf("Error during Malloc of TabOfCustomer in Parser.c\n");
        return NULL;
    }

    if (globalPtr != NULL){
        *globalPtr = TabOfCustomer;
    }

    for (int i = 0; i < NbrCustomer; i++)
    {
        TabOfCustomer[i].CustomerId = -1;
    }

    //lecture des avis clients dans les 17K mv_XXXXXX.txt et remplissement des clients infos

    strcpy(ligne,"../../data/dataset/training_set/mv_%07d.txt");
    if (PathOverride==1){
        strcpy(ligne,"../../data/dataset/training_set/mv_%07d.txt");
    }


    for (int i = 1; i < NumberOfMovie+1; i++)
    {
        //printf("Ouverture du fichier %d\n",i);
        FILE *mv;
        char filename[100];
        sprintf(filename, ligne, i);
        mv = fopen(filename,"r");

        int c;
        while ((c = fgetc(mv)) != EOF && c != '\n');  //on evite de lire la premiere car elle ne sert a rien

        char buffer[1000];

        

        while (fgets(buffer,1000,mv)!=NULL)
        {
            buffer[strcspn(buffer, "\r\n")] = '\0';

            ParseCustomerInfo(TabOfCustomer,buffer,i,TabOfMovie);
            
        }
        fclose(mv);
        
    }
    printf("[INFO]: Fin du parsage des clients\n");

    //free(TabOfCustomer);
    return TabOfCustomer;
}
