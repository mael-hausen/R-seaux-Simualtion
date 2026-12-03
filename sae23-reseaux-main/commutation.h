#ifndef COMMUTATION_H
#define COMMUTATION_H

#include "reseau.h"
#include "trame.h"


// les deux fonctions principales pour simuler l'envoi de trames dans le réseau
// simuler_envoi_trame c'est le point d'entrée, switch_recevoir_trame c'est appelée récursivement
void simuler_envoi_trame(Reseau *r, size_t id_src, TrameEthernet *trame);
void switch_recevoir_trame(Reseau *r, size_t id_switch, int port_arrivee, TrameEthernet *trame);


#endif