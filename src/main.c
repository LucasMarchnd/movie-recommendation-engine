#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>
#include <sys/stat.h>
#include <errno.h>

#include "include/Movie.h"
#include "include/Parser.h"
#include "include/Customer.h"
#include "include/Binary.h"
#include "include/Recommandation.h"
#include "include/filtre.h"
#include "include/Input.h"
#include "include/Statistique.h"

// Variable glable pour la gestion du segfault
Customer *CustomerPointeurGlobal = NULL;
Movie *FilmPointeurGlobal = NULL;
int *clientKeepGlobal = NULL;
int *recoFilmGlobal = NULL;


/**
 * @brief Gestion du CTRL+C pour arreter le programme
 *
 * @param signum
 */
void gestionnaire_sigint(int signum) {
    printf("\n[INFO]: Signal SIGINT reçu. Sortie du programme.\n");
    if (CustomerPointeurGlobal != NULL) {
        printf("[INFO]: Liberation de la memoire client par le SIGINT\n");
        freeCustomer(CustomerPointeurGlobal);
    }
    if (FilmPointeurGlobal != NULL) {
        printf("[INFO]: Liberation de la memoire film par le SIGINT\n");
        free(FilmPointeurGlobal);
    }
    if (clientKeepGlobal != NULL) {
        free(clientKeepGlobal);
    }
    if (recoFilmGlobal != NULL) {
        free(recoFilmGlobal);
    }
    printf("[EXIT]: Sortie du programme\n");
    exit(signum);
}

