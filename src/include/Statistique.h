/**
 * @file Statistique.h
 * @brief Ce fichier contient les fonctions associées aux statistiques
 */


#ifndef STATISTIQUE_H
#define STATISTIQUE_H

#include "Customer.h"
#include "Movie.h"

/**
 * @brief Génère des statistiques pour tout les clients encore valide client et enregistre les résultats dans un fichier.
 *
 * @param client Un tableau de structures Customer contenant les informations sur les clients.
 * @param fichierSauvegarde Le chemin vers le fichier où les statistiques seront enregistrées.
 */
void StatistiqueClient(Customer *client, char *fichierSauvegarde);

/**
 * @brief Génère des statistiques pour un film et enregistre les résultats dans un fichier.
 *
 * @param film Un tableau de structures Movie contenant les informations sur les films.
 * @param client Un tableau de structures Customer contenant les informations sur les clients.
 * @param film_id_information L'ID du film pour lequel les statistiques doivent être générées.
 * @param fichierSauvegarde Le chemin vers le fichier où les statistiques seront enregistrées.
 */
void StatistiqueMovie(Movie *film, Customer *client, int film_id_information, char *fichierSauvegarde);

/**
 * @brief Génère appelle statistique Movie et statistique Customer.
 *
 * @param client Un tableau de structures Customer contenant les informations sur les clients.
 * @param film Un tableau de structures Movie contenant les informations sur les films.
 * @param film_id_information L'ID du film pour lequel les statistiques doivent être générées.
 * @param fichierSauvegarde Le chemin vers le fichier où les statistiques seront enregistrées.
 */
void StatistiqueGlobale(Customer *client, Movie *film, int film_id_information, char *fichierSauvegarde);

#endif