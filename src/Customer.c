#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "include/Customer.h"
#include "include/Movie.h"

/**
 * @brief freeCustomer
 * @brief Libere la memoire malloc dans les clients 
 * @param a
 * @retval void
 */

void freeCustomer(Customer *a){
    for (int i = 0; i < NbrCustomer; i++)
    {
        if (a[i].CustomerId != -1 && a[i].ListeNote != NULL){
            free(a[i].ListeNote);
        }
    }
    free(a);
    return;
}

void PrintCustomerInfo(Customer *a){
    if (a->CustomerId == -1){
        printf("[PrintCustomerInfo]: Erreur le client n'existe pas\n");
        return;
    }
    
    
    printf("Client_id:%d;",a->CustomerId);
    printf("Nombre de film vu:%d;",a->indice);

    
    printf("[PrintCustomerInfo]: Film aimé avec sa note associé\n");

    for (int i = 0; i < a->indice; i++)
    {
        char *nom = getNameOfMovieId(a->ListeNote[i].film_id,MovieListPath);
        printf("[PrintCustomerInfo]: Id_film: %d |Nom du film: %s | NoteFilm: %d | Annee de la note: %d\n",a->ListeNote[i].film_id,nom,a->ListeNote[i].note,a->ListeNote[i].annee);
        free(nom);
    }
    

    printf("Moyenne:%f;",GetMoyenneClient(a));
    printf("Ecart type:%f\n",GetEcartTypeClient(a));
    return;
}


void StatCustomerInfo(Customer *a,char *PathStat){
    FILE *fptr;

    char path[1000] = {0};


    strcat(path,PathStat);

    strcat(path,"/CustomerStat.txt");

    fptr = fopen(path,"a");
    
    fprintf(fptr,"%d;",a->CustomerId);
    fprintf(fptr,"%d;",a->indice);

    /*
    printf("[PrintCustomerInfo]: Film aimé avec sa note associé\n");
    for (int i = 0; i < a->indice; i++)
    {
        printf("[PrintCustomerInfo]: Id_film: %d | NoteFilm: %d | Annee de la note: %d\n",a->ListeNote[i].film_id,a->ListeNote[i].note,a->ListeNote[i].annee);
    }
    */

    fprintf(fptr,"%f;",GetMoyenneClient(a));
    fprintf(fptr,"%f\n",GetEcartTypeClient(a));
    fclose(fptr);
    return;
}

double GetMoyenneClient(Customer *a){
    if (a->indice == 0){
        return -1;
    }
    double t=0;
    int k = 0;
    for (int i = 0; i < a->indice; i++)
    {
        if (a->ListeNote[i].note != -1){
            t += (double)a->ListeNote[i].note;
            k++;
        }
        
    }
    if (k==0){
        //printf("Division by 0\n");
        return -1;
    }
    return t/k;
}

double GetEcartTypeClient(Customer *a){
    if (a->indice == 0){
        return -1;
    }
    double t=0;
    int k = 1;
    double Moyenne = GetMoyenneClient(a);
    for (int i = 0; i < a->indice; i++)
    {
        if (a->ListeNote[i].note != -1){
            t += pow((double)a->ListeNote[i].note-Moyenne,2);
            k++;
        }
    }
    if (k == 0){
        return (double)-1;
    }
    return sqrt(t/k);
}
