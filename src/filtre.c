#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#include "include/filtre.h"
#include "include/Customer.h"

//-1 le client existe pas 
//-2 le client n'est pas pris en compte


void FiltreAll(int *clientKeep, int nombreClientKeep, Customer *client, int annee,int mois,int jour, int nombre_films_min, bool bad_reviewers)
{   
    filtreKeepCustomer(clientKeep, nombreClientKeep, client);

    filtreLimiteNoteYear(annee,mois,jour, client);

    filtreClientElite(nombre_films_min, client);

    filtreBadReviewers(client, bad_reviewers);
}

void filtreKeepCustomer(int *tabBlock,int n, Customer *a){
    if (n == 0){
        return;
    }
    for (int i = 0; i < NbrCustomer; i++)
    {
        if (a[i].CustomerId != -1 && a[i].CustomerId != -2){
            int dedans = 0;
            for (int j = 0; j < n; j++)
            {
                if (a[i].CustomerId == tabBlock[j]){ //faut check si il n'y est pas dans la 
                    dedans = 1; // donc il y dans le tableau
                    // printf("%d\n",a[i].CustomerId);
                    break;
                }
            }
            if (dedans == 0){
                a[i].CustomerId = -1; //client qu'on garde pas
                free(a[i].ListeNote);
            }
        }

    }
    return;
}

void filtreLimiteNoteYear(int annee,int mois,int jour,Customer *a){
    if (annee == -1 || mois == -1 || jour == -1){
        return;
    }
    for (int i = 0; i < NbrCustomer; i++)
    {
        if (a[i].CustomerId != -2 && a[i].CustomerId != -1){
            for (int j = 0; j < a[i].indice; j++)
            {
                int b = a[i].ListeNote[j].annee;
                int njour = b%100;
                b = b/100;
                int nmois = b%100;
                b = b/100; 
                int nannee = b; 
                if (nannee > annee || (nannee == annee && nmois > mois) || (nannee == annee && nmois == mois && njour > jour))
                {
                    // printf("Annee_input: %d | Mois_input: %d | Jour_input: %d | Annne: %d | Mois: %d | Jour: %d\n",annee,mois,jour,nannee,nmois,njour);
                    a[i].ListeNote[j].note = a[i].ListeNote[a[i].indice-1].note;
                    a[i].ListeNote[j].annee = a[i].ListeNote[a[i].indice-1].annee;
                    a[i].ListeNote[j].film_id = a[i].ListeNote[a[i].indice-1].film_id;
                    a[i].indice--;
                    j--;
                }
            }
            if (a[i].indice == 0){
                a[i].CustomerId = -1;
                free(a[i].ListeNote);
            }
        }
    }
    return;
}

void filtreClientElite(int min,Customer *a){
    if (min == -1){
        //printf("[ERREUR]: Mauvais argument on ignore le filtre client elite\n[ERREUR]: Rappel -e N N>=1\n");
        return;
    }
    if (min < 1){
        printf("[ERREUR]: Mauvais argument on ignore le filtre client elite\n[ERREUR]: Rappel -e N N>=1\n");
        return;
    }
    for (int i = 0; i < NbrCustomer; i++)
    {
        if (a[i].CustomerId != -2 && a[i].CustomerId != -1){
            if (a[i].indice < min){
                a[i].CustomerId = -2;
            }
            
        }
    }
    return;
}

void filtreBadReviewers(Customer *a,int val){
    if (val==0){
        return;
    }
    for (int i = 0; i < NbrCustomer; i++)
    {
        if (a[i].CustomerId != -2 && a[i].CustomerId != -1){
            if (a[i].indice > 2000 || a[i].indice < 100){
                a[i].CustomerId = -2;
                continue;
            }
            if (GetEcartTypeClient(&a[i]) > 1){ //tout les clients qui ont un ecart type plus grand que 1 parte de la struct 
                a[i].CustomerId = -2;
                continue;
            }
            if (GetMoyenneClient(&a[i]) > 4.5 || GetMoyenneClient(&a[i])< 2){
                a[i].CustomerId = -2;
            }
        }
    }
    
    
    return;
}
