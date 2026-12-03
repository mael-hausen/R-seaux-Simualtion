#include "utils.h"
#include <stdio.h>


// convertit une string "AA:BB:CC:DD:EE:FF" en tableau d'octets
void string_to_mac(const char *str, mac_adress mac)
{
    sscanf(str, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx",
           &mac[0], &mac[1], &mac[2], &mac[3], &mac[4], &mac[5]);
}


// pareil mais pour une IP "192.168.1.1" -> tablo de 4 octets
void string_to_ip(const char *str, ip_adress ip)
{
    sscanf(str, "%hhu.%hhu.%hhu.%hhu",
           &ip[0], &ip[1], &ip[2], &ip[3]);
}
 

// affiche une MAC dans le format classique AA:BB:CC:DD:EE:FF
void afficher_mac(mac_adress mac)
{
    printf("%02x:%02x:%02x:%02x:%02x:%02x", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}


// affiche une IP dans le format classique 192.168.1.1
void afficher_ip(ip_adress ip)
{
    printf("%d.%d.%d.%d", ip[0], ip[1], ip[2], ip[3]);
}


// compare deux adresses MAC octet par octet, renvoie true si c'est les meme
bool mac_egale(mac_adress m1, mac_adress m2)
{
    for (int i = 0; i < 6; i++)
    {
        if (m1[i] != m2[i])
        {
            return false;
        }
    }
    return true;
}