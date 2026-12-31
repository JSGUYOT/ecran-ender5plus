# Touchscreen for the Ender 5 Plus running Klipper

**English** · [Français](README-FR.md) · [Deutsch](README-DE.md) · [Español](README-ES.md) · [Italiano](README-IT.md)

A small standalone touchscreen to control a Creality Ender 5 Plus running Klipper. It talks to the printer over Wi-Fi, through Moonraker, and is set up without touching the code.

![Start-up animation](docs/en/allumage.gif)

![Home](docs/en/01-accueil.png)

Interface in **French, English, German, Spanish and Italian**. The pictures on this page come from the simulator, with sample values.

## Contents

1. [Hardware](#hardware)
2. [Install the image on the screen](#install-the-image-on-the-screen)
3. [First start](#first-start)
4. [Find the API key](#find-the-api-key)
5. [All the pages](#all-the-pages)
6. [Change the language](#change-the-language)
7. [Reset the screen](#reset-the-screen)
8. [Troubleshooting](#troubleshooting)
9. [Safe use](#safe-use)
10. [Build and modify](#build-and-modify)
11. [Go back to the original software](#go-back-to-the-original-software)
12. [Secrets](#secrets)
13. [Components used](#components-used)
14. [Licence](#licence)

## Hardware

| Item | Model |
|---|---|
| Screen | Freenove **FNK0115L**, 4.3-inch IPS, 800 × 480, capacitive touch |
| Processor | ESP32-S3, 16 MB of flash memory, with PSRAM |
| Board definition used | `esp32-8048S043C` (Sunton), with identical pins |
| Printer | Creality Ender 5 Plus running Klipper, with Moonraker and a BLTouch |
| Power | USB 5 V |

**Do not power the screen from the connector of the printer's original screen.**

Only the FNK0115L has been tested. For another Klipper printer, adapt the travel limits (350 × 350 × 400 mm) and the presets in `src/ui.cpp`.

### Where to buy it

Price: **around 40 euros** at the end of December 2026.

- [Amazon.com, Freenove 4.3-inch IPS 800 × 480 capacitive touch](https://www.amazon.com/dp/B0H93T6TZD)
- [Official Freenove store](https://store.freenove.com/products/fnk0115): choose the **4.3-inch IPS version (FNK0115L)**

*Price and links checked on 31 December 2026. They may change or stop working later: in that case, search for "Freenove FNK0115L". Check the reference before buying, because very similar models exist (TN, 480 × 272, 5-inch) and have not been tested. The author earns nothing from these links.*

## Install the image on the screen

These commands are for Linux. The screen connects to the computer over USB.

### 1. Install the flashing tool

```bash
python3 -m venv ~/.local/share/esptool
~/.local/share/esptool/bin/pip install esptool
```

### 2. Back up the original software

Plug the screen in over USB, then allow access to the port (to be repeated each time you plug it in):

```bash
sudo setfacl -m u:$USER:rw /dev/ttyUSB0
~/.local/share/esptool/bin/esptool --port /dev/ttyUSB0 --baud 921600 read-flash 0 0x1000000 original-FNK0115L.bin
```

Keep this file somewhere safe. Do not publish it if it was read after setting up the Wi-Fi: it would contain the password.

### 3. Write the image

Download `ecran-ender5plus.bin` from the **Releases** section of the repository, then:

```bash
~/.local/share/esptool/bin/esptool --port /dev/ttyUSB0 --baud 921600 write-flash 0 ecran-ender5plus.bin
```

The screen restarts by itself. This full image **also resets the settings**. To update while keeping your settings, use `./installer.sh` (see [Build and modify](#build-and-modify)).

## First start

### 1. Choose the language

![Language selection](docs/en/26-langue.png)

### 2. Connect the screen to Wi-Fi

The screen creates its own Wi-Fi network, "Ecran-Ender", and shows how to join it. It needs a **2.4 GHz** network.

![Connect to Wi-Fi](docs/en/18-wifi.png)

**With a phone or a computer**

1. Scan the QR code, or join "Ecran-Ender" with the password shown.
2. A page opens. If not, go to `http://192.168.4.1`.
3. Choose your Wi-Fi, enter the printer's address, port and key, then "Save and connect".

![Setup web page](docs/en/web-wifi.png)

**Or directly on the screen**: tap your network in the list, then type the password.

![Keyboard](docs/en/19-clavier.png)

### 3. Connect the printer

If the printer was not set up in the previous step, the screen shows its own address and a six-digit code:

| **On the screen** | **Typing the address by hand** |
|---|---|
| ![On the screen](docs/en/20-relier.png) | ![Typing the address by hand](docs/en/21-adresse.png) |

From a device on the same Wi-Fi, open that address, or scan the QR code, which already includes the code:

![Web page, printer setup](docs/en/web-imprimante.png)

| Field | What to enter |
|---|---|
| Address | The printer's address, the one that opens Fluidd or Mainsail. Example: `192.168.1.20` |
| Port | `80` through Fluidd or Mainsail, `7125` for Moonraker directly |
| API key | See below. Leave empty if the printer does not ask for one |

When everything is right, the screen confirms it:

![Printer connected](docs/en/22-reliee.png)

Everything can be changed later in **System, Network**.

## Find the API key

**In Fluidd**

1. Open Fluidd in a browser.
2. Go to **Settings**, the cog in the menu.
3. Scroll down to the **Authentication** section.
4. Press the **Api Key** button: the key appears, with a way to copy it.

Do not press "Refresh" in that window: it creates a new key, and the old one stops working everywhere.

**Without Fluidd**, on the machine running Moonraker (path of a usual installation):

```bash
~/moonraker/scripts/fetch-apikey.sh
```

The key is long: pasting it from the web page saves typing it on the screen. It gives full control of the printer, so do not publish it or leave it in a photo.

## All the pages

### Home

When idle: temperatures, position, preheating, homing, bed measurement and cooling down. Tapping the nozzle, the bed or the fan opens a keypad to enter the exact value.

| **Idle** | **Keypad** |
|---|---|
| ![Idle](docs/en/01-accueil.png) | ![Keypad](docs/en/14-pave.png) |

During a print, the home page becomes a dashboard: progress, time left, end time, layer, speed and height.

| **Printing** | **Paused** |
|---|---|
| ![Printing](docs/en/02-impression.png) | ![Paused](docs/en/15-pause.png) |
| **Finished** | **Confirmation before an action** |
| ![Finished](docs/en/16-terminee.png) | ![Confirmation before an action](docs/en/13-confirmation.png) |

### Heat

Nozzle and bed in 5° steps, a graph of the last 10 minutes, and presets for PLA (205/60), PETG (235/75) and TPU (220/50).

![Heat](docs/en/03-chauffe.png)

### Move

Moves in steps of 0.1 to 50 mm (10 mm at most for height), homing, filament to push or retract, motors to release.

![Move](docs/en/04-bouger.png)

### Files

The 60 most recent files. Tapping one shows its duration, weight and temperatures, then lets you print or delete it.

| **List** | **File details** |
|---|---|
| ![List](docs/en/05-fichiers.png) | ![File details](docs/en/06-fiche.png) |

### Bed

Heated or cold measurement, colour map of the deviations, probe test.

| **Measured map** | **Before the first measurement** |
|---|---|
| ![Measured map](docs/en/07-plateau.png) | ![Before the first measurement](docs/en/07-plateau-vide.png) |

### Tune

Speed, flow, fan and nozzle height, even while printing. "Keep this setting" saves the height in the printer, only when idle.

![Tune](docs/en/08-affiner.png)

### System

| **Screen: brightness, sleep, colour, language** | **Printer macros** |
|---|---|
| ![Screen: brightness, sleep, colour, language](docs/en/09-systeme.png) | ![Printer macros](docs/en/12-macros.png) |
| **G-code console** | **Network and updates** |
| ![G-code console](docs/en/10-console.png) | ![Network and updates](docs/en/11-reseau.png) |

"Restart mainboard" restarts the board of the **printer**, not the screen.

### Emergency stop and alerts

The red button in the menu cuts everything, after confirmation. If the printer stops or refuses the key, the screen explains it and suggests what to do.

| **Printer stopped** | **Key refused** |
|---|---|
| ![Printer stopped](docs/en/17-arret.png) | ![Key refused](docs/en/23-refus.png) |

## Change the language

In **System, Screen**, "Language" button, or at the top of the Wi-Fi page. The web page follows the screen's language. Klipper's technical messages stay in English.

| **Français** | **Deutsch** |
|---|---|
| ![Français](docs/fr/01-accueil.png) | ![Deutsch](docs/de/01-accueil.png) |
| **Español** | **Italiano** |
| ![Español](docs/es/01-accueil.png) | ![Italiano](docs/it/01-accueil.png) |

## Reset the screen

In **System, Screen**, red "Reset the screen" button. It erases the Wi-Fi, address, key, language and settings, then the screen restarts as on day one. **The printer is not affected.**

![Reset](docs/en/27-reinitialiser.png)

## Troubleshooting

| What happens | What to check |
|---|---|
| My Wi-Fi is not in the list | The screen only sees 2.4 GHz |
| "Key refused by the printer" | Copy the key again, without spaces; it may have been renewed |
| "Looking for the printer" forever | Address, port, printer switched on, same network |
| "Klipper is stopped" | Printer on and USB cable plugged in, then "Restart mainboard" |
| `Permission denied: /dev/ttyUSB0` | Run the `setfacl` command again: the permission is lost each time the screen is plugged in |

## Safe use

- The buttons act on the real printer. Before homing or measuring: empty bed, nothing within reach of the head.
- "Keep this setting", in Tune, saves the nozzle height and restarts Klipper.
- The screen's emergency stop goes over Wi-Fi. It does not replace the printer's power switch.

## Build and modify

```bash
python3 -m venv ~/.local/share/platformio-venv
~/.local/share/platformio-venv/bin/pip install platformio
```

```bash
./installer.sh                       # builds and installs, keeping the settings
./installer.sh --neuf                # erases the screen's whole memory, then installs
./installer.sh /dev/ttyUSB1          # another port
```

The first build downloads the tools it needs. The comments in the code are in French.

| Path | Role |
|---|---|
| `src/ui.cpp` | The pages |
| `src/main.cpp` | Moonraker connection, Wi-Fi, sleep |
| `src/etat.h` | Data shared between the two |
| `src/langues.h` | Texts in the five languages |
| `sim/textes.py` | Checks the translations |
| `src/page.h` | Setup web page |
| `sim/faire.sh` | Draws the pages on the PC, without the screen |
| `controle.py` | Control over USB: `etat`, `"page 3"`, `photo image.ppm` |
| `polices/creer.py` | Rebuilds the fonts with accents and icons |

The simulator and the fonts need these extra tools, and a first build already done:

```bash
cd polices && npm ci && python3 -m venv venv && venv/bin/pip install fonttools brotli && cd ..
sim/faire.sh
```

To see another language in the simulator: `LANGUE=2 sim/construction/sim` (0 French, 1 English, 2 German, 3 Spanish, 4 Italian).

## Go back to the original software

Restoring the original software erases all the screen's settings:

```bash
~/.local/share/esptool/bin/esptool --port /dev/ttyUSB0 --baud 921600 write-flash --erase-all 0 original-FNK0115L.bin
```

## Secrets

The Wi-Fi, the printer's address and its key stay in the screen's memory, unencrypted. They are not in this repository.

The screen's Wi-Fi and the setup page only exist during setup, with a randomly drawn password and code. The page never sends back the saved key. It uses plain HTTP: use it on a trusted network.

## Components used

| Component | Licence |
|---|---|
| [LVGL](https://lvgl.io) 8, ArduinoJson | MIT |
| WebSockets | LGPL 2.1 |
| [esp32-smartdisplay](https://github.com/rzeldent/esp32-smartdisplay) | GPL 3.0 (the copy used declares itself MIT) |
| Board file, based on [CYD-Klipper](https://github.com/suchmememanyskill/CYD-Klipper) | GPL 3.0 |
| Montserrat font | OFL 1.1 |
| Material Design Icons | Apache 2.0 |

## Licence

This project is distributed under the [GNU GPL 3.0 licence](LICENSE). Anyone may use, modify and share it, provided they keep the same licence and supply the source code with any version they distribute. It comes with no warranty.

Each component listed above keeps its own licence.
