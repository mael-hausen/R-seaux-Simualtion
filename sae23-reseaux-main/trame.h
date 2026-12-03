#ifndef TRAME_H
#define TRAME_H

#include "utils.h"
#include <stddef.h>


// structure d'une trame Ethernet complète, dans l'ordre des champs comme dans la vraie norme
typedef struct
{
    uint8_t preambule[7];   // 7 octets de synchronisation (0xAA)
    uint8_t sfd;            // start frame delimiter, toujours 0xAB
    mac_adress destination;
    mac_adress source;
    uint16_t type;          // protocole encapsulé (ex: 0x0800 = IPv4)
    uint8_t *donnees;       // payload
    size_t taille_donnees;
    uint32_t fcs;           // checksum de fin (pas vraimnt utilisé ici)
} TrameEthernet;


void afficher_trame(TrameEthernet *trame);


#endif