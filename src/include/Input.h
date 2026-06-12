/**
 * @file Input.h
 * @brief Ce fichier contient les fonctions associées aux inputs de l'utilisateur
 * 
 */
#ifndef INPUT_H
#define INPUT_H

/**
 * @brief Gère les arguments en ligne de commande.
 *
 * @param argc Le nombre d'arguments en ligne de commande.
 * @param argv Un tableau de chaînes de caractères représentant les arguments.
 * @param fichierSauvegarde Chaîne de caractères pour le chemin du fichier de sauvegarde.
 * @param nomFichierBinaire Chaîne de caractères pour le nom du fichier binaire.
 * @param recoFilmFichier Chaîne de caractères pour le fichier de recommandations de films.
 * @param annee Pointeur vers la variable représentant l'année pour la limite de notes.
 * @param mois Pointeur vers la variable représentant le mois pour la limite de notes.
 * @param jour Pointeur vers la variable représentant le jour pour la limite de notes.
 * @param film_id_information Pointeur vers la variable représentant l'ID du film pour les statistiques.
 * @param clientKeep Pointeur vers le tableau d'entiers représentant les indices des clients à conserver.
 * @param clientKeepGlobal Pointeur vers le tableau d'entiers représentant les indices des clients à conserver globalement.
 * @param nombreClientKeep Pointeur vers la variable représentant le nombre d'éléments dans le tableau clientKeep.
 * @param bad_reviewers Pointeur vers le booléen indiquant s'il faut appliquer la restriction aux "bad reviewers".
 * @param nombre_films_min Pointeur vers la variable représentant le nombre minimum de films à avoir visionnés pour être conservé.
 * @param mesureTemps Pointeur vers le booléen indiquant s'il faut mesurer le temps d'exécution.
 * @param OptionRecommandation Pointeur vers le booléen indiquant si l'option de recommandation est activée.
 * @param recoFichier Pointeur vers le booléen indiquant si la recommandation provient d'un fichier.
 * @param recoFilm Pointeur vers le tableau d'entiers représentant les films pour la recommandation.
 * @param NReco Pointeur vers la variable représentant le nombre d'éléments dans le tableau recoFilm.
 * @param recoFilmNombre Pointeur vers la variable représentant le nombre d'éléments dans le tableau recoFilm.
 * @param recoFilmGlobal Pointeur vers le tableau d'entiers représentant les indices globaux des films pour la recommandation.
 * @param ecritureSauvegarde Pointeur vers le booléen indiquant s'il faut effectuer l'écriture de sauvegarde.
 */
void GestionInput(int argc, const char **argv, char *fichierSauvegarde, char *nomFichierBinaire, char *recoFilmFichier,int *annee, int *mois, int *jour, int *film_id_information, int **clientKeep,int **clientKeepGlobal, int *nombreClientKeep, bool *bad_reviewers, int *nombre_films_min,bool *mesureTemps, bool *OptionRecommandation, bool *recoFichier, int **recoFilm,int *NReco, int *recoFilmNombre, int **recoFilmGlobal, bool *ecritureSauvegarde);

/**
 * @brief Charge les films aimés depuis un fichier.
 *
 * @param recoFilmFichier Chaîne de caractères pour le fichier de recommandations de films.
 * @param recoFilm Pointeur vers le tableau d'entiers représentant les films aimés.
 * @param recoFilmNombre Pointeur vers la variable représentant le nombre d'éléments dans le tableau recoFilm.
 */
void ChargeFilmLike(char *recoFilmFichier, int **recoFilm, int *recoFilmNombre);

#endif