#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "reseau.h"
#include "commutation.h"
#include "stp.h"

int main(int argc, char *argv[])
{
    // par défaut on charge config.txt, mais on peut en passer un autre en argument
    const char *nom_fichier = "config.txt";

    if (argc > 1)
    {
        nom_fichier = argv[1];
    }

    // étape 1 & 2 : on charge le réseau depuis le fichier
    printf("--- Test Etape 1 & 2 : Chargement du réseau (%s) ---\n", nom_fichier);
    Reseau *r = charger_reseau(nom_fichier);

    if (!r)
    {
        printf("Erreur lors du chargement du réseau.\n");
        return 1;
    }

    afficher_reseau(r);

    // étape 4 : on lance le STP pour éviter les boucles dans le réseau
    printf("\n--- Test Etape 4 : Exécution du protocole STP ---\n");
    executer_stp(r);
    afficher_reseau(r);

    // étape 3 : on cherche deux stations pour tester la commutation
    printf("\n--- Test Etape 3 : Commutation de trame ---\n");

    size_t id_src = (size_t)-1;
    size_t id_dest = (size_t)-1;

    for (size_t i = 0; i < r->nb_equipements; i++)
    {
        if (r->equipements[i].type == TYPE_STATION)
        {
            if (id_src == (size_t)-1)
            {
                id_src = i;
            }
            else if (id_dest == (size_t)-1)
            {
                id_dest = i;
                break;
            }
        }
    }

    // on a trouvé deux stations, on peut tester
    if (id_src != (size_t)-1 && id_dest != (size_t)-1)
    {
        // on construit la première trame (src -> dest)
        TrameEthernet trame1 = {0};

        for (int i = 0; i < 7; i++)
        {
            trame1.preambule[i] = 0xAA;
        }

        trame1.sfd = 0xAB;
        memcpy(trame1.destination, r->equipements[id_dest].equipement.station.mac, 6);
        memcpy(trame1.source, r->equipements[id_src].equipement.station.mac, 6);
        trame1.type = 0x0800;

        uint8_t data[] = {0x45, 0x00, 0x00, 0x28, 0xab, 0xcd};
        trame1.donnees = data;
        trame1.taille_donnees = sizeof(data);

        // premer envoi : la table est vide donc ca va flooder
        printf("\n>>> Envoi d'une trame de Station %zu vers Station %zu (Apprentissage et Inondation) <<<\n", id_src, id_dest);
        simuler_envoi_trame(r, id_src, &trame1);

        // deuxième envoi : cette fois la table connait les MAC donc ca commute directement
        printf("\n>>> Envoi d'une réponse de Station %zu vers Station %zu (Commutation) <<<\n", id_dest, id_src);

        TrameEthernet trame2 = trame1;
        memcpy(trame2.destination, r->equipements[id_src].equipement.station.mac, 6);
        memcpy(trame2.source, r->equipements[id_dest].equipement.station.mac, 6);

        simuler_envoi_trame(r, id_dest, &trame2);
    }
    else
    {
        // pas assez de stations dans le fichier de config
        printf("Pas assez de stations dans le réseau pour tester la commutation.\n");
    }

    // on affiche l'état final pour vérifier que tout s'est bien passé
    printf("\n--- Etat final du réseau ---\n");
    afficher_reseau(r);

    liberer_reseau(r);
    return 0;
}