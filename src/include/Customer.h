/**
 * @file Customer.h
 * @brief Ce fichier contient les fonctions associées aux Customer (utilisateur) 
 * 
 */

#ifndef CUSTOMER_H
#define CUSTOMER_H

#define NbrCustomer 2649430
#define NbrUniqueCustomer 480189

/**
 * @struct Note
 * @brief Represente une note pour un user
 */
typedef struct Note_
{
    int note;
    int film_id;
    int annee;
}Note;

/**
 * @struct Customer
 * @brief Represente un Customer
 */

typedef struct Customer_
{
    int CustomerId;
    Note *ListeNote;
    int tailleListe;
    int indice;
}Customer;

/**
 * @brief Libère la mémoire allouée pour la structure Customer.
 *
 * @param a Un pointeur vers la structure Customer.
 */
void freeCustomer(Customer *a);

/**
 * @brief Affiche les informations d'un client.
 *
 * @param a Un pointeur vers la structure Customer contenant les informations du client.
 */
void PrintCustomerInfo(Customer *a);

/**
 * @brief Calcule la moyenne des notes données par un client.
 *
 * @param a Un pointeur vers la structure Customer contenant les informations du client.
 * @return La moyenne des notes données par le client.
 */
double GetMoyenneClient(Customer *a);

/**
 * @brief Calcule l'écart-type des notes données par un client.
 *
 * @param a Un pointeur vers la structure Customer contenant les informations du client.
 * @return L'écart-type des notes données par le client.
 */
double GetEcartTypeClient(Customer *a);

/**
 * @brief Génère des statistiques sur un client et enregistre les résultats dans un fichier.
 *
 * @param a Un pointeur vers la structure Customer contenant les informations du client.
 * @param PathStat Le chemin vers le fichier où les statistiques seront enregistrées.
 */
void StatCustomerInfo(Customer *a, char *PathStat);

#endif