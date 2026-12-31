# Écran tactile pour Ender 5 Plus sous Klipper

[English](README.md) · **Français** · [Deutsch](README-DE.md) · [Español](README-ES.md) · [Italiano](README-IT.md)

Un petit écran tactile autonome pour piloter une Creality Ender 5 Plus sous Klipper. Il parle à l'imprimante par le Wi-Fi, à travers Moonraker, et se règle sans toucher au code.

![Animation d'allumage](docs/fr/allumage.gif)

![Accueil](docs/fr/01-accueil.png)

Interface en **français, anglais, allemand, espagnol et italien**. Les images de cette page viennent du simulateur, avec des valeurs d'exemple.

## Sommaire

1. [Matériel](#matériel)
2. [Installer l'image sur l'écran](#installer-limage-sur-lécran)
3. [Premier démarrage](#premier-démarrage)
4. [Trouver la clé d'API](#trouver-la-clé-dapi)
5. [Toutes les pages](#toutes-les-pages)
6. [Changer de langue](#changer-de-langue)
7. [Réinitialiser l'écran](#réinitialiser-lécran)
8. [En cas de problème](#en-cas-de-problème)
9. [Utilisation prudente](#utilisation-prudente)
10. [Compiler et modifier](#compiler-et-modifier)
11. [Revenir au logiciel d'origine](#revenir-au-logiciel-dorigine)
12. [Secrets](#secrets)
13. [Composants utilisés](#composants-utilisés)
14. [Licence](#licence)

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

### Où l'acheter

Prix : **environ une quarantaine d'euros** fin décembre 2026.

- [Amazon.fr, Freenove 4,3 pouces IPS 800 × 480 tactile capacitif](https://www.amazon.fr/dp/B0H93T6TZD)
- [Boutique officielle Freenove](https://store.freenove.com/products/fnk0115) : choisir la version **4,3 pouces IPS (FNK0115L)**

*Prix et liens relevés le 31 décembre 2026. Ils peuvent changer ou ne plus être valables par la suite : dans ce cas, chercher « Freenove FNK0115L ». Vérifier la référence avant d'acheter, car des modèles très proches existent (TN, 480 × 272, 5 pouces) et n'ont pas été essayés. Ces liens ne rapportent rien à l'auteur.*

## Installer l'image sur l'écran

Commandes prévues pour Linux. L'écran se branche à l'ordinateur en USB.

### 1. Installer l'outil d'écriture

```bash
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

### 3. Écrire l'image

Télécharger `ecran-ender5plus.bin` dans la partie **Releases** du dépôt, puis :

```bash
~/.local/share/esptool/bin/esptool --port /dev/ttyUSB0 --baud 921600 write-flash 0 ecran-ender5plus.bin
```

L'écran redémarre tout seul. Cette image complète **remet aussi les réglages à zéro**. Pour mettre à jour en gardant ses réglages, passer par `./installer.sh` (voir [Compiler et modifier](#compiler-et-modifier)).

## Premier démarrage

### 1. Choisir la langue

![Choix de la langue](docs/fr/26-langue.png)

### 2. Relier l'écran au Wi-Fi

L'écran crée son propre Wi-Fi, « Ecran-Ender », et affiche comment le rejoindre. Il lui faut un réseau en **2,4 GHz**.

![Relier au Wi-Fi](docs/fr/18-wifi.png)

**Avec un téléphone ou un ordinateur**

1. Scanner le QR code, ou rejoindre « Ecran-Ender » avec le mot de passe affiché.
2. Une page s'ouvre. Sinon, aller sur `http://192.168.4.1`.
3. Choisir son Wi-Fi, donner l'adresse, le port et la clé de l'imprimante, puis « Enregistrer et connecter ».

![Page web de réglage](docs/fr/web-wifi.png)

**Ou directement sur l'écran** : toucher son réseau dans la liste, puis taper le mot de passe.

![Clavier](docs/fr/19-clavier.png)

### 3. Relier l'imprimante

Si l'imprimante n'a pas été réglée à l'étape précédente, l'écran affiche son adresse et un code à six chiffres :

| **Sur l'écran** | **Saisie de l'adresse à la main** |
|---|---|
| ![Sur l'écran](docs/fr/20-relier.png) | ![Saisie de l'adresse à la main](docs/fr/21-adresse.png) |

Depuis un appareil relié au même Wi-Fi, ouvrir cette adresse, ou scanner le QR code qui contient déjà le code :

![Page web, réglage de l'imprimante](docs/fr/web-imprimante.png)

| Champ | Quoi mettre |
|---|---|
| Adresse | L'adresse de l'imprimante, celle qui ouvre Fluidd ou Mainsail. Exemple : `192.168.1.20` |
| Port | `80` à travers Fluidd ou Mainsail, `7125` pour Moonraker en direct |
| Clé d'API | Voir ci-dessous. À laisser vide si l'imprimante n'en demande pas |

Quand tout est bon, l'écran le confirme :

![Imprimante reliée](docs/fr/22-reliee.png)

Tout se modifie ensuite dans **Système, Réseau**.

## Trouver la clé d'API

**Dans Fluidd**

1. Ouvrir Fluidd dans un navigateur.
2. Aller dans les **Paramètres**, la roue dentée du menu.
3. Descendre jusqu'à la partie **Authentification**.
4. Appuyer sur le bouton **Clé API** : la clé s'affiche, avec de quoi la copier.

Ne pas appuyer sur « Rafraîchir » dans cette fenêtre : cela crée une nouvelle clé, et l'ancienne ne marche plus nulle part.

**Sans Fluidd**, sur la machine qui fait tourner Moonraker (chemin d'une installation habituelle) :

```bash
~/moonraker/scripts/fetch-apikey.sh
```

La clé est longue : la coller depuis la page web évite de la taper sur l'écran. Elle donne le contrôle complet de l'imprimante, donc ne pas la publier ni la laisser sur une photo.

## Toutes les pages

### Accueil

Au repos : températures, position, préchauffage, origines, mesure du plateau et refroidissement. Toucher la buse, le plateau ou le ventilateur ouvre un pavé pour donner la valeur exacte.

| **Au repos** | **Pavé numérique** |
|---|---|
| ![Au repos](docs/fr/01-accueil.png) | ![Pavé numérique](docs/fr/14-pave.png) |

Pendant une impression, l'accueil devient un tableau de bord : progression, temps restant, heure de fin, couche, vitesse et hauteur.

| **Impression en cours** | **En pause** |
|---|---|
| ![Impression en cours](docs/fr/02-impression.png) | ![En pause](docs/fr/15-pause.png) |
| **Terminée** | **Confirmation avant une action** |
| ![Terminée](docs/fr/16-terminee.png) | ![Confirmation avant une action](docs/fr/13-confirmation.png) |

### Chauffe

Réglage de la buse et du plateau par pas de 5°, courbe des 10 dernières minutes, et préréglages PLA (205/60), PETG (235/75) et TPU (220/50).

![Chauffe](docs/fr/03-chauffe.png)

### Bouger

Déplacements par pas de 0,1 à 50 mm (10 mm au plus en hauteur), origines, filament à pousser ou retirer, moteurs à libérer.

![Bouger](docs/fr/04-bouger.png)

### Fichiers

Les 60 fichiers les plus récents. En toucher un affiche la durée, le poids et les températures, puis permet de l'imprimer ou de le supprimer.

| **Liste** | **Fiche d'un fichier** |
|---|---|
| ![Liste](docs/fr/05-fichiers.png) | ![Fiche d'un fichier](docs/fr/06-fiche.png) |

### Plateau

Mesure à chaud ou à froid, carte des écarts en couleur, test du palpeur.

| **Carte mesurée** | **Avant la première mesure** |
|---|---|
| ![Carte mesurée](docs/fr/07-plateau.png) | ![Avant la première mesure](docs/fr/07-plateau-vide.png) |

### Affiner

Vitesse, débit, ventilateur et hauteur de buse, même pendant l'impression. « Garder ce réglage » enregistre la hauteur dans l'imprimante, au repos seulement.

![Affiner](docs/fr/08-affiner.png)

### Système

| **Écran : luminosité, veille, couleur, langue** | **Macros de l'imprimante** |
|---|---|
| ![Écran : luminosité, veille, couleur, langue](docs/fr/09-systeme.png) | ![Macros de l'imprimante](docs/fr/12-macros.png) |
| **Console G-code** | **Réseau et mise à jour** |
| ![Console G-code](docs/fr/10-console.png) | ![Réseau et mise à jour](docs/fr/11-reseau.png) |

« Relancer la carte mère » redémarre la carte de **l'imprimante**, pas l'écran.

### Arrêt d'urgence et alertes

Le bouton rouge du menu coupe tout, après confirmation. Si l'imprimante s'arrête ou refuse la clé, l'écran l'explique et propose quoi faire.

| **Imprimante arrêtée** | **Clé refusée** |
|---|---|
| ![Imprimante arrêtée](docs/fr/17-arret.png) | ![Clé refusée](docs/fr/23-refus.png) |

## Changer de langue

Dans **Système, Écran**, bouton « Langue », ou en haut de la page de Wi-Fi. La page web suit la langue de l'écran. Les messages techniques de Klipper restent en anglais.

| **English** | **Deutsch** |
|---|---|
| ![English](docs/en/01-accueil.png) | ![Deutsch](docs/de/01-accueil.png) |
| **Español** | **Italiano** |
| ![Español](docs/es/01-accueil.png) | ![Italiano](docs/it/01-accueil.png) |

## Réinitialiser l'écran

Dans **Système, Écran**, bouton rouge « Réinitialiser l'écran ». Il efface le Wi-Fi, l'adresse, la clé, la langue et les réglages, puis l'écran redémarre comme au premier jour. **L'imprimante n'est pas touchée.**

![Réinitialiser](docs/fr/27-reinitialiser.png)

## En cas de problème

| Ce qui se passe | À vérifier |
|---|---|
| Mon Wi-Fi n'est pas dans la liste | L'écran ne voit que le 2,4 GHz |
| « Clé refusée par l'imprimante » | Recopier la clé, sans espace ; elle a pu être renouvelée |
| « Recherche de l'imprimante » sans fin | Adresse, port, imprimante allumée, même réseau |
| « Klipper est arrêté » | Imprimante allumée et câble USB branché, puis « Relancer la carte mère » |
| `Permission denied: /dev/ttyUSB0` | Refaire la commande `setfacl` : le droit se perd à chaque branchement |

## Utilisation prudente

- Les boutons agissent sur la vraie imprimante. Avant des origines ou une mesure : plateau vide, rien à portée de la tête.
- « Garder ce réglage », dans Affiner, enregistre la hauteur de buse et redémarre Klipper.
- L'arrêt d'urgence de l'écran passe par le Wi-Fi. Il ne remplace pas l'interrupteur de l'imprimante.

## Compiler et modifier

```bash
python3 -m venv ~/.local/share/platformio-venv
~/.local/share/platformio-venv/bin/pip install platformio
```

```bash
./installer.sh                       # compile et installe, en gardant les réglages
./installer.sh --neuf                # efface toute la mémoire de l'écran, puis installe
./installer.sh /dev/ttyUSB1          # autre port
```

La première compilation télécharge les outils nécessaires.

| Chemin | Rôle |
|---|---|
| `src/ui.cpp` | Les pages |
| `src/main.cpp` | Liaison Moonraker, Wi-Fi, veille |
| `src/etat.h` | Données échangées entre les deux |
| `src/langues.h` | Textes dans les cinq langues |
| `sim/textes.py` | Vérifie les traductions |
| `src/page.h` | Page web de réglage |
| `sim/faire.sh` | Dessine les pages sur le PC, sans l'écran |
| `controle.py` | Contrôle par USB : `etat`, `"page 3"`, `photo image.ppm` |
| `polices/creer.py` | Recrée les polices avec accents et icônes |

Le simulateur et les polices demandent ces outils en plus, et une première compilation déjà faite :

```bash
cd polices && npm ci && python3 -m venv venv && venv/bin/pip install fonttools brotli && cd ..
sim/faire.sh
```

Pour voir une autre langue dans le simulateur : `LANGUE=2 sim/construction/sim` (0 français, 1 anglais, 2 allemand, 3 espagnol, 4 italien).

## Revenir au logiciel d'origine

Remettre le logiciel d'origine efface tous les réglages de l'écran :

```bash
~/.local/share/esptool/bin/esptool --port /dev/ttyUSB0 --baud 921600 write-flash --erase-all 0 origine-FNK0115L.bin
```

## Secrets

Le Wi-Fi, l'adresse et la clé de l'imprimante restent dans la mémoire de l'écran, sans chiffrement. Ils ne sont pas dans ce dépôt.

Le Wi-Fi de l'écran et la page de réglage n'existent que pendant le réglage, avec un mot de passe et un code tirés au hasard. La page ne renvoie jamais la clé enregistrée. Elle est en HTTP simple : à utiliser sur un réseau de confiance.

## Composants utilisés

| Composant | Licence |
|---|---|
| [LVGL](https://lvgl.io) 8, ArduinoJson | MIT |
| WebSockets | LGPL 2.1 |
| [esp32-smartdisplay](https://github.com/rzeldent/esp32-smartdisplay) | GPL 3.0 (la copie utilisée se déclare MIT) |
| Fichier de carte, d'après [CYD-Klipper](https://github.com/suchmememanyskill/CYD-Klipper) | GPL 3.0 |
| Police Montserrat | OFL 1.1 |
| Icônes Material Design Icons | Apache 2.0 |

## Licence

Ce projet est distribué sous [licence GNU GPL 3.0](LICENSE). Chacun peut l'utiliser, le modifier et le partager, à condition de garder la même licence et de fournir le code source avec toute version diffusée. Il est fourni sans aucune garantie.

Chaque composant cité plus haut garde sa propre licence.
