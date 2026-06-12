#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <sys/stat.h>
#include <errno.h>

#include "../include/Movie.h"
#include "../include/Parser.h"
#include "../include/Customer.h"
#include "../include/Binary.h"
#include "../include/Recommandation.h"
#include "../include/filtre.h"
#include "../include/Input.h"
#include "../include/Statistique.h"

int test1(){
    printf("[TEST 1]: Creation client de taille %d\n",NbrCustomer);
    Customer *client = calloc(NbrCustomer,sizeof(Customer));
    if (client == NULL){
        return -1;
    }
    for (int i = 0; i < NbrCustomer; i++)
    {
        client[i].CustomerId = i;
        client[i].indice = 0;
        client[i].tailleListe = 8;
        client[i].ListeNote = malloc(sizeof(Note)*8);
    }
    freeCustomer(client);
    return 0;
}



int test2(){
    printf("[TEST 2]: Affichage d'un client avec ses informations\n");
    Customer *client = calloc(NbrCustomer,sizeof(Customer));
    for (int i = 0; i < NbrCustomer; i++)
    {
        client[i].CustomerId = i;
        client[i].indice = 0;
        client[i].tailleListe = 8;
        client[i].ListeNote = malloc(sizeof(Note)*8);
    }


    client[4070].ListeNote[0].annee = 2020;
    client[4070].ListeNote[0].film_id = 10000;
    client[4070].ListeNote[0].note = 5;

    client[4070].indice++;

    client[4070].ListeNote[1].annee = 2021;
    client[4070].ListeNote[1].film_id = 1000;
    client[4070].ListeNote[1].note = 5;

    client[4070].indice++;

    if ((int)GetMoyenneClient(&client[4070])!=5){
        printf("[TEST 2]: ERREUR MOYENNE CLIENT 4070\n");
        freeCustomer(client);
        return -1;
    }

    if ((int)GetEcartTypeClient(&client[4070])!=0){
        printf("[TEST 2]: ERREUR ECART TYPE CLIENT 4070\n");
        freeCustomer(client);
        return -1;
    }

    if ((int)GetMoyenneClient(&client[1000])!=-1){
        printf("[TEST 2]: ERREUR MOYENNE CLIENT 1000\n");
        freeCustomer(client);
        return -1;
    }
    if ((int)GetEcartTypeClient(&client[1000])!=-1){
        printf("[TEST 2]: ERREUR ECART TYPE CLIENT 1000\n");
        freeCustomer(client);
        return -1;
    }

    freeCustomer(client);
    return 0;
}

int test3(){
    printf("[TEST 3]: Essaie des différents filtres\n");
    printf("[TEST 3]: Filtre on garde certain client\n");

    // on test tout les filtres

    Customer *client = calloc(NbrCustomer,sizeof(Customer));
    if (client==NULL){
        return -1;
    }
    for (int i = 0; i < NbrCustomer; i++)
    {
        client[i].CustomerId = i;
        client[i].indice = 0;
        client[i].tailleListe = 8;
        client[i].ListeNote = malloc(sizeof(Note)*8);
    }
    // on garde seulement 5 clients
    const int n = 5; 
    int tabBlock[5] = {1,10,100,1000,10000};

    int check[5] = {0};

    int j = 0;

    filtreKeepCustomer(tabBlock,n,client);



    for (int i = 0; i < NbrCustomer; i++)
    {
        if (client[i].CustomerId != -1 && client[i].CustomerId != -2){
            check[j] = client[i].CustomerId;
            j++;
        }
    }
    if (j>5){
        printf("[TEST 3]: Erreur du filtre pour garder les clients\n");
        freeCustomer(client);
        return -1;
    }
    
    for (int i = 0; i < 5; i++)
    {
        if (tabBlock[i]!=check[i]){
            printf("[TEST 3]: Erreur lors de la verification des clients gardés\n");
            freeCustomer(client);
            return -1;
        }
    }
    freeCustomer(client);

    client = calloc(NbrCustomer,sizeof(Customer));
    if (client==NULL){
        return -1;
    }
    for (int i = 0; i < NbrCustomer; i++)
    {
        client[i].CustomerId = i;
        client[i].indice = 0;
        client[i].tailleListe = 8;
        client[i].ListeNote = malloc(sizeof(Note)*8);
    }
    
    // on remet tout les clients[i].customerid comme avant 

    for (int i = 0; i < NbrCustomer; i++)
    {
        client[i].CustomerId = -1;
    }
    client[4070].CustomerId = 4070;

    client[4070].ListeNote[0].annee = 20200101; // 01/01/2020
    client[4070].ListeNote[0].film_id = 10000;
    client[4070].ListeNote[0].note = 5;

    client[4070].indice++;

    client[4070].ListeNote[1].annee = 20210101; // 01/01/2021
    client[4070].ListeNote[1].film_id = 1000;
    client[4070].ListeNote[1].note = 5;

    client[4070].indice++;

    
    filtreLimiteNoteYear(2020,12,31,client);

    if (client[4070].indice != 1){
        printf("[TEST 3]: Echec du filtre annee\n");
    }
    

    for (int i = 0; i < NbrCustomer; i++)
    {
        client[i].CustomerId = i;
        client[i].indice = 10; // on prepare le prochain filtre
    }
    
    client[1000].indice = 100;

    filtreClientElite(50,client);

    int verif_id = 0;
    int indiceElite = 0;

    for (int i = 0; i < NbrCustomer; i++)
    {
        if(client[i].CustomerId != -1 && client[i].CustomerId != -2){
            verif_id = client[i].CustomerId;
            indiceElite++;
        }
    }

    for (int i = 0; i < NbrCustomer; i++)
    {
        client[i].CustomerId = i;
    }
    

    if (verif_id!=1000 || indiceElite > 1){
        printf("[TEST 3]: Erreur filtre client elite\n");
        freeCustomer(client);
        return -1;
    }

    for (int i = 0; i < NbrCustomer; i++)
    {
        client[i].CustomerId = i;
    }

    // le filtre BadReviewers est plus compliqué a tester avec les conditions
    // ici avoir entre 100<nbrNote<2000 et un certain ecart type et une certaine moyenne

    freeCustomer(client);

    return 0;
}

