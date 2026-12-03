#ifndef STP_H
#define STP_H

#include "reseau.h"
#include <stdbool.h>


// initialise le STP : au départ chaque switch pense qu'il est la racine
void initialiser_stp(Reseau *r);

// une itération de propagation STP, renvoie true si des changements ont eu lieu
bool stp_iteration(Reseau *r);

// lance les itérations jusqu'à convergence puis fixe les états des ports
void executer_stp(Reseau *r);

// compare deux ponts, renvoie true si le premier est meilleur (priorité plus basse ou MAC plus petite)
bool est_meilleur_bridge(unsigned int prio1, mac_adress mac1, unsigned int prio2, mac_adress mac2);


#endif