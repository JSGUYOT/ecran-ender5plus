# Touch-Display für den Ender 5 Plus mit Klipper

[English](README.md) · [Français](README-FR.md) · **Deutsch** · [Español](README-ES.md) · [Italiano](README-IT.md)

Ein kleines, eigenständiges Touch-Display zur Steuerung eines Creality Ender 5 Plus mit Klipper. Es spricht über WLAN und Moonraker mit dem Drucker und wird eingerichtet, ohne den Code anzufassen.

![Startanimation](docs/de/allumage.gif)

![Start](docs/de/01-accueil.png)

Oberfläche auf **Französisch, Englisch, Deutsch, Spanisch und Italienisch**. Die Bilder auf dieser Seite stammen aus dem Simulator und zeigen Beispielwerte.

## Inhalt

1. [Hardware](#hardware)
2. [Image auf dem Display installieren](#image-auf-dem-display-installieren)
3. [Erster Start](#erster-start)
4. [API-Schlüssel finden](#api-schlüssel-finden)
5. [Alle Seiten](#alle-seiten)
6. [Sprache ändern](#sprache-ändern)
7. [Display zurücksetzen](#display-zurücksetzen)
8. [Bei Problemen](#bei-problemen)
9. [Sichere Verwendung](#sichere-verwendung)
10. [Kompilieren und ändern](#kompilieren-und-ändern)
11. [Zurück zur Original-Software](#zurück-zur-original-software)
12. [Geheime Daten](#geheime-daten)
13. [Verwendete Komponenten](#verwendete-komponenten)
14. [Lizenz](#lizenz)

## Hardware

| Teil | Modell |
|---|---|
| Display | Freenove **FNK0115L**, 4,3 Zoll IPS, 800 × 480, kapazitiver Touch |
| Prozessor | ESP32-S3, 16 MB Flash-Speicher, mit PSRAM |
| Verwendete Board-Definition | `esp32-8048S043C` (Sunton), mit gleicher Pinbelegung |
| Drucker | Creality Ender 5 Plus mit Klipper, Moonraker und BLTouch |
| Stromversorgung | USB 5 V |

**Das Display nicht über den Anschluss des Original-Displays des Druckers versorgen.**

Nur das FNK0115L wurde getestet. Für einen anderen Klipper-Drucker müssen die Verfahrgrenzen (350 × 350 × 400 mm) und die Voreinstellungen in `src/ui.cpp` angepasst werden.

### Wo kaufen

Preis: **rund 40 Euro** Ende Dezember 2026.

- [Amazon.de, Freenove 4,3 Zoll IPS 800 × 480 kapazitiver Touch](https://www.amazon.de/dp/B0H93T6TZD)
- [Offizieller Freenove-Shop](https://store.freenove.com/products/fnk0115): die Version **4,3 Zoll IPS (FNK0115L)** wählen

*Preis und Links vom 31. Dezember 2026. Sie können sich ändern oder später nicht mehr funktionieren: Dann nach „Freenove FNK0115L“ suchen. Vor dem Kauf die Modellnummer prüfen, denn es gibt sehr ähnliche Modelle (TN, 480 × 272, 5 Zoll), die nicht getestet wurden. Der Autor verdient nichts an diesen Links.*

## Image auf dem Display installieren

Die Befehle sind für Linux. Das Display wird per USB mit dem Computer verbunden.

### 1. Flash-Werkzeug installieren

```bash
python3 -m venv ~/.local/share/esptool
~/.local/share/esptool/bin/pip install esptool
```

### 2. Original-Software sichern

Das Display per USB anschließen, dann den Zugriff auf den Port erlauben (nach jedem Einstecken zu wiederholen):

```bash
sudo setfacl -m u:$USER:rw /dev/ttyUSB0
~/.local/share/esptool/bin/esptool --port /dev/ttyUSB0 --baud 921600 read-flash 0 0x1000000 original-FNK0115L.bin
```

Diese Datei sicher aufbewahren. Nicht veröffentlichen, wenn sie nach dem Einrichten des WLANs ausgelesen wurde: Sie würde das Passwort enthalten.

### 3. Image schreiben

`ecran-ender5plus.bin` im Bereich **Releases** des Repositorys herunterladen, dann:

```bash
~/.local/share/esptool/bin/esptool --port /dev/ttyUSB0 --baud 921600 write-flash 0 ecran-ender5plus.bin
```

Das Display startet von selbst neu. Dieses vollständige Image **setzt auch die Einstellungen zurück**. Um beim Aktualisieren die Einstellungen zu behalten, `./installer.sh` verwenden (siehe [Kompilieren und ändern](#kompilieren-und-ändern)).

## Erster Start

### 1. Sprache wählen

![Sprachauswahl](docs/de/26-langue.png)

### 2. Display mit dem WLAN verbinden

Das Display erstellt ein eigenes WLAN, „Ecran-Ender“, und zeigt an, wie man ihm beitritt. Es braucht ein Netz mit **2,4 GHz**.

![Mit dem WLAN verbinden](docs/de/18-wifi.png)

**Mit Handy oder Computer**

1. Den QR-Code scannen oder „Ecran-Ender“ mit dem angezeigten Passwort beitreten.
2. Eine Seite öffnet sich. Falls nicht, `http://192.168.4.1` aufrufen.
3. Das eigene WLAN wählen, Adresse, Port und Schlüssel des Druckers eingeben, dann „Speichern und verbinden“.

![Webseite zum Einrichten](docs/de/web-wifi.png)

**Oder direkt am Display**: das eigene Netz in der Liste antippen, dann das Passwort eingeben.

![Tastatur](docs/de/19-clavier.png)

### 3. Drucker verbinden

Wurde der Drucker im vorigen Schritt nicht eingerichtet, zeigt das Display seine eigene Adresse und einen sechsstelligen Code:

| **Am Display** | **Adresse von Hand eingeben** |
|---|---|
| ![Am Display](docs/de/20-relier.png) | ![Adresse von Hand eingeben](docs/de/21-adresse.png) |

Von einem Gerät im selben WLAN diese Adresse öffnen oder den QR-Code scannen, der den Code schon enthält:

![Webseite, Drucker einrichten](docs/de/web-imprimante.png)

| Feld | Was eintragen |
|---|---|
| Adresse | Die Adresse des Druckers, unter der sich Fluidd oder Mainsail öffnet. Beispiel: `192.168.1.20` |
| Port | `80` über Fluidd oder Mainsail, `7125` für Moonraker direkt |
| API-Schlüssel | Siehe unten. Leer lassen, wenn der Drucker keinen verlangt |

Wenn alles stimmt, bestätigt es das Display:

![Drucker verbunden](docs/de/22-reliee.png)

Alles lässt sich später unter **System, Netzwerk** ändern.

## API-Schlüssel finden

**In Fluidd**

1. Fluidd im Browser öffnen.
2. Zu den **Einstellungen** gehen, dem Zahnrad im Menü.
3. Bis zum Bereich **Authentifizierung** scrollen.
4. Auf **API-Schlüssel** drücken: Der Schlüssel erscheint und lässt sich kopieren.

In diesem Fenster nicht auf „Aktualisieren“ drücken: Das erzeugt einen neuen Schlüssel, und der alte funktioniert nirgends mehr.

**Ohne Fluidd**, auf dem Rechner, auf dem Moonraker läuft (Pfad einer üblichen Installation):

```bash
~/moonraker/scripts/fetch-apikey.sh
```

Der Schlüssel ist lang: Über die Webseite einfügen erspart das Tippen am Display. Er gibt volle Kontrolle über den Drucker, also nicht veröffentlichen und nicht auf Fotos zeigen.

## Alle Seiten

### Start

Im Leerlauf: Temperaturen, Position, Vorheizen, Referenzfahrt, Bettvermessung und Abkühlen. Ein Tipp auf Düse, Bett oder Lüfter öffnet ein Ziffernfeld für den genauen Wert.

| **Im Leerlauf** | **Ziffernfeld** |
|---|---|
| ![Im Leerlauf](docs/de/01-accueil.png) | ![Ziffernfeld](docs/de/14-pave.png) |

Während eines Drucks zeigt die Startseite Fortschritt, Restzeit, Endzeit, Schicht, Tempo und Höhe.

| **Druck läuft** | **Pausiert** |
|---|---|
| ![Druck läuft](docs/de/02-impression.png) | ![Pausiert](docs/de/15-pause.png) |
| **Fertig** | **Bestätigung vor einer Aktion** |
| ![Fertig](docs/de/16-terminee.png) | ![Bestätigung vor einer Aktion](docs/de/13-confirmation.png) |

### Heizen

Düse und Bett in 5°-Schritten, Kurve der letzten 10 Minuten und Voreinstellungen für PLA (205/60), PETG (235/75) und TPU (220/50).

![Heizen](docs/de/03-chauffe.png)

### Achsen

Bewegungen in Schritten von 0,1 bis 50 mm (in der Höhe höchstens 10 mm), Referenzfahrt, Filament vor oder zurück, Motoren aus.

![Achsen](docs/de/04-bouger.png)

### Dateien

Die 60 neuesten Dateien. Ein Tipp zeigt Dauer, Gewicht und Temperaturen, danach lässt sich die Datei drucken oder löschen.

| **Liste** | **Details einer Datei** |
|---|---|
| ![Liste](docs/de/05-fichiers.png) | ![Details einer Datei](docs/de/06-fiche.png) |

### Bett

Messung warm oder kalt, farbige Karte der Abweichungen, Sensortest.

| **Gemessene Karte** | **Vor der ersten Messung** |
|---|---|
| ![Gemessene Karte](docs/de/07-plateau.png) | ![Vor der ersten Messung](docs/de/07-plateau-vide.png) |

### Tuning

Tempo, Fluss, Lüfter und Düsenhöhe, auch während des Drucks. „Wert behalten“ speichert die Höhe im Drucker, nur im Leerlauf.

![Tuning](docs/de/08-affiner.png)

### System

| **Display: Helligkeit, Ruhezustand, Farbe, Sprache** | **Makros des Druckers** |
|---|---|
| ![Display: Helligkeit, Ruhezustand, Farbe, Sprache](docs/de/09-systeme.png) | ![Makros des Druckers](docs/de/12-macros.png) |
| **G-Code-Konsole** | **Netzwerk und Updates** |
| ![G-Code-Konsole](docs/de/10-console.png) | ![Netzwerk und Updates](docs/de/11-reseau.png) |

„Mainboard neu starten“ startet die Platine des **Druckers** neu, nicht das Display.

### Not-Aus und Warnungen

Die rote Taste im Menü schaltet nach Bestätigung alles ab. Wenn der Drucker stoppt oder den Schlüssel ablehnt, erklärt es das Display und schlägt vor, was zu tun ist.

| **Drucker gestoppt** | **Schlüssel abgelehnt** |
|---|---|
| ![Drucker gestoppt](docs/de/17-arret.png) | ![Schlüssel abgelehnt](docs/de/23-refus.png) |

## Sprache ändern

Unter **System, Display** mit der Taste „Sprache“ oder oben auf der WLAN-Seite. Die Webseite folgt der Sprache des Displays. Die technischen Meldungen von Klipper bleiben auf Englisch.

| **English** | **Français** |
|---|---|
| ![English](docs/en/01-accueil.png) | ![Français](docs/fr/01-accueil.png) |
| **Español** | **Italiano** |
| ![Español](docs/es/01-accueil.png) | ![Italiano](docs/it/01-accueil.png) |

## Display zurücksetzen

Unter **System, Display** mit der roten Taste „Display zurücksetzen“. Sie löscht WLAN, Adresse, Schlüssel, Sprache und Einstellungen, dann startet das Display wie am ersten Tag. **Der Drucker bleibt unberührt.**

![Zurücksetzen](docs/de/27-reinitialiser.png)

## Bei Problemen

| Was passiert | Was prüfen |
|---|---|
| Mein WLAN steht nicht in der Liste | Das Display sieht nur 2,4 GHz |
| „Schlüssel vom Drucker abgelehnt“ | Den Schlüssel neu kopieren, ohne Leerzeichen; er wurde vielleicht erneuert |
| „Drucker wird gesucht“ ohne Ende | Adresse, Port, Drucker eingeschaltet, gleiches Netz |
| „Klipper ist gestoppt“ | Drucker an und USB-Kabel eingesteckt, dann „Mainboard neu starten“ |
| `Permission denied: /dev/ttyUSB0` | Den Befehl `setfacl` wiederholen: Das Recht geht bei jedem Einstecken verloren |

## Sichere Verwendung

- Die Tasten wirken auf den echten Drucker. Vor Referenzfahrt oder Messung: Bett leer, nichts in Reichweite des Druckkopfs.
- „Wert behalten“ unter Tuning speichert die Düsenhöhe und startet Klipper neu.
- Der Not-Aus des Displays läuft über WLAN. Er ersetzt nicht den Netzschalter des Druckers.

## Kompilieren und ändern

```bash
python3 -m venv ~/.local/share/platformio-venv
~/.local/share/platformio-venv/bin/pip install platformio
```

```bash
./installer.sh                       # kompiliert und installiert, Einstellungen bleiben
./installer.sh --neuf                # löscht den ganzen Speicher des Displays, installiert dann
./installer.sh /dev/ttyUSB1          # anderer Port
```

Beim ersten Kompilieren werden die nötigen Werkzeuge heruntergeladen. Die Kommentare im Code sind auf Französisch.

| Pfad | Aufgabe |
|---|---|
| `src/ui.cpp` | Die Seiten |
| `src/main.cpp` | Verbindung zu Moonraker, WLAN, Ruhezustand |
| `src/etat.h` | Daten, die beide austauschen |
| `src/langues.h` | Texte in den fünf Sprachen |
| `sim/textes.py` | Prüft die Übersetzungen |
| `src/page.h` | Webseite zum Einrichten |
| `sim/faire.sh` | Zeichnet die Seiten am PC, ohne das Display |
| `controle.py` | Steuerung über USB: `etat`, `"page 3"`, `photo image.ppm` |
| `polices/creer.py` | Erstellt die Schriften mit Akzenten und Symbolen neu |

Simulator und Schriften brauchen zusätzlich diese Werkzeuge und einen bereits erfolgten ersten Kompiliervorgang:

```bash
cd polices && npm ci && python3 -m venv venv && venv/bin/pip install fonttools brotli && cd ..
sim/faire.sh
```

Eine andere Sprache im Simulator ansehen: `LANGUE=2 sim/construction/sim` (0 Französisch, 1 Englisch, 2 Deutsch, 3 Spanisch, 4 Italienisch).

## Zurück zur Original-Software

Das Wiederherstellen der Original-Software löscht alle Einstellungen des Displays:

```bash
~/.local/share/esptool/bin/esptool --port /dev/ttyUSB0 --baud 921600 write-flash --erase-all 0 original-FNK0115L.bin
```

## Geheime Daten

WLAN, Adresse und Schlüssel des Druckers bleiben unverschlüsselt im Speicher des Displays. Sie sind nicht in diesem Repository.

Das WLAN des Displays und die Einrichtungsseite gibt es nur während der Einrichtung, mit zufällig erzeugtem Passwort und Code. Die Seite gibt den gespeicherten Schlüssel nie zurück. Sie nutzt einfaches HTTP: nur in einem vertrauenswürdigen Netz verwenden.

## Verwendete Komponenten

| Komponente | Lizenz |
|---|---|
| [LVGL](https://lvgl.io) 8, ArduinoJson | MIT |
| WebSockets | LGPL 2.1 |
| [esp32-smartdisplay](https://github.com/rzeldent/esp32-smartdisplay) | GPL 3.0 (die verwendete Kopie gibt MIT an) |
| Board-Datei, nach [CYD-Klipper](https://github.com/suchmememanyskill/CYD-Klipper) | GPL 3.0 |
| Schriftart Montserrat | OFL 1.1 |
| Material Design Icons | Apache 2.0 |

## Lizenz

Dieses Projekt steht unter der [Lizenz GNU GPL 3.0](LICENSE). Jeder darf es nutzen, ändern und weitergeben, sofern die gleiche Lizenz beibehalten und zu jeder verbreiteten Version der Quellcode mitgeliefert wird. Es wird ohne jede Garantie bereitgestellt.

Jede oben genannte Komponente behält ihre eigene Lizenz.
