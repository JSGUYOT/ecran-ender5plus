# Schermo touch per Ender 5 Plus con Klipper

[English](README.md) · [Français](README-FR.md) · [Deutsch](README-DE.md) · [Español](README-ES.md) · **Italiano**

Un piccolo schermo touch autonomo per comandare una Creality Ender 5 Plus con Klipper. Parla con la stampante via Wi-Fi, attraverso Moonraker, e si configura senza toccare il codice.

![Animazione di avvio](docs/it/allumage.gif)

![Home](docs/it/01-accueil.png)

Interfaccia in **francese, inglese, tedesco, spagnolo e italiano**. Le immagini di questa pagina vengono dal simulatore, con valori di esempio.

## Indice

1. [Materiale](#materiale)
2. [Installare l'immagine sullo schermo](#installare-limmagine-sullo-schermo)
3. [Primo avvio](#primo-avvio)
4. [Trovare la chiave API](#trovare-la-chiave-api)
5. [Tutte le pagine](#tutte-le-pagine)
6. [Cambiare lingua](#cambiare-lingua)
7. [Ripristinare lo schermo](#ripristinare-lo-schermo)
8. [In caso di problemi](#in-caso-di-problemi)
9. [Uso prudente](#uso-prudente)
10. [Compilare e modificare](#compilare-e-modificare)
11. [Tornare al software originale](#tornare-al-software-originale)
12. [Dati segreti](#dati-segreti)
13. [Componenti usati](#componenti-usati)
14. [Licenza](#licenza)

## Materiale

| Elemento | Modello |
|---|---|
| Schermo | Freenove **FNK0115L**, 4,3 pollici IPS, 800 × 480, touch capacitivo |
| Processore | ESP32-S3, 16 MB di memoria flash, con PSRAM |
| Definizione della scheda usata | `esp32-8048S043C` (Sunton), con pin identici |
| Stampante | Creality Ender 5 Plus con Klipper, Moonraker e un BLTouch |
| Alimentazione | USB 5 V |

**Non alimentare lo schermo dal connettore dello schermo originale della stampante.**

È stato provato solo il FNK0115L. Per un'altra stampante con Klipper bisogna adattare i limiti di movimento (350 × 350 × 400 mm) e le preimpostazioni in `src/ui.cpp`.

### Dove comprarlo

Prezzo: **circa 40 euro** a fine dicembre 2026.

- [Amazon.fr, Freenove 4,3 pollici IPS 800 × 480 touch capacitivo](https://www.amazon.fr/dp/B0H93T6TZD)
- [Negozio ufficiale Freenove](https://store.freenove.com/products/fnk0115): scegliere la versione **4,3 pollici IPS (FNK0115L)**

*Prezzo e link verificati il 31 dicembre 2026. Possono cambiare o non funzionare più in seguito: in quel caso cercare «Freenove FNK0115L», anche sull'Amazon del proprio paese. Controllare il codice prima di comprare, perché esistono modelli molto simili (TN, 480 × 272, 5 pollici) che non sono stati provati. L'autore non guadagna nulla da questi link.*

## Installare l'immagine sullo schermo

I comandi sono per Linux. Lo schermo si collega al computer via USB.

### 1. Installare lo strumento di scrittura

```bash
python3 -m venv ~/.local/share/esptool
~/.local/share/esptool/bin/pip install esptool
```

### 2. Salvare il software originale

Collegare lo schermo via USB, poi dare l'accesso alla porta (da ripetere a ogni collegamento):

```bash
sudo setfacl -m u:$USER:rw /dev/ttyUSB0
~/.local/share/esptool/bin/esptool --port /dev/ttyUSB0 --baud 921600 read-flash 0 0x1000000 originale-FNK0115L.bin
```

Conservare questo file in un posto sicuro. Non pubblicarlo se è stato letto dopo la configurazione del Wi-Fi: conterrebbe la password.

### 3. Scrivere l'immagine

Scaricare `ecran-ender5plus.bin` dalla sezione **Releases** del repository, poi:

```bash
~/.local/share/esptool/bin/esptool --port /dev/ttyUSB0 --baud 921600 write-flash 0 ecran-ender5plus.bin
```

Lo schermo si riavvia da solo. Questa immagine completa **azzera anche le impostazioni**. Per aggiornare mantenendo le impostazioni, usare `./installer.sh` (vedi [Compilare e modificare](#compilare-e-modificare)).

## Primo avvio

### 1. Scegliere la lingua

![Scelta della lingua](docs/it/26-langue.png)

### 2. Collegare lo schermo al Wi-Fi

Lo schermo crea il proprio Wi-Fi, «Ecran-Ender», e mostra come entrarci. Serve una rete a **2,4 GHz**.

![Collegare al Wi-Fi](docs/it/18-wifi.png)

**Con un telefono o un computer**

1. Scansionare il codice QR, oppure entrare in «Ecran-Ender» con la password mostrata.
2. Si apre una pagina. Se no, andare su `http://192.168.4.1`.
3. Scegliere il proprio Wi-Fi, inserire indirizzo, porta e chiave della stampante, poi «Salva e collega».

![Pagina web di configurazione](docs/it/web-wifi.png)

**Oppure direttamente sullo schermo**: toccare la propria rete nell'elenco, poi digitare la password.

![Tastiera](docs/it/19-clavier.png)

### 3. Collegare la stampante

Se la stampante non è stata configurata nel passo precedente, lo schermo mostra il proprio indirizzo e un codice di sei cifre:

| **Sullo schermo** | **Inserire l'indirizzo a mano** |
|---|---|
| ![Sullo schermo](docs/it/20-relier.png) | ![Inserire l'indirizzo a mano](docs/it/21-adresse.png) |

Da un dispositivo sullo stesso Wi-Fi, aprire quell'indirizzo o scansionare il codice QR, che contiene già il codice:

![Pagina web, configurazione della stampante](docs/it/web-imprimante.png)

| Campo | Cosa inserire |
|---|---|
| Indirizzo | L'indirizzo della stampante, quello che apre Fluidd o Mainsail. Esempio: `192.168.1.20` |
| Porta | `80` tramite Fluidd o Mainsail, `7125` per Moonraker diretto |
| Chiave API | Vedi sotto. Da lasciare vuota se la stampante non la richiede |

Quando tutto è a posto, lo schermo lo conferma:

![Stampante collegata](docs/it/22-reliee.png)

Tutto si può cambiare in seguito in **Sistema, Rete**.

## Trovare la chiave API

**In Fluidd**

1. Aprire Fluidd in un browser.
2. Andare in **Impostazioni**, l'ingranaggio del menu.
3. Scendere fino alla sezione **Autenticazione**.
4. Premere il pulsante **Chiave API**: la chiave appare, con la possibilità di copiarla.

Non premere «ricarica» in quella finestra: crea una nuova chiave e quella vecchia smette di funzionare ovunque.

**Senza Fluidd**, sulla macchina che esegue Moonraker (percorso di un'installazione abituale):

```bash
~/moonraker/scripts/fetch-apikey.sh
```

La chiave è lunga: incollarla dalla pagina web evita di digitarla sullo schermo. Dà il controllo completo della stampante, quindi non pubblicarla e non lasciarla in una foto.

## Tutte le pagine

### Home

A riposo: temperature, posizione, preriscaldamento, origini, misura del piatto e raffreddamento. Toccando ugello, piatto o ventola si apre un tastierino per dare il valore esatto.

| **A riposo** | **Tastierino** |
|---|---|
| ![A riposo](docs/it/01-accueil.png) | ![Tastierino](docs/it/14-pave.png) |

Durante una stampa, la home diventa un cruscotto: avanzamento, tempo rimanente, ora di fine, strato, velocità e altezza.

| **Stampa in corso** | **In pausa** |
|---|---|
| ![Stampa in corso](docs/it/02-impression.png) | ![In pausa](docs/it/15-pause.png) |
| **Finita** | **Conferma prima di un'azione** |
| ![Finita](docs/it/16-terminee.png) | ![Conferma prima di un'azione](docs/it/13-confirmation.png) |

### Calore

Ugello e piatto a passi di 5°, grafico degli ultimi 10 minuti e preimpostazioni PLA (205/60), PETG (235/75) e TPU (220/50).

![Calore](docs/it/03-chauffe.png)

### Muovi

Movimenti a passi da 0,1 a 50 mm (al massimo 10 mm in altezza), origini, filamento da spingere o ritirare, motori da liberare.

![Muovi](docs/it/04-bouger.png)

### File

I 60 file più recenti. Toccandone uno si vedono durata, peso e temperature, poi lo si può stampare o eliminare.

| **Elenco** | **Scheda di un file** |
|---|---|
| ![Elenco](docs/it/05-fichiers.png) | ![Scheda di un file](docs/it/06-fiche.png) |

### Piatto

Misura a caldo o a freddo, mappa a colori degli scarti, prova del sensore.

| **Mappa misurata** | **Prima della prima misura** |
|---|---|
| ![Mappa misurata](docs/it/07-plateau.png) | ![Prima della prima misura](docs/it/07-plateau-vide.png) |

### Regola

Velocità, flusso, ventola e altezza dell'ugello, anche durante la stampa. «Salva regolazione» salva l'altezza nella stampante, solo a riposo.

![Regola](docs/it/08-affiner.png)

### Sistema

| **Schermo: luminosità, standby, colore, lingua** | **Macro della stampante** |
|---|---|
| ![Schermo: luminosità, standby, colore, lingua](docs/it/09-systeme.png) | ![Macro della stampante](docs/it/12-macros.png) |
| **Console G-code** | **Rete e aggiornamenti** |
| ![Console G-code](docs/it/10-console.png) | ![Rete e aggiornamenti](docs/it/11-reseau.png) |

«Riavvia scheda madre» riavvia la scheda della **stampante**, non lo schermo.

### Arresto d'emergenza e avvisi

Il pulsante rosso del menu ferma tutto, dopo conferma. Se la stampante si ferma o rifiuta la chiave, lo schermo lo spiega e propone cosa fare.

| **Stampante ferma** | **Chiave rifiutata** |
|---|---|
| ![Stampante ferma](docs/it/17-arret.png) | ![Chiave rifiutata](docs/it/23-refus.png) |

## Cambiare lingua

In **Sistema, Schermo**, pulsante «Lingua», oppure in alto nella pagina del Wi-Fi. La pagina web segue la lingua dello schermo. I messaggi tecnici di Klipper restano in inglese.

| **English** | **Français** |
|---|---|
| ![English](docs/en/01-accueil.png) | ![Français](docs/fr/01-accueil.png) |
| **Deutsch** | **Español** |
| ![Deutsch](docs/de/01-accueil.png) | ![Español](docs/es/01-accueil.png) |

## Ripristinare lo schermo

In **Sistema, Schermo**, pulsante rosso «Ripristina lo schermo». Cancella Wi-Fi, indirizzo, chiave, lingua e impostazioni, poi lo schermo riparte come il primo giorno. **La stampante non viene toccata.**

![Ripristino](docs/it/27-reinitialiser.png)

## In caso di problemi

| Cosa succede | Cosa controllare |
|---|---|
| Il mio Wi-Fi non è nell'elenco | Lo schermo vede solo i 2,4 GHz |
| «Chiave rifiutata dalla stampante» | Ricopiare la chiave, senza spazi; potrebbe essere stata rinnovata |
| «Ricerca della stampante» senza fine | Indirizzo, porta, stampante accesa, stessa rete |
| «Klipper è fermo» | Stampante accesa e cavo USB collegato, poi «Riavvia scheda madre» |
| `Permission denied: /dev/ttyUSB0` | Ripetere il comando `setfacl`: il permesso si perde a ogni collegamento |

## Uso prudente

- I pulsanti agiscono sulla stampante vera. Prima delle origini o di una misura: piatto vuoto, nulla a portata della testina.
- «Salva regolazione», in Regola, salva l'altezza dell'ugello e riavvia Klipper.
- L'arresto d'emergenza dello schermo passa dal Wi-Fi. Non sostituisce l'interruttore della stampante.

## Compilare e modificare

```bash
python3 -m venv ~/.local/share/platformio-venv
~/.local/share/platformio-venv/bin/pip install platformio
```

```bash
./installer.sh                       # compila e installa, mantenendo le impostazioni
./installer.sh --neuf                # cancella tutta la memoria dello schermo, poi installa
./installer.sh /dev/ttyUSB1          # altra porta
```

La prima compilazione scarica gli strumenti necessari. I commenti nel codice sono in francese.

| Percorso | Ruolo |
|---|---|
| `src/ui.cpp` | Le pagine |
| `src/main.cpp` | Collegamento a Moonraker, Wi-Fi, standby |
| `src/etat.h` | Dati scambiati tra i due |
| `src/langues.h` | Testi nelle cinque lingue |
| `sim/textes.py` | Controlla le traduzioni |
| `src/page.h` | Pagina web di configurazione |
| `sim/faire.sh` | Disegna le pagine sul PC, senza lo schermo |
| `controle.py` | Controllo via USB: `etat`, `"page 3"`, `photo image.ppm` |
| `polices/creer.py` | Ricrea i caratteri con accenti e icone |

Il simulatore e i caratteri richiedono anche questi strumenti e una prima compilazione già fatta:

```bash
cd polices && npm ci && python3 -m venv venv && venv/bin/pip install fonttools brotli && cd ..
sim/faire.sh
```

Per vedere un'altra lingua nel simulatore: `LANGUE=2 sim/construction/sim` (0 francese, 1 inglese, 2 tedesco, 3 spagnolo, 4 italiano).

## Tornare al software originale

Ripristinare il software originale cancella tutte le impostazioni dello schermo:

```bash
~/.local/share/esptool/bin/esptool --port /dev/ttyUSB0 --baud 921600 write-flash --erase-all 0 originale-FNK0115L.bin
```

## Dati segreti

Il Wi-Fi, l'indirizzo e la chiave della stampante restano nella memoria dello schermo, senza cifratura. Non sono in questo repository.

Il Wi-Fi dello schermo e la pagina di configurazione esistono solo durante la configurazione, con password e codice casuali. La pagina non restituisce mai la chiave salvata. Usa HTTP semplice: da usare su una rete fidata.

## Componenti usati

| Componente | Licenza |
|---|---|
| [LVGL](https://lvgl.io) 8, ArduinoJson | MIT |
| WebSockets | LGPL 2.1 |
| [esp32-smartdisplay](https://github.com/rzeldent/esp32-smartdisplay) | GPL 3.0 (la copia usata si dichiara MIT) |
| File della scheda, basato su [CYD-Klipper](https://github.com/suchmememanyskill/CYD-Klipper) | GPL 3.0 |
| Carattere Montserrat | OFL 1.1 |
| Icone Material Design Icons | Apache 2.0 |

## Licenza

Questo progetto è distribuito con [licenza GNU GPL 3.0](LICENSE). Chiunque può usarlo, modificarlo e condividerlo, a condizione di mantenere la stessa licenza e di fornire il codice sorgente con ogni versione distribuita. È fornito senza alcuna garanzia.

Ogni componente citato sopra mantiene la propria licenza.
