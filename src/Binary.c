/**
 * @file Binary.c
 * @author Lucas Marchand
 * @brief 
 * @version 0.1
 * @date 2023-12-04
 * @copyright Copyright (c) 2023
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "include/Customer.h"
#include "include/Movie.h"


/**
 * @brief Ecrit à partir de la structure client dans un fichier binaire
 * 
 * @param a 
 */

void WriteCustomerBinaryFile(Customer *a,char *pathSave){
    FILE *fptr;

    char path[1000] = "../../data/binary/";


    strcat(path,pathSave);

    strcat(path,"Client.bin");

    fptr = fopen(path, "wb");
    if (fptr == NULL) {
        perror("Error opening file");
        return;
    }

    for (int i = 0; i < NbrCustomer; i++) {
        if (a[i].CustomerId != -1) {
            if (fwrite(&(a[i].CustomerId), sizeof(int), 1, fptr) != 1 ||
                fwrite(&(a[i].indice), sizeof(int), 1, fptr) != 1 ||
                fwrite(&(a[i].tailleListe), sizeof(int), 1, fptr) != 1) {
                perror("Error writing Customer data");
                fclose(fptr);
                return;
            }

            for (int j = 0; j < a[i].indice; j++) {
                if (fwrite(&(a[i].ListeNote[j].film_id), sizeof(int), 1, fptr) != 1 ||
                    fwrite(&(a[i].ListeNote[j].note), sizeof(int), 1, fptr) != 1 ||
                    //fwrite(&(a[i].ListeNote[j].jour), sizeof(int), 1, fptr) != 1 ||
                    //fwrite(&(a[i].ListeNote[j].mois), sizeof(int), 1, fptr) != 1 ||
                    fwrite(&(a[i].ListeNote[j].annee), sizeof(int), 1, fptr) != 1
                    ) 
                    {
                    perror("Error writing ListeNote data");
                    fclose(fptr);
                    return;
                }
            }
        }
    }
    fclose(fptr);
}

/**
 * @brief Lecture du fichier binaire client et retourne une structure
 * 
 * @return Customer* 
 */

Customer *ReadCustomerBinaryFile(Movie *film,char *pathSave){
    printf("[INFO]: Lecture des fichiers\n");
    FILE *fptr;

    char path[1000] = "../../data/binary/";


    strcat(path,pathSave);

    strcat(path,"Client.bin");


    fptr = fopen(path, "rb");

    if (fptr == NULL){
        printf("[ERROR]: Fichier /data/binary/Client.bin n'existe pas\n");
        return NULL;
    }

    Customer *a = malloc(sizeof(Customer)*NbrCustomer);

    if (a==NULL){
        printf("Probleme du malloc du customer *a\n");
    }

    for (int i = 0; i < NbrCustomer; i++)
    {
        a[i].CustomerId = -1;
        a[i].ListeNote = NULL;
    }

    int custmer_id = -1;
    int indice = -1;
    int tailleListe = -1;
    int notefilm = -1;
    int idfilm = -1;
    //int jour = -1;
    //int mois = -1;
    int annee = -1;

    for (int k = 0; k < NbrCustomer; k++)
    {  


        fread(&custmer_id,sizeof(int),1,fptr);

        a[custmer_id].CustomerId = custmer_id;

        fread(&indice, sizeof(int), 1, fptr);

        a[custmer_id].indice = indice;
        fread(&tailleListe, sizeof(int), 1, fptr);
        a[custmer_id].tailleListe = tailleListe;
        //printf("customerInfo: %d | Indice: %d | TailleListe: %d\n",a[custmer_id].CustomerId,a[custmer_id].indice,a[custmer_id].tailleListe);
        if(feof(fptr)){
            printf("[INFO]: Fin du fichier\n");
            break;
        }
        if (tailleListe>0 && a[custmer_id].CustomerId != -1){

            a[custmer_id].ListeNote = malloc(sizeof(Note)*tailleListe);
        }
        for (int i = 0; i < indice; i++)
        {
            fread(&idfilm, sizeof(int), 1, fptr);
            fread(&notefilm, sizeof(int), 1, fptr);
            //fread(&jour, sizeof(int), 1, fptr);
            //fread(&mois, sizeof(int), 1, fptr);
            fread(&annee, sizeof(int), 1, fptr);
            a[custmer_id].ListeNote[i].film_id = idfilm;
            a[custmer_id].ListeNote[i].note = notefilm;
            //a[custmer_id].ListeNote[i].jour = jour;
            //a[custmer_id].ListeNote[i].mois = mois;
            a[custmer_id].ListeNote[i].annee = annee;
            //printf("Les id_films & notes_films : %d | %d\n",a[custmer_id].ListeNote[i].film_id,a[custmer_id].ListeNote[i].note);
            //printf("%d et %d\n",idfilm,film[idfilm].NombreDefoisVu);
            
            film[a[custmer_id].ListeNote[i].film_id-1].NombreDefoisVu= film[a[custmer_id].ListeNote[i].film_id-1].NombreDefoisVu +1;
            film[a[custmer_id].ListeNote[i].film_id-1].noteGlobale=film[a[custmer_id].ListeNote[i].film_id-1].noteGlobale+notefilm;   

            //printf("%d : %d\n",film[a[custmer_id].ListeNote[i].film_id-1].Movie_ID,idfilm);

        }
        if(feof(fptr)){
            printf("[INFO]: Fin de la lecture\n");
            break;
        }
    }
    if (ferror(fptr)) {
        perror("Error during write operation");
    }
    fclose(fptr);
    //freeCustomer(a);
    printf("[INFO]: Fin de la lecture\n");
    return a;
}

