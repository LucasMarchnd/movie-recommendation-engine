#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>


#include "include/Statistique.h"
#include "include/Customer.h"


void StatistiqueClient(Customer *client, char *fichierSauvegarde){
    FILE *fptr;
    char path[1000] = {0};
    strcat(path, fichierSauvegarde);
    strcat(path, "/CustomerStat.txt");

    fptr = fopen(path, "w");

    if (fptr == NULL) {
        fprintf(stderr, "Error opening file for writing: %s\n", path);
        return;
    }

    fclose(fptr); // Clears the file before use

    for (size_t i = 0; i < NbrCustomer; i++) {
        if (client[i].CustomerId != -2 && client[i].CustomerId != -1) {
            StatCustomerInfo(&client[i], fichierSauvegarde);
        }
    }
}

void StatistiqueMovie(Movie *film,Customer *client,int film_id_information,char * fichierSauvegarde){
    if (film_id_information != -1 && film_id_information > 0)
    {
        StatMovieInfo(film, client, film_id_information, fichierSauvegarde);
    }
}

void StatistiqueGlobale(Customer *client,Movie *film,int film_id_information, char *fichierSauvegarde){
    StatistiqueClient(client,fichierSauvegarde);
    StatistiqueMovie(film,client,film_id_information,fichierSauvegarde);
    return;
}