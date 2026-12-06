# Simulateur de Réseau Ethernet — Commutation & STP (SAÉ 2.03)

Simulateur en **C** d'un réseau local Ethernet (couche 2) réalisé dans le cadre de la **SAÉ 2.03 (Réseaux)**.  
Le programme permet de charger une topologie réseau depuis un fichier de configuration, d'exécuter le protocole **Spanning Tree Protocol (STP)** pour éliminer les boucles, puis de simuler l'envoi et la **commutation de trames Ethernet** entre stations.

---

## Fonctionnalités

- **Modélisation du réseau** : gestion de stations (adresse MAC + IP) et de commutateurs / switches (adresse MAC, nombre de ports, priorité STP, table de commutation dynamique, états des ports).
- **Chargement de topologie** : lecture de fichiers de configuration décrivant les équipements et les liens pondérés (coût des liens et attribution automatique des ports).
- **Protocole STP (Spanning Tree Protocol)** :
  - Élection du pont racine (*Root Bridge*) selon la priorité la plus basse (départage par adresse MAC).
  - Propagation itérative jusqu'à convergence pour calculer le coût minimal vers la racine.
  - Détermination automatique de l'état de chaque port : `PORT_RACINE`, `PORT_DESIGNE` ou `PORT_BLOQUE`.
- **Commutation de trames Ethernet** :
  - Construction de trames Ethernet (préambule, SFD, MAC destination/source, EtherType, payload).
  - Apprentissage dynamique des adresses MAC sources dans les tables de commutation.
  - Diffusion (*flooding*) si la MAC destination est inconnue, ou transfert ciblé sur le port correspondant si elle est connue.
  - Respect des ports bloqués par le STP pour éviter les tempêtes de diffusion.

---

## Structure du projet

```text
.
├── Makefile          # Compilation du projet (gcc -Wall -Wextra -g)
├── main.c            # Point d'entrée et scénario de test complet
├── equipements.h/.c  # Structures Station, Switch, Noeud et affichage
├── reseau.h/.c       # Chargement, affichage et libération du réseau
├── trame.h/.c        # Structure et affichage d'une trame Ethernet
├── commutation.h/.c  # Simulation d'envoi, apprentissage MAC, flooding et transfert
├── stp.h/.c          # Algorithme Spanning Tree Protocol (convergence et états des ports)
├── utils.h/.c        # Conversion et affichage d'adresses MAC et IP
├── config.txt        # Fichier de configuration chargé par défaut
├── configs/          # Topologies de test supplémentaires (.lan, .txt)
└── sujet/            # Énoncé du projet et documentation STP
```

---

## Prérequis

- `gcc`
- `make`

---

## Compilation et exécution

### Compiler le projet
```bash
make
```

### Lancer la simulation

Avec le fichier de configuration par défaut (`config.txt`) :
```bash
./main
```

Avec un autre fichier de configuration (par exemple depuis `configs/`) :
```bash
./main configs/mylan.lan
```

### Nettoyer les fichiers compilés
```bash
make clean
```

---

## Format des fichiers de configuration

Un fichier de topologie suit la structure suivante :

1. **En-tête** : `<nb_equipements> <nb_liens>`
2. **Équipements** (numérotés à partir de `0` dans l'ordre d'apparition) :
   - **Station** : `1;<adresse_MAC>;<adresse_IP>`
   - **Switch** : `2;<adresse_MAC>;<nb_ports>;<priorite_STP>`
3. **Liens** :
   - `<id_equipement_1>;<id_equipement_2>;<cout>`

### Exemple (`config.txt`)

```text
4 3
2;01:45:23:a6:f7:ab;8;1024
1;54:d6:a6:82:c5:23;130.79.80.21
1;c8:69:72:5e:43:af;130.79.80.27
1;77:ac:d6:82:12:23;130.79.80.42
0;1;4
0;2;19
0;3;4
```

---

## Déroulement d'une exécution

<img width="676" height="674" alt="image" src="https://github.com/user-attachments/assets/d2096d16-ffea-4059-8b5b-09c8beecc406" />
<img width="772" height="721" alt="image" src="https://github.com/user-attachments/assets/2e57d452-a7d5-42fa-85de-8f807c2e6334" />


Lors du lancement de `./main`, le programme exécute automatiquement :

1. **Chargement du réseau** depuis le fichier fourni (ou `config.txt` par défaut) et affichage de la topologie initiale.
2. **Exécution du protocole STP** jusqu'à convergence et mise à jour des états des ports de chaque switch.
3. **Test de commutation** entre les deux premières stations trouvées :
   - **Premier envoi (Station A → Station B)** : table vide → apprentissage de la MAC source et diffusion (*flooding*).
   - **Réponse (Station B → Station A)** : MAC destination connue → commutation directe vers le bon port.
4. **Affichage de l'état final** du réseau (tables de commutation remplies et états des ports STP).