int main(int argc, char const * argv[]) {

    if (argc < 2) {
        printf("------------------------------------------------------------------\n");
        printf("Pour la gestion de Statistique:\n");
        printf("Usage: %s -f \"CheminDossierStatistique\" -l ANNEE-MOIS-JOUR -s FILM_ID -c CLI_ID_1,CLI_ID_2,...,CLI_ID_N -b -e MIN -t\n",argv[0]);
        printf("Liste des options :\n-l LIMITE (ex: ANNEE-MOIS-JOUR) limite la date maximun des notes pour chaque film\n");
        printf("-f Chemin dossier sauvegarde statistique \n-o NomFichierBinaire SANS .BIN a la fin\n");
        printf("-s FILM_ID donne les informations d'un film en particulier\n");
        printf("-c CLI_ID_1,CLI_ID_2,...,CLI_ID_N on ne recupère seulement ces clients\n");
        printf("-b Enleve les \"mauvais\" clients de la base\n");
        printf("-e MIN garde les clients qui on vue au moins MIN film\n");
        printf("-t on mesure le temps que met le programme à s'éxecuter\n");
        printf("------------------------------------------------------------------\n");
        printf("Pour la recommandation:\n");
        printf("Usage 1: %s -r FILM_ID1,...,FILM_IDN -n NombreRecommandation\n",argv[0]);
        printf("Usage 2: %s -r path/mes_likes.txt -n NombreRecommandation\n",argv[0]);
        printf("Liste des options :\n-n NombreRecommandation donne le nombre de film à recommander\n");
        printf("------------------------------------------------------------------\n");
        printf("Remarque: La recommandation de film est prioritaire sur les statistiques\n");
        printf("------------------------------------------------------------------\n");
        printf("RemarqueBis : Pour des exemples de commandes voir le fichier README.md\n");
        printf("------------------------------------------------------------------\n");
        return 0;
    }
    // Initialisation des variables pour la gestion des arguments d'entrée

    char fichierSauvegarde[1000] = {0}; // Chemin du fichier de sauvegarde
    char nomFichierBinaire[1000] = {0}; // Nom du fichier binaire
    char recoFilmFichier[1000] = {0}; // Chemin du fichier de recommandation
    int annee = -1; // Année limite
    int mois = 12; // Mois limite
    int jour = 31; // Jour limite
    int film_id_information = -1; // ID du film pour lequel on veut les informations
    int *clientKeep = NULL; // Tableau des ID des clients à garder
    int nombreClientKeep = 0; // Nombre de clients à garder
    bool bad_reviewers = false; // Option pour enlever les mauvais clients
    int nombre_films_min = -1; // Nombre de films minimum à avoir vu
    bool mesureTemps = false; // Option pour mesurer le temps d'exécution
    bool ecritureBinaire = false; // Option pour écrire les données dans un fichier binaire 
    bool OptionRecommandation = false; // Option pour la recommandation 
    bool recoFichier = false; // Option pour charger un fichier de recommandation
    int *recoFilm = NULL; // Tableau des ID des films recommandés
    int NReco = -1; // Nombre de films à recommander
    int recoFilmNombre = -1; // Nombre de films recommandés

    // Enregistrement d'un gestionnaire de signal pour le signal SIGINT (Ctrl+C)
    signal(SIGINT, gestionnaire_sigint);

    // Traitement des arguments d'entrée et initialisation des variables
    GestionInput(argc, argv, fichierSauvegarde, nomFichierBinaire, recoFilmFichier, &annee, &mois, &jour, &film_id_information, &clientKeep, &clientKeepGlobal, &nombreClientKeep, &bad_reviewers, &nombre_films_min, &mesureTemps, &OptionRecommandation, &recoFichier, &recoFilm, &NReco, &recoFilmNombre, &recoFilmGlobal, &ecritureBinaire);

    // Enregistrement du temps de début pour mesurer le temps d'exécution
    time_t debut = time(NULL);

    // Récupération des données du film
    Movie * film = GetMovieData(MovieListPath);
    if (film == NULL) {
        // Gestion des erreurs d'allocation de mémoire
        perror("Erreur lors de l'allocation du film");
        printf("Code erreur : %d\n", errno);
        free(clientKeep);
    }

    // Initialisation du pointeur global sur le film
    FilmPointeurGlobal = film;

    // Récupération des données des clients
    Customer *client = GetCustomerDataFromEachMovie(film,&CustomerPointeurGlobal,0);
    if (client == NULL){
        // Gestion des erreurs d'allocation de mémoire
        perror("Erreur lors de l'allocation des clients");
        printf("Code erreur : %d\n",errno);
        free(clientKeep);
        free(film);
    }

    // Si l'option d'écriture binaire est activée, écriture des données dans deux fichiers binaires
    if (ecritureBinaire == true){
        WriteCustomerBinaryFile(client,nomFichierBinaire);
        WriteMovieBinaryFile(film,nomFichierBinaire);
    }

    // Si l'option de recommandation est activée
    if (OptionRecommandation == true) {
        // Si NReco n'est pas défini, on le fixe à 10
        if (NReco == -1) {
            NReco = 10;
        }
        // Si l'option de fichier de recommandation est activée, chargement des films recommandés
        if (recoFichier == true) {
            ChargeFilmLike(recoFilmFichier, &recoFilm, &recoFilmNombre);
        }
        // Affichage des films recommandés
        AffichageFilmReco(recoFilmNombre, recoFilm, client, film, NReco);
    } 
    else {
        // Sinon, filtrage des clients
        FiltreAll(clientKeep, nombreClientKeep, client, annee, mois, jour, nombre_films_min, bad_reviewers);
        
        // Si un fichier de sauvegarde est spécifié, écriture des statistiques globales
        if (strlen(fichierSauvegarde) != 0){
            StatistiqueGlobale(client, film, film_id_information, fichierSauvegarde);
        }
    }

    // Libération de la mémoire allouée
    freeCustomer(client);
    free(film);
    free(clientKeep);
    free(recoFilm);

    // Enregistrement du temps de fin et calcul du temps d'exécution
    time_t fin = time(NULL);
    unsigned long secondes = (unsigned long) difftime(fin, debut);
    if (mesureTemps == 1) {
        // Si l'option de mesure du temps est activée, affichage du temps d'exécution
        printf("[INFO]: Temps d'execution du programme : %ld sec\n", secondes);
    }
    return 0;
}