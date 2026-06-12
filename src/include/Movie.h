/**
 * @file Movie.h
 * @brief Ce fichier contient les fonctions associées aux Movies (films) 
 */

#ifndef MOVIE_H
#define MOVIE_H
 
#include "Customer.h"

#define Number_Movie 17770

#define MovieListPath "../../data/dataset/movie_titles.txt"


/**
 * @struct Films
 * @brief Represente un films avec plusieurs données associées
 */

typedef struct Movie_
{
    int Movie_ID;
    int YearOfRelease;
    // char title[200];
    int NombreDefoisVu;
    int noteGlobale;
}Movie;

/**
 * @brief Get the Name Of Movie Id object
 * 
 * @param MovieId 
 * @return char* 
 */

char *getNameOfMovieId(int MovieId, char *Path);

/**
 * @brief Affiche les informations du films
 * 
 */


/**
 * @brief Affiche les informations sur un film
 *
 * @param Tab Un tableau de structures Movie contenant les informations sur les films.
 * @param client Un tableau de structures Customer contenant les informations sur les clients.
 * @param film_id_information L'ID du film pour lequel les informations doivent être affichées.
 */
void PrintMovieInfo(Movie *Tab, Customer *client, int film_id_information);

/**
 * @brief Génère des informations statistiques sur un film et les visionnages par les clients.
 *
 * @param Tab Un tableau de structures Movie contenant les informations sur les films.
 * @param client Un tableau de structures Customer contenant les informations sur les clients.
 * @param film_id_information L'ID du film pour lequel les informations statistiques doivent être générées.
 * @param PathStat Le chemin vers le fichier où les informations statistiques seront enregistrées.
 */
void StatMovieInfo(Movie *Tab, Customer *client, int film_id_information, char *PathStat);

/**
 * @brief Récupère le nombre de fois qu'un film a été visionné chaque année.
 *
 * @param film Un tableau de structures Movie contenant les informations sur les films.
 * @param client Un tableau de structures Customer contenant les informations sur les clients.
 * @return Un tableau représentant le nombre de fois que le film a été visionné chaque année.
 */
int *GetNumberOfTimeViewedEachYearOfMovieId(Movie *film, Customer *client);

/**
 * @brief Récupère la note donnée à un film chaque année.
 *
 * @param film Un tableau de structures Movie contenant les informations sur les films.
 * @param client Un tableau de structures Customer contenant les informations sur les clients.
 * @return Un tableau représentant les notes données au film chaque année.
 */
int *GetNoteEachYearOfMovieId(Movie *film, Customer *client);

/**
 * @brief Calcule la note moyenne d'un film.
 *
 * @param Movie_ID L'ID du film pour lequel la note moyenne est calculée.
 * @param film Un tableau de structures Movie contenant les informations sur les films.
 * @return La note moyenne du film.
 */
double GetMoyenneMovie(int Movie_ID, Movie *film);


#endif
