# Mini-STEP

Projet de BE C++ sur ESP8266, réalisé par Adrien Borsato et Merlin Bergon.

Ce projet est une STEP (station de transfert d'énergie par pompage) miniature. Lorsque la production solaire est supérieure à la consommation, une pompe remplit le bassin supérieur. Lorsqu'elle est insuffisante, une vanne s'ouvre et l'eau redescend.

## Branchements

- Potentiomètre (consommation) : A0
- Convertisseur ADS1115 : I2C, avec le capteur de lumière (production solaire) sur son entrée A0
- Écran LCD : I2C
- Capteur à ultrason (niveau d'eau) : D5
- Servomoteur (vanne) : D6
- Relais (pompe) : D7

La pompe possède sa propre alimentation 12 V, qui ne doit jamais être reliée à la carte.

## Compilation

1. Dans l'IDE Arduino, installer la carte esp8266 et sélectionner NodeMCU 1.0 (ESP-12E Module).
2. Installer les bibliothèques `Grove - LCD RGB Backlight` et `Adafruit ADS1X15`.
3. Régler `Tools > C++ Exceptions` sur `Enabled` (obligatoire pour compiler).
4. Ouvrir `project_name/project_name.ino` et téléverser le programme.

## Utilisation

Le programme démarre automatiquement. Le potentiomètre règle la consommation et l'éclairage du capteur de lumière règle la production solaire.

L'écran affiche la production solaire (S), la puissance hydraulique (H) et la consommation (C) en MW, puis le niveau du bassin et l'état du système :

- `POMPE` : production excédentaire, le bassin se remplit
- `TURBINE` : production insuffisante, l'eau redescend
- `STABLE` : équilibre, l'eau reste stockée
- `PLEIN` : bassin plein, pompage arrêté
- `ALERTE` : bassin vide, turbinage impossible
- `ERREUR CAPTEUR` : mesure du niveau impossible, système arrêté
