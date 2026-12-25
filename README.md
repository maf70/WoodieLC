# Controleur de chaudiere à plaquette de bois

Ce controleur est une version low cost et plus robuste du projet woodie:
https://github.com/maf70/Woodie.git

Le meme pcb est reutilisé sans le PI zero.
Des connexions ont été rajoutées pour relier les capteurs/commandes entre le connecteur PI à 40 pins et les entrées/sorties du Nano (ATMega328P).

## Description 

La chaudiere se compose de:
- Un moteur entrainant une vis sans fin pour convoyer les plaquettes de la trémie vers le foyer.
- un opto-coupleur(s) (LM393) pour controler la rotation de la vis
- un moteur entrainant un ventilateur pour activer la combustion
- un capteur de temperature (DS18B20) de l'eau en sortie de chaudiere
- un capteur de temperature (DS18B20) de sécurité placé sur la vis.

Fonctionnement de la chaudiere:
- En debut de cycle (durée nominale 1 minutes), la vis et le ventilateur sont actionnés
- au bout de 10 secondes, la vis d'alimentation est arretée
- au bout de 50 minutes, le ventilateur est arreté
- au bout de 1 minute, le cycle recommence
- Si la temperature de l'eau est atteinte en fin de cycle, arret des cycles de chauffe
- Dès que la temperature redescend en dessous du seuil bas, redemarrage des cycles de chauffe
- Controle en permanance que les capteurs de temperatures sont toujours valides et que la temperature de securité n'est pas atteinte
- En cas de blocage de la vis, on arrete le moteur puis on le fait tourner en sens inverse pendant quelques secondes
- Verification que le moteur tourne en sens inverse

Securité / detections d'erreur
- Si la sonde de température sur la vis se declenche (seuil haut), on arrete pour éviter que le feu n'atteigne la trémie.
- Si la temperature de l'eau atteint un seuil bas, on arrete l'alimentation pour éviter de remplir le foyer car la chaudiere est probablement eteinte.
- si le nombre de blocage moteur atteint le max, on arrete egalement la chaudiere pour ne pas fatiguer le moteur.
- Si les 2 sondes de temperature ne sont pas correctement detectées (panne ou faux contact), on arrete également la chaudiere.

Le hardware du controleur de la chaudiere :
![](images/pcb.jpg)
- un arduino NANO avec un 328P
- D'une carte 4 relais pour commander le moteur et son inversion, ainsi que le ventilateur
- D'un afficheur SSD1306 pour indiquer l'etat des capteurs et gerer les differents mode du controleur.
- De 4 boutons.

Pour les tests, un banc de test remplace la chaudiere :
![](images/Bench.jpg)

- structure à base de jouet "Knex"
- un petit moteur 12V remplace le moteur de la vis
- celui-ci entraine un cd-rom sur lequel est positionné l'optocoupleur
- un spot à led (3 W) actionné par le relais du ventilateur simule la combustion activée par la ventilation.
- la sonde temperature de l'eau est positionné sous le spot
- la sonde securité mesure la temperature ambiante et peut etre placée sous le spot pour simuler un probleme.
- les consignes de temperatures sont adaptées en fonction du banc

## Mode d'emploi

### Boutons

| Bouton | Repère | Rôle général |
|---|---|---|
| **MENU** | S1 / A0 | Navigation entre les menus |
| **OK** | S2 / A1 | Validation, redémarrage ou action selon l'écran |
| **DOWN** | S3 / A2 | Affichage détaillé ou commande manuelle selon l'écran |
| **UP** | S4 / A3 | Retour à l'affichage normal ou commande manuelle |

Les actions dépendent de l'écran. Les changements d'affichage sont généralement visibles au tour de boucle suivant, environ une seconde.

### Affichage commun

La première ligne rappelle toujours la température de l'eau, le nombre de détections optiques, le nombre de blocages moteur/vis et la température de la vis. Un `#` remplace une température lorsque la sonde est invalide.

### Écrans et commandes

