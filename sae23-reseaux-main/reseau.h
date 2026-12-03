#ifndef RESEAU_H
#define RESEAU_H

#include "equipements.h"


// un lien c'est juste une connexion entre deux équipements avec un coût et les ports utilisés
typedef struct
{
    size_t equipement_1;
    size_t equipement_2;
    int cout;
    int port_eq1;  // -1 si c'est une station
    int port_eq2;  // -1 si c'est une station
} Lien;


// le réseau contient tous les équipements et tous les liens entre eux
typedef struct
{
    size_t nb_equipements;
    size_t nb_liens;
    Noeud *equipements;
    Lien *liens;
} Reseau;


// les fonctions pour gérer le réseau (chargement, affichage, libération)
Reseau* charger_reseau(const char *nom_fichier);
void liberer_reseau(Reseau *r);
void afficher_reseau(Reseau *r);


#endif