#include <stdbool.h>

#include "../include/Movie.h"
#include "../include/Customer.h"

#ifndef PARSER_H
#define PARSER_H

/**
 * @file Parser.h
 * @brief Ce fichier contient les déclarations liées au parser des films et des clients
 */


/**
 * @brief Retourne le nombre de ligne d'un fichier
 * 
 * @param fileName Chemin d'access du fichier
 * @return int 
 */
int GetNumberOfline(char *fileName);


/**
 * @brief Parse la chaine de caractere dans la structure Movie
 * 
 * @param char Ligne actuellement entrain d'être parser
 * @return void
 */
void ParseMovieInfo(Movie *movie_index,char *M_info,int i);



/**
 * @brief On associe une structure movie a chaque film dans le fichier movie_title.txt (idMovie,YearRelease,Title). Aucune contrainte sur les films dans les entrées
 * @param char* Chemin d'access du fichier
 * @return Movie* Tableau des films avec leurs informations
 */
Movie *GetMovieData(char *fileName);


/**
 * @brief Parse les avis et la date de chaque avis client sur chaque film
 * 
 * @param client_info Tableau client
 * @param c_info Ligne qui contient l'id du client son avis et la date de l'avis
 * @param idFilm Id du film
 * @param TabOfMovie Tableau qui contient les films
 */
void ParseCustomerInfo(Customer *client_info,char *c_info,int idFilm,Movie *TabOfMovie);


/**
 * @brief Get the customer from the training_set folder from each movie
 * @param TabOfMovie Tableau qui contient les films
 * @param globalPtr Pointeur vers le pointeur globale pour le ctrl-c
 * @param PathOverride Permet de changer le chemin d'acces du fichier uniquement lors de test
 * 
 * @return Customer* Tableau des clients avec leurs informations
 * 
 */
Customer *GetCustomerDataFromEachMovie(Movie *TabOfMovie,Customer **globalPtr,bool PathOverride);


#endif