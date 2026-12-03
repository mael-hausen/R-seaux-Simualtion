#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>
#include <stdbool.h>


// une adresse MAC c'est 6 octets, une IP c'est 4 octets
typedef uint8_t mac_adress[6];
typedef uint8_t ip_adress[4];


// conversion depuis une string vers le tableau d'octets correspondant
void string_to_mac(const char *str, mac_adress mac);
void string_to_ip(const char *str, ip_adress ip);

// affichage dans le format classique (AA:BB:CC:DD:EE:FF pour MAC, x.x.x.x pour IP)
void afficher_mac(mac_adress mac);
void afficher_ip(ip_adress ip);

// compare deux MACs, renvoie true si elles sont identiques
bool mac_egale(mac_adress m1, mac_adress m2);


#endif