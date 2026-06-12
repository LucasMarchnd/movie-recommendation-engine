#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <sys/stat.h>

#include "include/Input.h"
#include "include/Movie.h"
#include "include/Parser.h"


void GestionInput(int argc,const char **argv,char *fichierSauvegarde,char *nomFichierBinaire,char *recoFilmFichier,int *annee,int *mois,int *jour, int *film_id_information,int **clientKeep,int **clientKeepGlobal,int *nombreClientKeep,bool *bad_reviewers,int *nombre_films_min,bool *mesureTemps,bool *OptionRecommandation,bool *recoFichier,int **recoFilm,int *NReco,int *recoFilmNombre,int **recoFilmGlobal,bool *ecritureSaugarde){
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-r") == 0 && i + 1 < argc) {
            (*OptionRecommandation) = true;
            // Le fichier existe
            FILE *fptr = fopen(argv[i + 1], "r");
            if (fptr != NULL) {
                (*recoFichier) = true;
                fclose(fptr);
            }
            strcpy(recoFilmFichier, argv[i + 1]);
            // Le fichier n'existe pas donc on repart avec les tokens
            const char *separator = ",";
            (*recoFilmNombre) = 0;
            char string[1000];
            strcpy(string, argv[i + 1]);
            char *strToken = strtok(string, separator);
            while (strToken != NULL) {
                (*recoFilmNombre)++;
                strToken = strtok(NULL, separator);
            }

            (*recoFilm) = malloc(sizeof(int) * (*recoFilmNombre));
            (*recoFilmGlobal) = (*recoFilm);
            (*recoFilmNombre) = 0;
            strcpy(string, argv[i + 1]);
            strToken = strtok(string, separator);
            while (strToken != NULL) {
                (*recoFilm)[(*recoFilmNombre)] = atoi(strToken);
                (*recoFilmNombre)++;
                strToken = strtok(NULL, separator);
            }
            i++;
        } else if (strcmp(argv[i], "-f") == 0 && i + 1 < argc && !(*OptionRecommandation)) {
            // printf("Option fichier detectee\n");
            strncpy(fichierSauvegarde, argv[i + 1], strlen(argv[i + 1]));
            i++;
            struct stat st;

            if (stat(fichierSauvegarde, &st) != 0) {
                printf("[ERREUR]: Le dossier n'existe pas.\nMerci de creer le dossier : %s\n", fichierSauvegarde);
                if ((*clientKeep) != NULL) {
                    free(*clientKeep);
                }
                if ((*recoFilm) != NULL) {
                    free(*recoFilm);
                }
                exit(-1);
            }
        } else if (strcmp(argv[i], "-l") == 0 && i + 1 < argc && !(*OptionRecommandation)) {
            int val = sscanf(argv[i + 1], "%d-%d-%d", annee, mois, jour);
            // printf("val: %d\n",val);
            if (val < 3) {
                printf("[ERREUR]: Il manque la date\n[RAPPEL]: -l ANNEE-MOIS-JOUR\n");
                if ((*clientKeep) != NULL) {
                    free(*clientKeep);
                }
                if ((*recoFilm) != NULL) {
                    free(*recoFilm);
                }
                exit(-1);
            }
            i++;
        } else if (strcmp(argv[i], "-s") == 0 && i + 1 < argc && !(*OptionRecommandation)) {
            (*film_id_information) = atoi(argv[i + 1]);
            i++;
        } else if (strcmp(argv[i], "-c") == 0 && i + 1 < argc && !(*OptionRecommandation)) {
            // on suppose qu'en entrée on ait -c 500,545,8415,5479,4861,85784,25749654,79547

            // sûrement une façon plus rapide de calculer combien il y en a pour le malloc \ possibilité de faire un realloc à la place
            //  code inspiré de : https://koor.fr/
            const char *separator = ",";
            (*nombreClientKeep) = 0;
            char string[1000];
            strcpy(string, argv[i + 1]);
            char *strToken = strtok(string, separator);
            while (strToken != NULL) {
                (*nombreClientKeep)++;
                strToken = strtok(NULL, separator);
            }

            (*clientKeep) = malloc(sizeof(int) * (*nombreClientKeep));
            (*clientKeepGlobal) = (*clientKeep);
            (*nombreClientKeep) = 0;
            strcpy(string, argv[i + 1]);
            strToken = strtok(string, separator);
            while (strToken != NULL) {
                (*clientKeep)[(*nombreClientKeep)] = atoi(strToken);
                // printf("%d\n",clientKeep[nombreClientKeep]);
                (*nombreClientKeep)++;
                strToken = strtok(NULL, separator);
            }
            (*clientKeepGlobal) = (*clientKeep);
            i++;
        } else if (strcmp(argv[i], "-b") == 0 && !(*OptionRecommandation)) {
            (*bad_reviewers) = true;
        } else if (strcmp(argv[i], "-e") == 0 && i + 1 < argc && !(*OptionRecommandation)) {
            (*nombre_films_min) = atoi(argv[i + 1]);
            i++;
        } else if (strcmp(argv[i], "-t") == 0) {
            (*mesureTemps) = true;
        } else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc && !(*OptionRecommandation)) {
            strncpy(nomFichierBinaire, argv[i + 1], strlen(argv[i + 1]));
            (*ecritureSaugarde) = true;
            i++;
        } else if (strcmp(argv[i], "-n") == 0 && i + 1 < argc) {
            // strncpy(nomFichierBinaire,argv[i+1],strlen(argv[i+1]));
            (*NReco) = atoi(argv[i + 1]);
            i++;
        } else {
            // printf("Option inconnu\n");
        }
    }
}


void ChargeFilmLike(char *recoFilmFichier, int **recoFilm, int *recoFilmNombre) {
    // printf("On charge les films à partir d'un fichier\n");

    if (*recoFilm != NULL) {
        free(*recoFilm);
    }

    *recoFilmNombre = GetNumberOfline(recoFilmFichier);
    *recoFilm = malloc(sizeof(int) * (*recoFilmNombre));

    FILE *fptr;
    fptr = fopen(recoFilmFichier, "r");

    if (fptr == NULL) {
        fprintf(stderr, "Error opening file for reading: %s\n", recoFilmFichier);
        exit(EXIT_FAILURE);
    }

    char buffer[1000] = {0};
    int a = 0;
    int b = 0;

    for (int i = 0; i < *recoFilmNombre; i++) {
        if (fgets(buffer, 1000, fptr) != NULL) {
            b = atoi(buffer);

            if (b <= 17770 && b >= 1) {
                (*recoFilm)[a] = b;
                a++;
            }
        }
    }

    *recoFilmNombre = a;
    fclose(fptr);
}