/**
 * @file Statistique.h
 * @brief Ce fichier contient les fonctions associées aux recommandations
 */

#ifndef RECOMMANDATION_H
#define RECOMMANDATION_H

#include "../include/Customer.h"
#include "../include/Movie.h"

/**
 * @struct SimilariteNote
 * @brief Represente une structure qui contient une note et un id pour les films et pour les clients.
 */

typedef struct SimilariteNote_
{
    double note;
    int client_id;
} SimilariteNote;

/**
 * @brief Calcule la similarité entre un client et une liste de films.
 *
 * @param client Un pointeur vers la structure Customer contenant les informations sur le client.
 * @param film_ids Un tableau d'entiers représentant les IDs des films pour lesquels la similarité est calculée.
 * @param nombre_film_ids Le nombre d'éléments dans le tableau film_ids.
 * @return La similarité entre le client et la liste de films spécifiée.
 */
double Similarite(Customer *client, int *film_ids, int nombre_film_ids);

/**
 * @brief Affiche les films recommandés pour un client.
 *
 * @param recoFilmNombre Le nombre d'éléments dans le tableau recoFilm.
 * @param recoFilm Un tableau d'entiers représentant les films aimés utilisés pour la recommandation.
 * @param client Un pointeur vers la structure Customer contenant les informations sur le client.
 * @param film Un tableau de structures Movie contenant les informations sur les films.
 * @param NReco Le nombre de films à recommander.
 */
void AffichageFilmReco(int recoFilmNombre, int *recoFilm, Customer *client, Movie *film, int NReco);



#endif