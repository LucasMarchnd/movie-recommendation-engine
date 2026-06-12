/**
 * @file filtre.h
 * @brief Ce fichier contient les fonctions associées aux filtres
 * 
 */

#ifndef FILTRE_H
#define FILTRE_H

#include <stdbool.h>

#include "Customer.h"

/**
 * @brief Filtre les clients à conserver en fonction d'un tableau d'indices.
 *
 * @param tabBlock Un tableau d'entiers représentant les indices des clients à conserver.
 * @param n Le nombre d'éléments dans le tableau.
 * @param a Un tableau de structures Customer contenant les informations sur les clients.
 */
void filtreKeepCustomer(int *tabBlock, int n, Customer *a);

/**
 * @brief Filtre les notes d'un client en fonction d'une date limite.
 *
 * @param annee L'année de la date limite.
 * @param mois Le mois de la date limite.
 * @param jour Le jour de la date limite.
 * @param a Un tableau de structures Customer contenant les informations sur les clients.
 */
void filtreLimiteNoteYear(int annee, int mois, int jour, Customer *a);

/**
 * @brief Filtre les clients élite en fonction du nombre de films vu.
 *
 * @param min La note minimale pour être considéré comme client élite.
 * @param a Un tableau de structures Customer contenant les informations sur les clients.
 */
void filtreClientElite(int min, Customer *a);

/**
 * @brief Filtre les clients ayant donné des notes inférieures à une valeur spécifiée.
 *
 * @param a Un tableau de structures Customer contenant les informations sur les clients.
 * @param val La valeur minimale des notes à conserver.
 */
void filtreBadReviewers(Customer *a, int val);

/**
 * @brief Applique un tout les filtres aux clients.
 *
 * @param clientKeep Un tableau d'entiers représentant les indices des clients à conserver.
 * @param nombreClientKeep Le nombre d'éléments dans le tableau clientKeep.
 * @param client Un tableau de structures Customer contenant les informations sur les clients.
 * @param annee L'année de la date limite des notes.
 * @param mois Le mois de la date limite des notes.
 * @param jour Le jour de la date limite des notes.
 * @param nombre_films_min Le nombre minimum de films à avoir visionnés pour être conservé.
 * @param bad_reviewers Un booléen indiquant s'il faut appliquer la restriction aux "bad reviewers".
 */
void FiltreAll(int *clientKeep, int nombreClientKeep, Customer *client, int annee, int mois, int jour, int nombre_films_min, bool bad_reviewers);


#endif