#include "commutation.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void switch_recevoir_trame(Reseau *r, size_t id_switch, int port_arrivee, TrameEthernet *trame)
{
    Switch *sw = &r->equipements[id_switch].equipement.commutateur;
    printf("[Switch %zu] Trame reçue sur le port %d\n", id_switch, port_arrivee);

    // si le port est bloqué par le STP on fait rien, on jette la trame
    if (sw->etats_ports[port_arrivee] == PORT_BLOQUE)
    {
        printf("[Switch %zu] Port bloqué (STP). Trame ignorée.\n", id_switch);
        return;
    }

    // on regarde si on connait deja la MAC source dans notre table
    bool trouve = false;
    for (size_t i = 0; i < sw->nb_entrees_table; i++)
    {
        if (mac_egale(sw->table_commutation[i].mac, trame->source))
        {
            // on met a jour le port au cas ou la machine a changé de port
            sw->table_commutation[i].port = port_arrivee;
            trouve = true;
            break;
        }
    }

    // MAC inconnue donc on l'ajoute dans la table (c'est l'apprentissage)
    if (!trouve)
    {
        sw->nb_entrees_table++;
        sw->table_commutation = realloc(sw->table_commutation, sw->nb_entrees_table * sizeof(Commutation));
        memcpy(sw->table_commutation[sw->nb_entrees_table - 1].mac, trame->source, 6);
        sw->table_commutation[sw->nb_entrees_table - 1].port = port_arrivee;
        printf("[Switch %zu] Apprentissage: MAC source -> Port %d\n", id_switch, port_arrivee);
    }

    // maintenant on cherche ou envoyer la trame (la MAC destination)
    int port_dest = -1;
    for (size_t i = 0; i < sw->nb_entrees_table; i++)
    {
        if (mac_egale(sw->table_commutation[i].mac, trame->destination))
        {
            port_dest = sw->table_commutation[i].port;
            break;
        }
    }

    // on connait la destination, on envoie directement
    if (port_dest != -1)
    {
        // pas de chance le port est bloqué, on abandonne
        if (sw->etats_ports[port_dest] == PORT_BLOQUE)
        {
            printf("[Switch %zu] Destination sur port bloqué. Trame abandonnée.\n", id_switch);
            return;
        }

        printf("[Switch %zu] MAC destination connue, transfert sur le port %d\n", id_switch, port_dest);

        // on cherche le lien qui correspond au bon port
        for (size_t i = 0; i < r->nb_liens; i++)
        {
            int lien_concerne = 0;
            size_t id_suivant;
            int port_suivant;

            if (r->liens[i].equipement_1 == id_switch && r->liens[i].port_eq1 == port_dest)
            {
                lien_concerne = 1;
                id_suivant = r->liens[i].equipement_2;
                port_suivant = r->liens[i].port_eq2;
            }
            else if (r->liens[i].equipement_2 == id_switch && r->liens[i].port_eq2 == port_dest)
            {
                lien_concerne = 1;
                id_suivant = r->liens[i].equipement_1;
                port_suivant = r->liens[i].port_eq1;
            }

            if (lien_concerne)
            {
                if (r->equipements[id_suivant].type == TYPE_STATION)
                {
                    printf("  -> Station %zu reçoit la trame.\n", id_suivant);
                }
                else if (r->equipements[id_suivant].type == TYPE_SWITCH)
                {
                    // c'est un autre switch, on lui passe la trame
                    switch_recevoir_trame(r, id_suivant, port_suivant, trame);
                }
                break;
            }
        }
    }
    // on connait pas la destination donc on envoie partout (flooding)
    else
    {
        printf("[Switch %zu] MAC destination inconnue, diffusion (flooding)\n", id_switch);

        for (size_t i = 0; i < r->nb_liens; i++)
        {
            int mon_port = -1;
            size_t id_suivant;
            int port_suivant;

            if (r->liens[i].equipement_1 == id_switch)
            {
                mon_port = r->liens[i].port_eq1;
                id_suivant = r->liens[i].equipement_2;
                port_suivant = r->liens[i].port_eq2;
            }
            else if (r->liens[i].equipement_2 == id_switch)
            {
                mon_port = r->liens[i].port_eq2;
                id_suivant = r->liens[i].equipement_1;
                port_suivant = r->liens[i].port_eq1;
            }

            // on envoie pas sur le port d'où la trame vient ni sur un port bloqué
            if (mon_port != -1 && mon_port != port_arrivee && sw->etats_ports[mon_port] != PORT_BLOQUE)
            {
                if (r->equipements[id_suivant].type == TYPE_STATION)
                {
                    printf("  -> Station %zu reçoit la trame (diffusion).\n", id_suivant);
                }
                else if (r->equipements[id_suivant].type == TYPE_SWITCH)
                {
                    switch_recevoir_trame(r, id_suivant, port_suivant, trame);
                }
            }
        }
    }
}


void simuler_envoi_trame(Reseau *r, size_t id_src, TrameEthernet *trame)
{
    // on vérifie que c'est bien une station qui envoie, pas un switch
    if (r->equipements[id_src].type != TYPE_STATION)
    {
        return;
    }

    printf("\n>>> Station %zu envoie une trame vers ", id_src);
    afficher_mac(trame->destination);
    printf(" <<<\n");

    // on trouve le lien de la station et on envoie au premier voisin
    for (size_t i = 0; i < r->nb_liens; i++)
    {
        if (r->liens[i].equipement_1 == id_src || r->liens[i].equipement_2 == id_src)
        {
            size_t id_suivant;
            int port_suivant;

            if (r->liens[i].equipement_1 == id_src)
            {
                id_suivant = r->liens[i].equipement_2;
                port_suivant = r->liens[i].port_eq2;
            }
            else
            {
                id_suivant = r->liens[i].equipement_1;
                port_suivant = r->liens[i].port_eq1;
            }

            if (r->equipements[id_suivant].type == TYPE_SWITCH)
            {
                switch_recevoir_trame(r, id_suivant, port_suivant, trame);
            }
            else
            {
                // cas rare mais si c'est direct station-station
                printf("Station %zu connectée directement à Station %zu.\n", id_src, id_suivant);
            }

            break;
        }
    }
}