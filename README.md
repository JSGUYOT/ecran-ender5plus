# Écran tactile pour Ender 5 Plus sous Klipper

Une interface en français pour piloter une Creality Ender 5 Plus sous Klipper depuis un petit écran tactile. L'écran est autonome : il parle à l'imprimante par le Wi-Fi, à travers Moonraker.

![Accueil](docs/01-accueil.png)

À l'allumage, une petite Ender 5 imprime un vase :

![Allumage](docs/00-allumage.png)

| Impression en cours | Températures |
|---|---|
| ![Impression](docs/02-impression.png) | ![Températures](docs/03-chauffe.png) |
| **Mouvements** | **Fichiers** |
| ![Mouvements](docs/04-bouger.png) | ![Fichiers](docs/05-fichiers.png) |
| **Plateau** | **Affiner** |
| ![Plateau](docs/07-plateau.png) | ![Affiner](docs/08-affiner.png) |

Ces images viennent du simulateur, avec des valeurs d'exemple.

## Ce qu'il fait

- **Accueil** : températures, préchauffage, origines ; pendant une impression, progression, temps restant, heure de fin, couche, pause et annulation.
- **Chauffe** : réglage de la buse et du plateau, courbe des 10 dernières minutes, préréglages PLA (205/60), PETG (235/75) et TPU (220/50).
- **Bouger** : déplacements X, Y, Z, origines, pousser ou retirer le filament, libérer les moteurs.
- **Fichiers** : les 60 plus récents, avec durée, poids et températures avant de lancer.
- **Plateau** : mesure à chaud ou à froid, carte des écarts, test du palpeur.
- **Affiner** : vitesse, débit, ventilateur et hauteur de buse pendant l'impression.
- **Système** : luminosité, veille, couleur, macros, console G-code, Wi-Fi, mise à jour par Wi-Fi.
- **Arrêt d'urgence** accessible depuis toutes les pages du menu.

## Matériel

| Élément | Modèle |
|---|---|
| Écran | Freenove **FNK0115L**, 4,3 pouces IPS, 800 × 480, tactile capacitif |
| Processeur | ESP32-S3, 16 Mo de mémoire flash, avec PSRAM |
| Définition de carte utilisée | `esp32-8048S043C` (Sunton), aux broches identiques |
| Imprimante | Creality Ender 5 Plus sous Klipper, avec Moonraker et un BLTouch |
| Alimentation | USB 5 V |

**Ne pas alimenter l'écran par le connecteur de l'écran d'origine de l'imprimante.**

Seul le FNK0115L a été essayé. Une autre imprimante Klipper demande d'adapter les limites de déplacement (350 × 350 × 400 mm) et les préréglages dans `src/ui.cpp`.

## Installation

Prévue pour Linux.

### 1. Préparer les outils

```bash
python3 -m venv ~/.local/share/platformio-venv
~/.local/share/platformio-venv/bin/pip install platformio
python3 -m venv ~/.local/share/esptool
~/.local/share/esptool/bin/pip install esptool
```

### 2. Sauvegarder le logiciel d'origine

Brancher l'écran en USB, puis donner l'accès au port (à refaire après chaque branchement) :

```bash
sudo setfacl -m u:$USER:rw /dev/ttyUSB0
~/.local/share/esptool/bin/esptool --port /dev/ttyUSB0 --baud 921600 read-flash 0 0x1000000 origine-FNK0115L.bin
```

Garder ce fichier en lieu sûr. Il ne faut pas le publier s'il a été relevé après le réglage du Wi-Fi : il contiendrait le mot de passe.

### 3. Installer l'application

```bash
./installer.sh                       # garde le Wi-Fi, la clé et les réglages déjà enregistrés
./installer.sh --neuf                # efface toute la mémoire de l'écran, puis installe
./installer.sh /dev/ttyUSB1          # autre port
```

La première compilation télécharge les outils nécessaires.

### 4. Premier démarrage

![Wi-Fi](docs/18-wifi.png)

**Avec un téléphone ou un ordinateur :**

1. rejoindre le Wi-Fi « Ecran-Ender », avec le QR code ou le mot de passe affiché ;
2. une page s'ouvre, sinon aller sur `http://192.168.4.1` ;
3. choisir son Wi-Fi (2,4 GHz), puis donner l'adresse, le port et la clé d'API de l'imprimante.

**Ou directement sur l'écran :** choisir le réseau dans la liste, puis saisir l'adresse et la clé.

Si l'imprimante n'est pas réglée à cette étape, l'écran affiche ensuite sa propre adresse et un code, pour finir depuis un navigateur :

![Liaison avec l'imprimante](docs/20-relier.png)

- **Port** : 80 à travers Fluidd ou Mainsail, 7125 pour Moonraker en direct.
- **Clé d'API** : dans Fluidd, paramètres, partie Authentification. Inutile si Moonraker accepte l'écran sans clé.

Tout se modifie ensuite dans Système, Réseau.

## Utilisation prudente

- Les boutons agissent sur la vraie imprimante. Avant des origines ou une mesure : plateau vide, rien à portée de la tête.
- « Garder ce réglage », dans Affiner, enregistre la hauteur de buse et redémarre Klipper.
- L'arrêt d'urgence de l'écran passe par le Wi-Fi. Il ne remplace pas l'interrupteur de l'imprimante.

## Développement

| Chemin | Rôle |
|---|---|
| `src/ui.cpp` | Les pages |
| `src/main.cpp` | Liaison Moonraker, Wi-Fi, veille |
| `src/etat.h` | Données échangées entre les deux |
| `src/page.h` | Page web de réglage |
| `sim/faire.sh` | Dessine les pages sur le PC, sans l'écran |
| `controle.py` | Contrôle par USB : `etat`, `"page 3"`, `photo image.ppm` |
| `polices/creer.py` | Recrée les polices avec accents et icônes |

Le simulateur et les polices demandent ces outils en plus, et une première compilation déjà faite :

```bash
cd polices && npm ci && python3 -m venv venv && venv/bin/pip install fonttools brotli && cd ..
sim/faire.sh
```

## Revenir en arrière

Remettre le logiciel d'origine efface tous les réglages de l'écran :

```bash
~/.local/share/esptool/bin/esptool --port /dev/ttyUSB0 --baud 921600 write-flash --erase-all 0 origine-FNK0115L.bin
```

## Secrets

Le Wi-Fi, l'adresse et la clé de l'imprimante restent dans la mémoire de l'écran, sans chiffrement. Ils ne sont pas dans ce dépôt.

Le Wi-Fi de l'écran et la page de réglage n'existent que pendant le réglage, avec un mot de passe et un code tirés au hasard. La page ne renvoie jamais la clé enregistrée. Elle est en HTTP simple : à utiliser sur un réseau de confiance.

## Composants utilisés

[LVGL](https://lvgl.io) 8, [esp32-smartdisplay](https://github.com/suchmememanyskill/esp32-smartdisplay), ArduinoJson, WebSockets, police Montserrat et icônes Material Design Icons. Chaque composant garde sa propre licence.
