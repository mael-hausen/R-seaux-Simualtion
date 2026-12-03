#include "stp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// compare deux pont STP, renvoie true si le premier est "meilleur" (priorité plus basse, ou MAC plus petite si égalité)
bool est_meilleur_bridge(unsigned int prio1, mac_adress mac1, unsigned int prio2, mac_adress mac2)
{
    if (prio1 < prio2)
    {
        return true;
    }
    if (prio1 > prio2)
    {
        return false;
    }

    // priorités égales donc on départage avec la MAC octet par octet
    for (int i = 0; i < 6; i++)
    {
        if (mac1[i] < mac2[i])
        {
            return true;
        }
        if (mac1[i] > mac2[i])
        {
            return false;
        }
    }

    // ils sont strictement identiques
    return false;
}


// au départ chaque switch pense qu'il est la racine, on verra après
void initialiser_stp(Reseau *r)
{
    for (size_t i = 0; i < r->nb_equipements; i++)
    {
        if (r->equipements[i].type == TYPE_SWITCH)
        {
            Switch *sw = &r->equipements[i].equipement.commutateur;

            sw->id_racine_prio = sw->priorite;
            memcpy(sw->id_racine_mac, sw->mac, 6);
            sw->cout_chemin_racine = 0;
            sw->pont_suivant_prio = sw->priorite;
            memcpy(sw->pont_suivant_mac, sw->mac, 6);
            sw->port_racine = -1;

            // tous les ports sont désignés par défaut
            for (size_t p = 0; p < sw->nb_ports; p++)
            {
                sw->etats_ports[p] = PORT_DESIGNE;
            }
        }
    }
}


// une itération STP : on propage les infos de racine entre voisins
// renvoie true si quelque chose a changé (donc on doit continuer)
bool stp_iteration(Reseau *r)
{
    bool changement = false;

    // on travaille sur une copie pour pas écraser les valeurs pendant qu'on les lit
    Switch *nouveaux_etats = malloc(r->nb_equipements * sizeof(Switch));

    for (size_t i = 0; i < r->nb_equipements; i++)
    {
        if (r->equipements[i].type == TYPE_SWITCH)
        {
            nouveaux_etats[i] = r->equipements[i].equipement.commutateur;
        }
    }

    // on parcourt tous les liens entre switches et on propage les infos
    for (size_t l = 0; l < r->nb_liens; l++)
    {
        size_t eq1 = r->liens[l].equipement_1;
        size_t eq2 = r->liens[l].equipement_2;
        int cout = r->liens[l].cout;

        // on ignore les liens qui impliquent une station
        if (r->equipements[eq1].type == TYPE_SWITCH && r->equipements[eq2].type == TYPE_SWITCH)
        {
            int port_eq1 = r->liens[l].port_eq1;
            int port_eq2 = r->liens[l].port_eq2;

            Switch *sw1 = &r->equipements[eq1].equipement.commutateur;
            Switch *sw2 = &r->equipements[eq2].equipement.commutateur;

            // est-ce que sw1 a de meilleures infos racine que ce que sw2 connait ?
            // trois cas : meilleure racine, même racine avec coût plus bas, ou même racine même coût mais meilleur bridge suivant
            if (est_meilleur_bridge(sw1->id_racine_prio, sw1->id_racine_mac, nouveaux_etats[eq2].id_racine_prio, nouveaux_etats[eq2].id_racine_mac) ||
                (sw1->id_racine_prio == nouveaux_etats[eq2].id_racine_prio && mac_egale(sw1->id_racine_mac, nouveaux_etats[eq2].id_racine_mac) &&
                 sw1->cout_chemin_racine + cout < nouveaux_etats[eq2].cout_chemin_racine) ||
                (sw1->id_racine_prio == nouveaux_etats[eq2].id_racine_prio && mac_egale(sw1->id_racine_mac, nouveaux_etats[eq2].id_racine_mac) &&
                 sw1->cout_chemin_racine + cout == nouveaux_etats[eq2].cout_chemin_racine &&
                 est_meilleur_bridge(sw1->priorite, sw1->mac, nouveaux_etats[eq2].pont_suivant_prio, nouveaux_etats[eq2].pont_suivant_mac)))
            {
                // sw2 met à jour ses infos avec ce que sw1 lui a appris
                nouveaux_etats[eq2].id_racine_prio = sw1->id_racine_prio;
                memcpy(nouveaux_etats[eq2].id_racine_mac, sw1->id_racine_mac, 6);
                nouveaux_etats[eq2].cout_chemin_racine = sw1->cout_chemin_racine + cout;
                nouveaux_etats[eq2].pont_suivant_prio = sw1->priorite;
                memcpy(nouveaux_etats[eq2].pont_suivant_mac, sw1->mac, 6);
                nouveaux_etats[eq2].port_racine = port_eq2;
                changement = true;
            }

            // pareil mais dans l'autre sens : est-ce que sw2 a de meilleures infos pour sw1 ?
            if (est_meilleur_bridge(sw2->id_racine_prio, sw2->id_racine_mac, nouveaux_etats[eq1].id_racine_prio, nouveaux_etats[eq1].id_racine_mac) ||
                (sw2->id_racine_prio == nouveaux_etats[eq1].id_racine_prio && mac_egale(sw2->id_racine_mac, nouveaux_etats[eq1].id_racine_mac) &&
                 sw2->cout_chemin_racine + cout < nouveaux_etats[eq1].cout_chemin_racine) ||
                (sw2->id_racine_prio == nouveaux_etats[eq1].id_racine_prio && mac_egale(sw2->id_racine_mac, nouveaux_etats[eq1].id_racine_mac) &&
                 sw2->cout_chemin_racine + cout == nouveaux_etats[eq1].cout_chemin_racine &&
                 est_meilleur_bridge(sw2->priorite, sw2->mac, nouveaux_etats[eq1].pont_suivant_prio, nouveaux_etats[eq1].pont_suivant_mac)))
            {
                // sw1 met à jour ses infos avec ce que sw2 lui a appris
                nouveaux_etats[eq1].id_racine_prio = sw2->id_racine_prio;
                memcpy(nouveaux_etats[eq1].id_racine_mac, sw2->id_racine_mac, 6);
                nouveaux_etats[eq1].cout_chemin_racine = sw2->cout_chemin_racine + cout;
                nouveaux_etats[eq1].pont_suivant_prio = sw2->priorite;
                memcpy(nouveaux_etats[eq1].pont_suivant_mac, sw2->mac, 6);
                nouveaux_etats[eq1].port_racine = port_eq1;
                changement = true;
            }
        }
    }

    // on applique les nouveaux états à tous les switches
    for (size_t i = 0; i < r->nb_equipements; i++)
    {
        if (r->equipements[i].type == TYPE_SWITCH)
        {
            r->equipements[i].equipement.commutateur.id_racine_prio = nouveaux_etats[i].id_racine_prio;
            memcpy(r->equipements[i].equipement.commutateur.id_racine_mac, nouveaux_etats[i].id_racine_mac, 6);
            r->equipements[i].equipement.commutateur.cout_chemin_racine = nouveaux_etats[i].cout_chemin_racine;
            r->equipements[i].equipement.commutateur.pont_suivant_prio = nouveaux_etats[i].pont_suivant_prio;
            memcpy(r->equipements[i].equipement.commutateur.pont_suivant_mac, nouveaux_etats[i].pont_suivant_mac, 6);
            r->equipements[i].equipement.commutateur.port_racine = nouveaux_etats[i].port_racine;
        }
    }

    free(nouveaux_etats);
    return changement;
}


