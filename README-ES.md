# Pantalla táctil para la Ender 5 Plus con Klipper

[English](README.md) · [Français](README-FR.md) · [Deutsch](README-DE.md) · **Español** · [Italiano](README-IT.md)

Una pequeña pantalla táctil autónoma para manejar una Creality Ender 5 Plus con Klipper. Habla con la impresora por Wi-Fi, a través de Moonraker, y se configura sin tocar el código.

![Animación de encendido](docs/es/allumage.gif)

![Inicio](docs/es/01-accueil.png)

Interfaz en **francés, inglés, alemán, español e italiano**. Las imágenes de esta página vienen del simulador, con valores de ejemplo.

## Índice

1. [Material](#material)
2. [Instalar la imagen en la pantalla](#instalar-la-imagen-en-la-pantalla)
3. [Primer arranque](#primer-arranque)
4. [Encontrar la clave API](#encontrar-la-clave-api)
5. [Todas las páginas](#todas-las-páginas)
6. [Cambiar de idioma](#cambiar-de-idioma)
7. [Restablecer la pantalla](#restablecer-la-pantalla)
8. [Solución de problemas](#solución-de-problemas)
9. [Uso prudente](#uso-prudente)
10. [Compilar y modificar](#compilar-y-modificar)
11. [Volver al software original](#volver-al-software-original)
12. [Datos secretos](#datos-secretos)
13. [Componentes utilizados](#componentes-utilizados)
14. [Licencia](#licencia)

## Material

| Elemento | Modelo |
|---|---|
| Pantalla | Freenove **FNK0115L**, 4,3 pulgadas IPS, 800 × 480, táctil capacitiva |
| Procesador | ESP32-S3, 16 MB de memoria flash, con PSRAM |
| Definición de placa utilizada | `esp32-8048S043C` (Sunton), con pines idénticos |
| Impresora | Creality Ender 5 Plus con Klipper, Moonraker y un BLTouch |
| Alimentación | USB 5 V |

**No alimentes la pantalla desde el conector de la pantalla original de la impresora.**

Solo se ha probado el FNK0115L. Para otra impresora con Klipper hay que adaptar los límites de movimiento (350 × 350 × 400 mm) y los preajustes en `src/ui.cpp`.

### Dónde comprarla

Precio: **unos 40 euros** a finales de diciembre de 2026.

- [Amazon.fr, Freenove 4,3 pulgadas IPS 800 × 480 táctil capacitiva](https://www.amazon.fr/dp/B0H93T6TZD)
- [Tienda oficial de Freenove](https://store.freenove.com/products/fnk0115): elige la versión **4,3 pulgadas IPS (FNK0115L)**

*Precio y enlaces comprobados el 31 de diciembre de 2026. Pueden cambiar o dejar de funcionar más adelante: en ese caso, busca «Freenove FNK0115L», también en el Amazon de tu país. Comprueba la referencia antes de comprar, porque existen modelos muy parecidos (TN, 480 × 272, 5 pulgadas) que no se han probado. El autor no gana nada con estos enlaces.*

## Instalar la imagen en la pantalla

Los comandos son para Linux. La pantalla se conecta al ordenador por USB.

### 1. Instalar la herramienta de grabación

```bash
python3 -m venv ~/.local/share/esptool
~/.local/share/esptool/bin/pip install esptool
```

### 2. Guardar el software original

Conecta la pantalla por USB y da acceso al puerto (hay que repetirlo cada vez que se conecta):

```bash
sudo setfacl -m u:$USER:rw /dev/ttyUSB0
~/.local/share/esptool/bin/esptool --port /dev/ttyUSB0 --baud 921600 read-flash 0 0x1000000 original-FNK0115L.bin
```

Guarda este archivo en un lugar seguro. No lo publiques si se leyó después de configurar el Wi-Fi: contendría la contraseña.

### 3. Grabar la imagen

Descarga `ecran-ender5plus.bin` en la sección **Releases** del repositorio y luego:

```bash
~/.local/share/esptool/bin/esptool --port /dev/ttyUSB0 --baud 921600 write-flash 0 ecran-ender5plus.bin
```

La pantalla se reinicia sola. Esta imagen completa **también borra los ajustes**. Para actualizar conservando los ajustes, usa `./installer.sh` (ver [Compilar y modificar](#compilar-y-modificar)).

## Primer arranque

### 1. Elegir el idioma

![Elección del idioma](docs/es/26-langue.png)

### 2. Conectar la pantalla al Wi-Fi

La pantalla crea su propio Wi-Fi, «Ecran-Ender», y muestra cómo unirse. Necesita una red de **2,4 GHz**.

![Conectar al Wi-Fi](docs/es/18-wifi.png)

**Con un teléfono o un ordenador**

1. Escanea el código QR o únete a «Ecran-Ender» con la contraseña mostrada.
2. Se abre una página. Si no, ve a `http://192.168.4.1`.
3. Elige tu Wi-Fi, escribe la dirección, el puerto y la clave de la impresora, y pulsa «Guardar y conectar».

![Página web de configuración](docs/es/web-wifi.png)

**O directamente en la pantalla**: toca tu red en la lista y escribe la contraseña.

![Teclado](docs/es/19-clavier.png)

### 3. Conectar la impresora

Si la impresora no se configuró en el paso anterior, la pantalla muestra su propia dirección y un código de seis cifras:

| **En la pantalla** | **Escribir la dirección a mano** |
|---|---|
| ![En la pantalla](docs/es/20-relier.png) | ![Escribir la dirección a mano](docs/es/21-adresse.png) |

Desde un dispositivo en el mismo Wi-Fi, abre esa dirección o escanea el código QR, que ya incluye el código:

![Página web, configuración de la impresora](docs/es/web-imprimante.png)

| Campo | Qué poner |
|---|---|
| Dirección | La dirección de la impresora, la que abre Fluidd o Mainsail. Ejemplo: `192.168.1.20` |
| Puerto | `80` a través de Fluidd o Mainsail, `7125` para Moonraker directo |
| Clave API | Ver más abajo. Déjala vacía si la impresora no la pide |

Cuando todo está bien, la pantalla lo confirma:

![Impresora conectada](docs/es/22-reliee.png)

Todo se puede cambiar después en **Sistema, Red**.

## Encontrar la clave API

**En Fluidd**

1. Abre Fluidd en un navegador.
2. Ve a **Opciones**, la rueda dentada del menú.
3. Baja hasta la sección **Autentificación**.
4. Pulsa el botón **Clave de Api**: aparece la clave, con la opción de copiarla.

No pulses «Refrescar» en esa ventana: crea una clave nueva y la anterior deja de funcionar en todas partes.

**Sin Fluidd**, en la máquina que ejecuta Moonraker (ruta de una instalación habitual):

```bash
~/moonraker/scripts/fetch-apikey.sh
```

La clave es larga: pegarla desde la página web evita escribirla en la pantalla. Da el control completo de la impresora, así que no la publiques ni la dejes en una foto.

## Todas las páginas

### Inicio

En reposo: temperaturas, posición, precalentamiento, orígenes, medición de la cama y enfriamiento. Tocar la boquilla, la cama o el ventilador abre un teclado numérico para dar el valor exacto.

| **En reposo** | **Teclado numérico** |
|---|---|
| ![En reposo](docs/es/01-accueil.png) | ![Teclado numérico](docs/es/14-pave.png) |

Durante una impresión, el inicio se convierte en un panel: progreso, tiempo restante, hora de fin, capa, velocidad y altura.

| **Imprimiendo** | **En pausa** |
|---|---|
| ![Imprimiendo](docs/es/02-impression.png) | ![En pausa](docs/es/15-pause.png) |
| **Terminada** | **Confirmación antes de una acción** |
| ![Terminada](docs/es/16-terminee.png) | ![Confirmación antes de una acción](docs/es/13-confirmation.png) |

### Calor

Boquilla y cama en pasos de 5°, curva de los últimos 10 minutos y preajustes PLA (205/60), PETG (235/75) y TPU (220/50).

![Calor](docs/es/03-chauffe.png)

### Mover

Movimientos en pasos de 0,1 a 50 mm (10 mm como máximo en altura), orígenes, filamento para empujar o retirar, motores para liberar.

![Mover](docs/es/04-bouger.png)

### Archivos

Los 60 archivos más recientes. Al tocar uno se ven la duración, el peso y las temperaturas, y se puede imprimir o borrar.

| **Lista** | **Ficha de un archivo** |
|---|---|
| ![Lista](docs/es/05-fichiers.png) | ![Ficha de un archivo](docs/es/06-fiche.png) |

### Cama

Medición en caliente o en frío, mapa de desviaciones en color, prueba del sensor.

| **Mapa medido** | **Antes de la primera medición** |
|---|---|
| ![Mapa medido](docs/es/07-plateau.png) | ![Antes de la primera medición](docs/es/07-plateau-vide.png) |

### Ajustar

Velocidad, flujo, ventilador y altura de boquilla, incluso durante la impresión. «Guardar el ajuste» guarda la altura en la impresora, solo en reposo.

![Ajustar](docs/es/08-affiner.png)

### Sistema

| **Pantalla: brillo, suspensión, color, idioma** | **Macros de la impresora** |
|---|---|
| ![Pantalla: brillo, suspensión, color, idioma](docs/es/09-systeme.png) | ![Macros de la impresora](docs/es/12-macros.png) |
| **Consola G-code** | **Red y actualizaciones** |
| ![Consola G-code](docs/es/10-console.png) | ![Red y actualizaciones](docs/es/11-reseau.png) |

«Reiniciar placa base» reinicia la placa de la **impresora**, no la pantalla.

### Parada de emergencia y avisos

El botón rojo del menú lo corta todo, tras confirmar. Si la impresora se detiene o rechaza la clave, la pantalla lo explica y propone qué hacer.

| **Impresora parada** | **Clave rechazada** |
|---|---|
| ![Impresora parada](docs/es/17-arret.png) | ![Clave rechazada](docs/es/23-refus.png) |

## Cambiar de idioma

En **Sistema, Pantalla**, botón «Idioma», o en la parte superior de la página de Wi-Fi. La página web sigue el idioma de la pantalla. Los mensajes técnicos de Klipper siguen en inglés.

| **English** | **Français** |
|---|---|
| ![English](docs/en/01-accueil.png) | ![Français](docs/fr/01-accueil.png) |
| **Deutsch** | **Italiano** |
| ![Deutsch](docs/de/01-accueil.png) | ![Italiano](docs/it/01-accueil.png) |

## Restablecer la pantalla

En **Sistema, Pantalla**, botón rojo «Restablecer la pantalla». Borra el Wi-Fi, la dirección, la clave, el idioma y los ajustes, y la pantalla arranca como el primer día. **La impresora no se toca.**

![Restablecer](docs/es/27-reinitialiser.png)

## Solución de problemas

| Qué ocurre | Qué comprobar |
|---|---|
| Mi Wi-Fi no está en la lista | La pantalla solo ve redes de 2,4 GHz |
| «La impresora rechaza la clave» | Vuelve a copiar la clave, sin espacios; puede que se haya renovado |
| «Buscando la impresora» sin fin | Dirección, puerto, impresora encendida, misma red |
| «Klipper está parado» | Impresora encendida y cable USB conectado, luego «Reiniciar placa base» |
| `Permission denied: /dev/ttyUSB0` | Repite el comando `setfacl`: el permiso se pierde cada vez que se conecta |

## Uso prudente

- Los botones actúan sobre la impresora real. Antes de ir al origen o medir: cama vacía y nada al alcance del cabezal.
- «Guardar el ajuste», en Ajustar, guarda la altura de boquilla y reinicia Klipper.
- La parada de emergencia de la pantalla pasa por el Wi-Fi. No sustituye al interruptor de la impresora.

## Compilar y modificar

```bash
python3 -m venv ~/.local/share/platformio-venv
~/.local/share/platformio-venv/bin/pip install platformio
```

```bash
./installer.sh                       # compila e instala, conservando los ajustes
./installer.sh --neuf                # borra toda la memoria de la pantalla y luego instala
./installer.sh /dev/ttyUSB1          # otro puerto
```

La primera compilación descarga las herramientas necesarias. Los comentarios del código están en francés.

| Ruta | Función |
|---|---|
| `src/ui.cpp` | Las páginas |
| `src/main.cpp` | Conexión con Moonraker, Wi-Fi, suspensión |
| `src/etat.h` | Datos que intercambian ambos |
| `src/langues.h` | Textos en los cinco idiomas |
| `sim/textes.py` | Comprueba las traducciones |
| `src/page.h` | Página web de configuración |
| `sim/faire.sh` | Dibuja las páginas en el PC, sin la pantalla |
| `controle.py` | Control por USB: `etat`, `"page 3"`, `photo image.ppm` |
| `polices/creer.py` | Vuelve a crear las fuentes con acentos e iconos |

El simulador y las fuentes necesitan además estas herramientas y una primera compilación ya hecha:

```bash
cd polices && npm ci && python3 -m venv venv && venv/bin/pip install fonttools brotli && cd ..
sim/faire.sh
```

Para ver otro idioma en el simulador: `LANGUE=2 sim/construction/sim` (0 francés, 1 inglés, 2 alemán, 3 español, 4 italiano).

## Volver al software original

Restaurar el software original borra todos los ajustes de la pantalla:

```bash
~/.local/share/esptool/bin/esptool --port /dev/ttyUSB0 --baud 921600 write-flash --erase-all 0 original-FNK0115L.bin
```

## Datos secretos

El Wi-Fi, la dirección y la clave de la impresora se quedan en la memoria de la pantalla, sin cifrar. No están en este repositorio.

El Wi-Fi de la pantalla y la página de configuración solo existen durante la configuración, con una contraseña y un código aleatorios. La página nunca devuelve la clave guardada. Usa HTTP simple: utilízala en una red de confianza.

## Componentes utilizados

| Componente | Licencia |
|---|---|
| [LVGL](https://lvgl.io) 8, ArduinoJson | MIT |
| WebSockets | LGPL 2.1 |
| [esp32-smartdisplay](https://github.com/rzeldent/esp32-smartdisplay) | GPL 3.0 (la copia utilizada se declara MIT) |
| Archivo de placa, a partir de [CYD-Klipper](https://github.com/suchmememanyskill/CYD-Klipper) | GPL 3.0 |
| Fuente Montserrat | OFL 1.1 |
| Iconos Material Design Icons | Apache 2.0 |

## Licencia

Este proyecto se distribuye bajo la [licencia GNU GPL 3.0](LICENSE). Cualquiera puede usarlo, modificarlo y compartirlo, siempre que mantenga la misma licencia y entregue el código fuente con toda versión que distribuya. Se ofrece sin ninguna garantía.

Cada componente citado arriba conserva su propia licencia.