/**
 * @brief Ecrit à partir de la structure film dans un fichier binaire
 * 
 * @param Film 
 */


void WriteMovieBinaryFile(Movie *Film,char *pathSave) {
    FILE *fptr;

    char path[1000] = "../../data/binary/";

    strcat(path,pathSave);

    strcat(path,"Movie.bin");


    fptr = fopen(path, "wb");
    if (fptr == NULL) {
        perror("Error opening file");
        return;
    }
    // printf("%s\n",path);
    for (int i = 0; i < Number_Movie; i++) {
        if (
            fwrite(&(Film[i].Movie_ID), sizeof(int), 1, fptr) != 1 ||
            fwrite(&(Film[i].NombreDefoisVu), sizeof(int), 1, fptr) != 1 ||
            fwrite(&(Film[i].noteGlobale), sizeof(int), 1, fptr) != 1 ||
            //fwrite(Film[i].title, sizeof(char), strlen(Film[i].title) + 1, fptr) != (strlen(Film[i].title) + 1) ||
            fwrite(&(Film[i].YearOfRelease), sizeof(int), 1, fptr) != 1
        ) {
            perror("Error writing Movie data");
            fclose(fptr);
            return;
        }
    }

    fclose(fptr);
    return;
}


/**
 * @brief Lecture du fichier binaire Movie pour creer la structure Movie
 * 
 * @return Movie* 
 */

Movie *ReadMovieBinaryFile(char *pathSave) {
    FILE *fptr;

    char path[1000] = {0};

    strcpy(path,pathSave);

    strcat(path,"Movie.bin");

    fptr = fopen(path, "rb");
    if (fptr == NULL) {
        perror("Error opening file");
        return NULL;
    }

    // Allocate memory for movies
    Movie *Film = (Movie *)malloc(Number_Movie * sizeof(Movie));
    if (Film == NULL) {
        perror("Memory allocation error");
        fclose(fptr);
        return NULL;
    }

    for (int i = 0; i < Number_Movie; i++) {
        // Initialize fields to default values
        Film[i].Movie_ID = -1;
        Film[i].NombreDefoisVu = -1;
        Film[i].noteGlobale = -1;
        //Film[i].title[0] = '\0';
        Film[i].YearOfRelease = -1;

        if (
            fread(&(Film[i].Movie_ID), sizeof(int), 1, fptr) != 1 ||
            fread(&(Film[i].NombreDefoisVu), sizeof(int), 1, fptr) != 1 ||
            fread(&(Film[i].noteGlobale), sizeof(int), 1, fptr) != 1 ||
            //fread(Film[i].title, sizeof(char), 200, fptr) ||
            fread(&(Film[i].YearOfRelease), sizeof(int), 1, fptr) != 1
        ) {
            perror("Error reading Movie data");

        }
    }

    fclose(fptr);    
    return Film;
}