// on lance les itérations jusqu'à convergence, puis on définit les états finaux des ports
void executer_stp(Reseau *r)
{
    printf("\n=== Execution STP ===\n");
    int iteration = 0;

    // on tourne jusqu'à ce que plus rien change
    while (stp_iteration(r))
    {
        iteration++;
    }

    printf("Convergence STP atteinte en %d itérations.\n", iteration);

    // on marque les ports racine de chaque switch
    for (size_t i = 0; i < r->nb_equipements; i++)
    {
        if (r->equipements[i].type == TYPE_SWITCH)
        {
            Switch *sw = &r->equipements[i].equipement.commutateur;

            if (sw->port_racine != -1)
            {
                sw->etats_ports[sw->port_racine] = PORT_RACINE;
            }
        }
    }

    // pour chaque lien entre deux switches, on décide qui est désigné et qui est bloqué
    for (size_t l = 0; l < r->nb_liens; l++)
    {
        size_t eq1 = r->liens[l].equipement_1;
        size_t eq2 = r->liens[l].equipement_2;

        if (r->equipements[eq1].type == TYPE_SWITCH && r->equipements[eq2].type == TYPE_SWITCH)
        {
            Switch *sw1 = &r->equipements[eq1].equipement.commutateur;
            Switch *sw2 = &r->equipements[eq2].equipement.commutateur;
            int port_eq1 = r->liens[l].port_eq1;
            int port_eq2 = r->liens[l].port_eq2;

            // le switch le plus proche de la racine devient désigné sur ce lien
            bool eq1_designe = false;

            if (sw1->cout_chemin_racine < sw2->cout_chemin_racine)
            {
                eq1_designe = true;
            }
            else if (sw1->cout_chemin_racine > sw2->cout_chemin_racine)
            {
                eq1_designe = false;
            }
            else
            {
                // égalité de coût donc on départage avec la priorité/MAC
                if (est_meilleur_bridge(sw1->priorite, sw1->mac, sw2->priorite, sw2->mac))
                {
                    eq1_designe = true;
                }
                else
                {
                    eq1_designe = false;
                }
            }

            if (eq1_designe)
            {
                sw1->etats_ports[port_eq1] = PORT_DESIGNE;

                // on bloque l'autre côté seulement si c'est pas déjà un port racine
                if (sw2->etats_ports[port_eq2] != PORT_RACINE)
                {
                    sw2->etats_ports[port_eq2] = PORT_BLOQUE;
                }
            }
            else
            {
                sw2->etats_ports[port_eq2] = PORT_DESIGNE;

                if (sw1->etats_ports[port_eq1] != PORT_RACINE)
                {
                    sw1->etats_ports[port_eq1] = PORT_BLOQUE;
                }
            }
        }
    }

    printf("=====================\n");
}