| Écran | Description | OK | MENU | UP | DOWN |
|---|---|---|---|---|---|
| **VERSION / mise sous tension** | Affiche `VERSION`, la date et le numéro de version. Au démarrage, passe automatiquement en chaudière après environ 3 secondes. | Relance la chaudière en `REPOS`; peut sauter le décompte initial. | Sur `VERSION`, relance la chaudière. Sur `POWER_ON`, aucune action. | Aucune action | Aucune action |
| **BOILER** | Affiche `REPOS`, `CHAUFFE`, `DEMARRAGE` ou `STOP`, l'avancement du cycle et les statistiques. | Aucune action | Passe en `ARRET` et arrête les actionneurs. | Affichage normal | Affichage debug détaillé en taille 1 |
| **SECU** | Affiche `SECU:` avec `Te` ou `Tv`, les températures, le total des erreurs et la durée depuis l'entrée en sécurité. | Redémarre la chaudière : chauffage forcé pour `Te`, `REPOS` sinon. | Passe en `ARRET`. | Affichage normal | Affichage debug détaillé en taille 1 |
| **ERREUR** | Affiche `ERR:` avec le code d'erreur, les températures, le total des erreurs et la durée du compteur. | Redémarre la chaudière en `REPOS`, sauf pour `Te` qui utilise le chauffage forcé. | Passe en `ARRET`. | Affichage normal | Affichage debug détaillé en taille 1 |
| **ARRET** | Affiche `ARRET`, `INV VENTIL` et `VIS REGL.` pour les commandes manuelles. | Démarre le ventilateur. | Passe en `REGLAGE`. | Démarre le moteur/vis en sens inverse. | Démarre le moteur/vis en sens normal. |
| **REGLAGE** | Affiche le nom et la valeur du paramètre en cours de modification. | Valide la valeur et passe au paramètre suivant. En fin de liste, redémarre la chaudière. | Passe en `STATS`. | Incrémente la valeur. | Décrémente la valeur. |
| **STATS** | Affiche le temps depuis la mise sous tension, le nombre total de cycles et le nombre total de chauffes. | Relance la chaudière en `REPOS`. | Passe en `VERSION`. | Aucune action | Aucune action |

### Menu ON

**Normal (T2)**

```text
54 12 0 50
 CHAUFFE
120 3 3
4 125
```

**Debug (T2 + détails T1)**

```text
54 12 0 50
 CHAUFFE
120 3
2 1  0 0 0
10 4 4 125
1.03 2J 3h 0
```

- **Normal** : état de la chaudière, `tic`, nombre de cycles en cours, total des erreurs, `stat_cycle` et `stat_repos`.
- **Debug** : compteurs d'erreurs température et sondes séparés, statistiques de cycles, numéro de version et temps de fonctionnement depuis la mise sous tension.

Les états sont `REPOS` (attente du seuil de démarrage), `CHAUFFE` (cycles normaux), `DEMARRAGE` (chauffage forcé) et `STOP` (chaudière arrêtée).

### Menu ARRET

```text
54 12 0 50
  ARRET
INV VENTIL
VIS  REGL.
```

Cet écran permet les essais manuels : ventilation avec **OK**, vis en sens normal avec **DOWN**, vis en sens inverse avec **UP**. **MENU** ouvre les réglages.

### Menu REGLAGE

```text
54 12 0 50
 REGLAGE
T Start:
54
```

Cet écran permet de modifier les paramètres de fonctionnement. **UP/DOWN** modifient la valeur, **OK** la valide et passe au suivant, **MENU** retourne à `STATS`. Les valeurs sont sauvegardées en EEPROM ; une valeur hors plage est remplacée par la valeur par défaut au démarrage.

| Label | Description | Min | Max | Défaut |
|---|---|---:|---:|---:|
| `T Start` | Seuil bas de démarrage de la chauffe | 28 | 70 | 54 |
| `T Stop` | Seuil haut d'arrêt de la chauffe | 33 | 71 | 55 |
| `Cycle` | Durée d'un cycle | 30 | 999 | 240 |
| `Ventilo` | Durée de ventilation | 20 | 999* | 220 |
| `Moteur` | Durée de fonctionnement de la vis | 2 | 100* | 10 |
| `Invers.` | Durée de l'inversion moteur | 1 | 10 | 2 |
| `Compteur` | Nombre minimal de détections optiques | 2 | 30 | 5 |
| `Blocages` | Nombre maximal de blocages | 1 | 15 | 3 |
| `T Secu` | Seuil bas de sécurité eau | 25 | 50 | 27 |
| `T Vis` | Seuil haut de sécurité vis | 25 | 70 | 50 |
| `Sonde T` | Affectation des sondes eau/vis | 1 | 2 | 1 |

\* `Ventilo` et `Moteur` sont aussi limités à `tempo_cycle - 1`.

UP/DOWN peuvent être maintenues : la valeur varie alors environ une fois par seconde.

### Menu STATS

```text
54 12 0 50
  STATS
2J 3h 0

10 4
```

Affiche le temps depuis la mise sous tension, le nombre total de cycles et le nombre total de chauffes. **OK** relance la chaudière en `REPOS`; **MENU** passe en `VERSION`.

### Menu VERSION

