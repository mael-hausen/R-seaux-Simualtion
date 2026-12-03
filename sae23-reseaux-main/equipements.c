#include "equipements.h"
#include <stdio.h>


void afficher_station(Station s)
{
    // on affiche juste la MAC et l'IP de la station
    printf("Station - MAC: ");
    afficher_mac(s.mac);
    printf(" | IP: ");
    afficher_ip(s.ip);
    printf("\n");
}


void afficher_switch(Switch sw)
{
    // infos de base du switch
    printf("Switch - MAC: ");
    afficher_mac(sw.mac);
    printf(" | Ports: %zu | Priorité: %u\n", sw.nb_ports, sw.priorite);

    // on affiche la table de commutation seulement si elle est pas vide
    if (sw.nb_entrees_table > 0)
    {
        printf("  Table de commutation:\n");

        for (size_t i = 0; i < sw.nb_entrees_table; i++)
        {
            printf("    MAC: ");
            afficher_mac(sw.table_commutation[i].mac);
            printf(" -> Port: %d\n", sw.table_commutation[i].port);
        }
    }

    // infos STP : qui est la racine, le coût, etc
    printf("  STP: Racine(Prio:%u, MAC:", sw.id_racine_prio);
    afficher_mac(sw.id_racine_mac);
    printf(") Cout:%d Port_Racine:%d\n", sw.cout_chemin_racine, sw.port_racine);

    // on affiche l'état de chaque port avec une lettre
    // R = racine, D = désigné, B = bloqué, ? = on sait pas encore
    printf("  Etats Ports: ");

    for (size_t i = 0; i < sw.nb_ports; i++)
    {
        if (sw.etats_ports[i] == PORT_INCONNU)
        {
            printf("[?] ");
        }
        else if (sw.etats_ports[i] == PORT_RACINE)
        {
            printf("[R] ");
        }
        else if (sw.etats_ports[i] == PORT_DESIGNE)
        {
            printf("[D] ");
        }
        else if (sw.etats_ports[i] == PORT_BLOQUE)
        {
            printf("[B] ");
        }
    }

    printf("\n");
}