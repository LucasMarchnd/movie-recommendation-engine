/**
 * @file Binary.h
 * @brief Ce fichier contient les fonctions associées aux lectures/ecritures de fichier binaire 
 */


#ifndef BINARY_H
#define BINARY_H

#include "Customer.h"
#include "Movie.h"


/**
 * @brief Écrit les informations de tout les clients dans un fichier binaire.
 *
 * @param a Un pointeur vers la structure Customer contenant les informations des clients.
 * @param pathSave Le chemin vers le fichier où les informations seront enregistrées.
 */
void WriteCustomerBinaryFile(Customer *a, char *pathSave);

/**
 * @brief Lit les informations de tout les clients depuis un fichier binaire.
 *
 * @param film Un tableau de structures Movie contenant les informations sur les films.
 * @param pathSave Le chemin vers le fichier à partir duquel les informations seront lues.
 * @return Un pointeur vers la structure Customer contenant les informations lues.
 */
Customer *ReadCustomerBinaryFile(Movie *film, char *pathSave);

/**
 * @brief Écrit les informations des films dans un fichier binaire.
 *
 * @param Film Un pointeur vers la structure Movie contenant les informations des films.
 * @param pathSave Le chemin vers le fichier où les informations seront enregistrées.
 */
void WriteMovieBinaryFile(Movie *Film, char *pathSave);

/**
 * @brief Lit les informations des films depuis un fichier binaire.
 * 
 * @param pathSave Le chemin vers le fichier à partir duquel les informations seront lues.
 * @return Un pointeur vers la structure Movie contenant les informations lues.
 */
Movie *ReadMovieBinaryFile(char *pathSave);


#endif