```text
54 12 0 50
 VERSION
21-dec-26
1.03
```

Affiche la date et le numéro de la version définies dans `config.h`. **OK** relance la chaudière. Dans le code actuel, **MENU** relance également la chaudière ; il ne retourne pas à `STATS`.

### Menu SECU

Le moteur et le ventilateur sont arrêtés. L'écran affiche `SECU:` avec `Te` (température eau trop basse) ou `Tv` (température vis trop haute).

**Normal (T2)**

```text
54 12 0 50
SECU: Te
54 50 3
12h 20mn
```

**Debug (T2 + détails T1)**

```text
54 12 0 50
SECU: Te
2 1 0 0 0
10 4 4 125
1.03 12h 20mn
```

- **Normal** : températures actuelles, total des erreurs température et sondes, puis durée depuis l'entrée en sécurité.
- **Debug** : compteurs d'erreurs individuels, statistiques, numéro de version et durée, en taille 1.

**OK** redémarre la chaudière : chauffage forcé pour `Te`, `REPOS` sinon. **MENU** passe en `ARRET`; **UP/DOWN** changent l'affichage normal/debug.

### Menu ERREUR

**Normal (T2)**

```text
54 12 0 50
ERR: M
54 50 3
12h 20mn
```

**Debug (T2 + détails T1)**

```text
54 12 0 50
ERR: M
2 1 0 0 0
10 4 4 125
1.03 12h 20mn
```

Le moteur et le ventilateur sont arrêtés. L'écran affiche `ERR:` avec le code d'erreur, les températures et le total des erreurs.

- **Normal** : températures actuelles, total des erreurs et durée du compteur.
- **Debug** : compteurs d'erreurs individuels, statistiques, numéro de version et durée, en taille 1.

**OK** redémarre la chaudière en `REPOS`, sauf pour `Te` qui utilise le chauffage forcé. **MENU** passe en `ARRET`; **UP/DOWN** changent l'affichage normal/debug.

| Code | Signification | Conduite à tenir |
|---|---|---|
| `Te` | Température de l'eau trop basse | Vérifier le foyer, puis utiliser OK pour un redémarrage forcé |
| `Tv` | Température de la vis trop haute | Vérifier la surchauffe avant de redémarrer |
| `0T` | Aucune sonde détectée | Vérifier le câblage et les connecteurs |
| `1T` | Une seule sonde détectée | Vérifier la présence et le câblage des deux sondes |
| `xT` | Plus de deux sondes détectées | Vérifier le câblage |
| `M` | Nombre maximal de blocages moteur atteint | Dégager le moteur avant de redémarrer |
| `Tr` | Échecs répétés de lecture des températures | Vérifier les sondes et leurs connexions |
| `S?` / `E?` | Code inconnu | Consulter l'affichage debug |

### Points à connaître

- Il faut identifier la cause d'une sécurité ou d'une erreur avant d'appuyer sur **OK** pour redémarrer.
- En `SECU`, le compteur de durée est réinitialisé à l'entrée en sécurité. En `ERREUR`, il n'est pas réinitialisé spécifiquement à l'entrée dans ce mode.
- Les maquettes texte sont simplifiées et ne simulent pas le wrap automatique de l'OLED ; les images matérielles sont conservées.


## Annexe 1: adaptation du PCB

2 possibilités: 5V ou 12V:

Avantage du 12V: facilement disponible

Inconvenient du 12V: Dissipation thermique
- C'est le nano qui fournit le 5V (Ecran, capteur optique, sondes, commutation relais).
- La commutation d'un relai consomme 60 mA, soit 120 mA qd 2 relais sont actionnés simultanement, soit une disspation thermique de 0.12 * (12-5) = 0.84W
- Pour la durée de vie du regulateur, il est preferable ds ce cas d'avoir de remplacer les relais 5V par des relais 12V et de brancher la commutation des relais direcement sur l'alimentation 12V.

### Commun

- Relier le 5V et le 3.3
- Relier les broches du connecteur d'alimentation

Entre le connecteur PiZero et Nano:
- Cablage des GPIO boutons
- Cablage des GPIO relais
- Cablage du bus 1-Wire (Sondes thermique)
- Cablage capteur optique

L'ecran SSD1306 est cablé sur un bus I2C et il n'y a pas de modification necessaire.

Pour la fixation mecanique, les connecteurs RTC et detection secteurs ont été conservé. Les pistes RTC ont été coupées pour ne pas consommer de courant.

### Alimentation 5V
![](images/pcb_verso.jpg)

### Alimentation 12V

- Couper piste 5V
- Relier JD-VCC au 12V


