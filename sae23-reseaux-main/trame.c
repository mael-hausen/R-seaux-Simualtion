#include "trame.h"
#include <stdio.h>


void afficher_trame(TrameEthernet *trame)
{
    printf("--- Trame Ethernet ---\n");
    printf("Destination : ");
    afficher_mac(trame->destination);
    printf("\n");
    printf("Source      : ");
    afficher_mac(trame->source);
    printf("\n");
    printf("Type        : 0x%04X\n", trame->type);
    printf("Données brutes (%zu octets) : \n", trame->taille_donnees);

    // on affiche les octets en hexa, 16 par ligne pour que ce soit lisible
    for (size_t i = 0; i < trame->taille_donnees; i++)
    {
        printf("%02X ", trame->donnees[i]);

        if ((i + 1) % 16 == 0)
        {
            printf("\n");
        }
    }

    // si le nombre d'octets est pas un multiple de 16 on saute quand même une ligne à la fin
    if (trame->taille_donnees % 16 != 0)
    {
        printf("\n");
    }

    printf("----------------------\n");
}