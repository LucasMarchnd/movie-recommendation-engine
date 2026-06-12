/**
 * \mainpage Projet Netflix
 *
 * \section intro_sec Système de Recommandation de Films
 *
 * Ce projet met en œuvre un système de recommandation de films en exploitant des statistiques issues d'un ensemble de données. Assurez-vous d'avoir le dossier "DataSet" dans le même répertoire que le code source.
 *
 * L'algorithme propose deux outils principaux distincts :
 *
 * 1. **Outil de Statistiques (SQL like) sur les Clients :**
 *    - Parser pour extraire efficacement des informations des fichiers du dataset, avec une orientation statistique.
 *    - Algorithme de statistiques fournissant des insights détaillés sur les clients, les films et les notes.
 *
 * 2. **Outil de Recommandation pour un Client :**
 *    - Algorithme de recommandation qui suggère des films à un client en se basant sur des films aimés par des clients similaires.
 *
 * \section compile_sec Compilation et Documentation
 *
 * - Utilisez `make all` pour compiler le programme.
 * - Pour générer la documentation, utilisez `make doc`.
 * - Pour générer les tests, utilisez `makefile test`.
 *
 * \section doc_sec Documentation
 *
 * - La documentation est une documentation générer par l'outil Doxygen.
 * - La documentation est accessible dans le dossier `Docs/html/index.html`.
 *
 * \section usage_sec Un mot sur les structures de données binaires et des statistiques
 * 
 * - Le fichier binaire client contient à la suite la structure Customer, puis la liste des notes associées au client et la date de la note des clients sous la forme YYYYMMDD en un seul entier (20240112 pour le 12 janvier 2024).
 * - Le fichier binaire film contient à la suite la structure Movie.
 * 
 * - Le fichier statistique client est de format CSV, avec les champs suivants :
 *  - CustomerId
 *  - Nombre de film notés
 *  - Moyenne
 *  - EcartType
 * 
 * - Le fichier statistique film est de format CSV, avec les champs suivants :
 *  - FilmId
 *  - Titre du film
 *  - Nombre de 3-uplets (annee, moyennne, nb vue)
 *  - 3-uplets (annee, moyennne, nb vue)
 *  - Moyenne depuis la sortie du film sur Netflix
 */