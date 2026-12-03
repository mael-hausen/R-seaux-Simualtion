#ifndef EQUIPEMENTS_H
#define EQUIPEMENTS_H

#include "utils.h"
#include <stddef.h>


// une station c'est juste une machine avec une MAC et une IP
typedef struct
{
    mac_adress mac;
    ip_adress ip;
} Station;


// une entrée dans la table de commutation : on associe une MAC à un port
typedef struct
{
    mac_adress mac;
    int port;
} Commutation;


// les 4 état possibles d'un port STP
typedef enum
{
    PORT_INCONNU,   // pas encore déterminé
    PORT_RACINE,    // port vers la racine
    PORT_DESIGNE,   // port désigné (actif)
    PORT_BLOQUE     // port bloqué pour éviter les boucles
} EtatPort;


// un switch avec tout ce qu'il faut pour la commutation et le STP
typedef struct
{
    mac_adress mac;
    size_t nb_ports;
    unsigned int priorite;

    // table de commutation (MAC -> port)
    Commutation *table_commutation;
    size_t nb_entrees_table;

    // état de chaque port
    EtatPort *etats_ports;

    // infos STP : qui est la racine et comment y accéder
    unsigned int id_racine_prio;
    mac_adress id_racine_mac;
    int cout_chemin_racine;
    unsigned int pont_suivant_prio;
    mac_adress pont_suivant_mac;
    int port_racine;
} Switch;


// les deux types d'équipements possibles dans le réseau
typedef enum
{
    TYPE_STATION = 1,
    TYPE_SWITCH = 2
} TypeEquipement;


// un noeud c'est soit une station soit un switch, on utilise une union pour pas gâcher de mémoire
typedef struct
{
    TypeEquipement type;
    union
    {
        Station station;
        Switch commutateur;
    } equipement;
} Noeud;


void afficher_station(Station s);
void afficher_switch(Switch sw);


#endif