int test4(){
    printf("[TEST 4]: Essaie de l'input argv,argc ET lecture ChargeFilmLike\n");
    
    int argc = 8;

    const char *argv[] = { // Simulation d'un input par un user
        "./prog",
        "-t",
        "-l",
        "2022-12-31",
        "-o",
        "FichierBinaire",
        "-s",
        "100",
        NULL
    };

    char fichierSauvegarde[1000] = {0};
    char nomFichierBinaire[1000] = {0};
    char recoFilmFichier[1000] = {0};
    int annee = -1;
    int mois = 12;
    int jour = 31;
    int film_id_information = -1;
    int *clientKeep = NULL;
    int nombreClientKeep = 0;
    bool bad_reviewers = false;
    int nombre_films_min = -1;
    bool mesureTemps = false;
    bool ecritureBinaire = false;
    bool OptionRecommandation = false;
    bool recoFichier = false;
    int *recoFilm = NULL;
    int NReco = -1;
    int recoFilmNombre = -1;



    GestionInput(argc, argv, fichierSauvegarde, nomFichierBinaire, recoFilmFichier, &annee, &mois, &jour, &film_id_information, &clientKeep, NULL, &nombreClientKeep, &bad_reviewers, &nombre_films_min, &mesureTemps, &OptionRecommandation, &recoFichier, &recoFilm, &NReco, &recoFilmNombre, NULL, &ecritureBinaire);

    if (mesureTemps != 1 || annee != 2022 || mois != 12 || jour != 31 || strcmp(nomFichierBinaire,"FichierBinaire")!=0 || film_id_information != 100){
        printf("Pas bon\n");
    }

    int Check[4] = {1,10,100,1000};

    // Si il y a une erreur c'est surrement le chemin d'acces pour like.txt

    ChargeFilmLike("Like.txt",&recoFilm,&recoFilmNombre);

    if (recoFilmNombre != 4){
        printf("[TEST 4]: Erreur ChargeFilmLike pas le bon nombre de like\n");
        if (recoFilm!=NULL){
            free(recoFilm);
        }
        return -1;
    }

    for (int i = 0; i < 4; i++)
    {
        if (Check[i] != recoFilm[i]){
            printf("[TEST 4]: Erreur les likes ne correspondent pas\n");
            free(recoFilm);
            return -1;
        }
    }

    free(recoFilm);

    return 0;
}

int test5(){
    printf("[TEST 5]: Comptons le nombre d'avis et de client\n");
    // on va compter  le nombre d'avis que nous avons pour voir si on a bien tout

    Movie * film = GetMovieData("../../data/dataset/movie_titles.txt");
    if (film == NULL) {
        perror("Erreur lors de l'allocation du film");
        printf("Code erreur : %d\n", errno);
    }
    // Customer * client = ReadCustomerBinaryFile(film, "Fichier");

    Customer *client = GetCustomerDataFromEachMovie(film,NULL,1);

    unsigned long int compteurAvis = 0;

    unsigned long int compteurClient = 0;

    for (int i = 0; i < NbrCustomer; i++)
    {
        if (client[i].CustomerId != -2 && client[i].CustomerId != -1){
            compteurAvis+=client[i].indice;
            compteurClient++;
        }
    }

    if (compteurClient != 480189){ // Nombre recupéré sur wikipedia
        printf("[TEST 5]: Erreur le nombre de client ne correspond pas\n");
        free(film);
        freeCustomer(client);
        return -1;
    }  

    if (compteurAvis != 100480507){ // Nombre recupéré sur Wikipedia
        printf("[TEST 5]: Erreur le nombre d'avis ne correspond pas\n");
        free(film);
        freeCustomer(client);
        return -1;
    }  

    free(film);
    freeCustomer(client);

    return 0;
}

int test6(){

    printf("[TEST 6]: Test fonction Movie.c\n");

    // faire fonction pour les films 

    char *titre = getNameOfMovieId(50, "../../data/dataset/movie_titles.txt");

    if (strcmp("A Yank in the R.A.F.",titre)!=0){
        printf("[TEST 6]: Le titre ne correspond pas\n");
        free(titre);
        return -1;
    }

    free(titre);

    return 0;
}

int main() {
    
    printf("\nExecution des tests\n\n");
    if (test1()!= 0){
         printf("Echec du test 1\n");
         return -1;
    }
    if (test2()!= 0){
         printf("Echec du test 2\n");
         return -1;
    }
    if (test3()!= 0){
         printf("Echec du test 3\n");
         return -1;
    }
    if (test4()!= 0){
         printf("Echec du test 4\n");
         return -1;
    }
    if (test5()!= 0){
        printf("Echec du test 5\n");
        printf("Erreur possible le dossier data/dataset n'a pas été créé\n");
        printf("Lire ReadMe\n");
        return -1;
    }
    if (test6()!= 0){
        printf("Echec du test 6\n");
        return -1;
    }
    printf("\nTout les tests sont un succès\n\n");
    return 0;
}
