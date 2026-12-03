#include "reseau.h"
#include "stp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


Reseau* charger_reseau(const char *nom_fichier)
{
    // on ouvre le fichier de config
    FILE *f = fopen(nom_fichier, "r");
    if (!f)
    {
        perror("Erreur ouverture fichier");
        return NULL;
    }

    Reseau *r = malloc(sizeof(Reseau));
    char ligne[256];

    // première ligne : nombre d'équipements et de liens
    if (fgets(ligne, sizeof(ligne), f) == NULL)
    {
        free(r);
        fclose(f);
        return NULL;
    }

    sscanf(ligne, "%zu %zu", &r->nb_equipements, &r->nb_liens);
    r->equipements = malloc(r->nb_equipements * sizeof(Noeud));
    r->liens = malloc(r->nb_liens * sizeof(Lien));

    // on garde en mémoire combien de ports sont déjà utilisés par switch
    int *ports_utilises = calloc(r->nb_equipements, sizeof(int));

    // on lit chaque équipement ligne par ligne
    for (size_t i = 0; i < r->nb_equipements; i++)
    {
        if (fgets(ligne, sizeof(ligne), f) == NULL)
        {
            break;
        }

        int type;
        sscanf(ligne, "%d;", &type);

        // type 1 = station
        if (type == 1)
        {
            r->equipements[i].type = TYPE_STATION;
            char mac_str[20], ip_str[20];
            sscanf(ligne, "1;%[^;];%s", mac_str, ip_str);
            string_to_mac(mac_str, r->equipements[i].equipement.station.mac);
            string_to_ip(ip_str, r->equipements[i].equipement.station.ip);
        }
        // type 2 = switch
        else if (type == 2)
        {
            r->equipements[i].type = TYPE_SWITCH;
            char mac_str[20];
            int nb_ports, priorite;
            sscanf(ligne, "2;%[^;];%d;%d", mac_str, &nb_ports, &priorite);
            string_to_mac(mac_str, r->equipements[i].equipement.commutateur.mac);
            r->equipements[i].equipement.commutateur.nb_ports = nb_ports;
            r->equipements[i].equipement.commutateur.priorite = priorite;
            r->equipements[i].equipement.commutateur.table_commutation = NULL;
            r->equipements[i].equipement.commutateur.nb_entrees_table = 0;

            // tous les ports sont inconnus au départ
            r->equipements[i].equipement.commutateur.etats_ports = malloc(nb_ports * sizeof(EtatPort));
            for (int p = 0; p < nb_ports; p++)
            {
                r->equipements[i].equipement.commutateur.etats_ports[p] = PORT_INCONNU;
            }
        }
    }

    // maintenant on lit les liens entre équipements
    for (size_t i = 0; i < r->nb_liens; i++)
    {
        if (fgets(ligne, sizeof(ligne), f) == NULL)
        {
            break;
        }

        size_t eq1, eq2;
        int cout;
        sscanf(ligne, "%zu;%zu;%d", &eq1, &eq2, &cout);

        r->liens[i].equipement_1 = eq1;
        r->liens[i].equipement_2 = eq2;
        r->liens[i].cout = cout;

        // on assigne un numéro de port seulement si c'est un switch
        // les stations n'ont pas de pors numérotés donc on met -1
        if (r->equipements[eq1].type == TYPE_SWITCH)
        {
            if (ports_utilises[eq1] >= r->equipements[eq1].equipement.commutateur.nb_ports) {
                printf("Erreur : Impossible de connecter le lien, pas assez de ports sur le Switch %zu !\n", eq1);
                exit(1);
            }
            
            r->liens[i].port_eq1 = ports_utilises[eq1]++;
        }
        else
        {
            r->liens[i].port_eq1 = -1;
        }

        if (r->equipements[eq2].type == TYPE_SWITCH)
        {
            if (ports_utilises[eq2] >= r->equipements[eq2].equipement.commutateur.nb_ports) {
                printf("Erreur : Impossible de connecter le lien, pas assez de ports sur le Switch %zu !\n", eq2);
                exit(1);
            }
            
            r->liens[i].port_eq2 = ports_utilises[eq2]++;
        }
        else
        {
            r->liens[i].port_eq2 = -1;
        }
    }

    free(ports_utilises);
    fclose(f);

    // on initialise le STP maintenant que le réseau est chargé
    initialiser_stp(r);

    return r;
}


void liberer_reseau(Reseau *r)
{
    if (!r)
    {
        return;
    }

    // pour chaque switch on libère sa table de commutation et ses états de ports
    for (size_t i = 0; i < r->nb_equipements; i++)
    {
        if (r->equipements[i].type == TYPE_SWITCH)
        {
            if (r->equipements[i].equipement.commutateur.table_commutation)
            {
                free(r->equipements[i].equipement.commutateur.table_commutation);
            }

            if (r->equipements[i].equipement.commutateur.etats_ports)
            {
                free(r->equipements[i].equipement.commutateur.etats_ports);
            }
        }
    }

    // puis on libère le reste
    if (r->equipements)
    {
        free(r->equipements);
    }

    if (r->liens)
    {
        free(r->liens);
    }

    free(r);
}


void afficher_reseau(Reseau *r)
{
    if (!r)
    {
        return;
    }

    printf("=== Réseau (%zu équipements, %zu liens) ===\n", r->nb_equipements, r->nb_liens);

    // si ya trop d'équipements on affiche pas tout, ca serait pas bo et lisible
    if (r->nb_equipements > 50)
    {
        printf("[!] Affichage détaillé masqué (plus de 50 équipements).\n");
        printf("==========================================\n");
        return;
    }

    for (size_t i = 0; i < r->nb_equipements; i++)
    {
        printf("[%zu] ", i);

        if (r->equipements[i].type == TYPE_STATION)
        {
            afficher_station(r->equipements[i].equipement.station);
        }
        else if (r->equipements[i].type == TYPE_SWITCH)
        {
            afficher_switch(r->equipements[i].equipement.commutateur);
        }
    }

    // on affiche tous les liens avec leurs ports et coûts
    printf("--- Liens ---\n");

    for (size_t i = 0; i < r->nb_liens; i++)
    {
        printf("Lien: Eq %zu (port %d) <--> Eq %zu (port %d) | Coût: %d\n",
            r->liens[i].equipement_1, r->liens[i].port_eq1,
            r->liens[i].equipement_2, r->liens[i].port_eq2,
            r->liens[i].cout);
    }

    printf("===============================================\n");
}