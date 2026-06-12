/**
 * @file recommandation.c
 * @brief Recommandation basse sur le system du filtrage collaboratif basé sur la mémoire
 * 
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#include "include/Recommandation.h"
#include "include/Customer.h"
#include "include/Movie.h"




int compareSimilarite(const void *a, const void *b)
{
    const SimilariteNote *note1 = (const SimilariteNote *)a;
    const SimilariteNote *note2 = (const SimilariteNote *)b;
    return (int)((note2->note - note1->note) * 10); // *10 pour avoir une comparaison plus précise (ex: 4.5 et 4.6) qui sont transformé en 45 et 46 pour la comparaison en entier
}


//Idée: Collaboration user-user
double Similarite(Customer *client, int *film_ids,int nombre_film_ids){
    double similarity = 0;

    if (client->CustomerId != -2 && client->CustomerId != -1) {
        for (int j = 0; j < nombre_film_ids; j++) {
            for (int k = 0; k < client->indice; k++) {
                if (client->ListeNote[k].film_id == film_ids[j]) {
                    similarity += client->ListeNote[k].note;
                    break;  // Si le film est trouvé, sortir de la boucle interne
                }
            }
        }
    }
    return similarity;
}


void AffichageFilmReco(int recoFilmNombre, int *recoFilm,  Customer *client, Movie *film, int NReco) {
    SimilariteNote *TabOfSimilarite = malloc(sizeof(SimilariteNote) * NbrCustomer);

    for (int i = 0; i < NbrCustomer; i++) {
        TabOfSimilarite[i].client_id = -1;
        TabOfSimilarite[i].note = -1;
    }

    for (int i = 0; i < NbrCustomer; i++) {
        if (client[i].CustomerId != -2 && client[i].CustomerId != -1) {
            TabOfSimilarite[client[i].CustomerId].note = Similarite(&client[i], recoFilm, recoFilmNombre);
            TabOfSimilarite[client[i].CustomerId].client_id = client[i].CustomerId;
        }
    }

    qsort(TabOfSimilarite, NbrCustomer, sizeof(SimilariteNote), compareSimilarite);

    if (NReco > 100) {
        NReco = 100;
    }

    SimilariteNote *FilmNote = malloc(sizeof(SimilariteNote) * Number_Movie);

    for (int i = 0; i < Number_Movie; i++) {
        FilmNote[i].client_id = -1;
        FilmNote[i].note = -1;
    }

    int id_cli = TabOfSimilarite[0].client_id;

    if (client[id_cli].indice < NReco) {
        printf("Choix trop spécifique aucun client ne correspond\n");
        client[id_cli].indice = NReco - 1;
    }

    for (int j = 0; j < client[TabOfSimilarite[0].client_id].indice ; j++) {
        int id_film = client[id_cli].ListeNote[j].film_id - 1;
        FilmNote[id_film].client_id = id_film;
        FilmNote[id_film].note = film[id_film].noteGlobale / film[id_film].NombreDefoisVu;
    }

    qsort(FilmNote, Number_Movie, sizeof(SimilariteNote), compareSimilarite);

    for (int i = 0; i < NReco; i++) {
        char *tmp = getNameOfMovieId(FilmNote[i].client_id,MovieListPath);
        printf("Film recommande %s\n", tmp);
        free(tmp);
    }

    free(FilmNote);
    free(TabOfSimilarite);
}