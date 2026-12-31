# Fabrique les polices (texte Montserrat avec accents + icônes Material Design) pour l'écran.  polices/venv/bin/python polices/creer.py
import os, re, subprocess
from fontTools.ttLib import TTFont
D = os.path.dirname(os.path.abspath(__file__)); S = os.path.join(D, "../src/polices"); os.makedirs(S, exist_ok=True); N = D + "/node_modules/"
def ttf(p):
    s = f"{D}/m{p}.ttf"
    if not os.path.exists(s): f = TTFont(N + f"@fontsource/montserrat/files/montserrat-latin-{p}-normal.woff2"); f.flavor = None; f.save(s)
    return s
TXT = "0x20-0x7E,0xA0-0xFF,0x152,0x153,0x2013,0x2014,0x2018,0x2019,0x2022,0x2026"; NUM = "0x20,0x25,0x2B-0x3A,0xB0,0x43,0x68,0x6D,0x6E,0x69,0x73,0x2013"
FA = os.path.join(D, "../.pio/libdeps/ecran/lvgl/scripts/built_in_font/FontAwesome5-Solid+Brands+Regular.woff")   # touches du clavier
def police(nom, src, taille, plage):
    subprocess.run([N + ".bin/lv_font_conv", "--bpp", "4", "--size", str(taille), "--no-compress", "--no-prefilter", "--font", src, "-r", plage, *(["--font", FA, "-r", "0xF55A,0xF8A2,0xF00C,0xF00D,0xF11C,0xF053,0xF054"] if nom == "txt22" else []), "--format", "lvgl", "--lv-include", "lvgl.h", "-o", f"{S}/{nom}.c"], check=True)
for t, p in ((14, 500), (16, 500), (18, 600), (22, 600), (30, 600)): police(f"txt{t}", ttf(p), t, TXT)
for t in (46, 84): police(f"num{t}", ttf(700), t, NUM)
V = dict(re.findall(r'"([\w-]+)": (F[0-9A-F]{4}|F[0-9A-F]+)', open(N + "@mdi/font/scss/_variables.scss").read()))
I = dict(maison="home-variant", buse="printer-3d-nozzle", imprimante="printer-3d", plateau="radiator", thermo="thermometer", vent="fan", dossier="folder", fichier="cube-outline", bouger="arrow-all", affiner="tune-variant", engrenage="cog", jouer="play", pause="pause", stop="stop", fermer="close", ok="check", attention="alert", urgence="alert-octagon", haut="chevron-up", bas="chevron-down", gauche="chevron-left", droite="chevron-right", origine="home-circle", wifi="wifi", pas_wifi="wifi-off", relancer="refresh", soleil="brightness-6", nuit="weather-night", vitesse="speedometer", debit="water-percent", duree="timer-outline", heure="clock-outline", couches="layers-triple", hauteur="arrow-expand-vertical", grille="grid", console="console", macro="script-text-outline", corbeille="trash-can-outline", froid="snowflake", feu="fire", plus="plus", moins="minus", effacer="backspace-outline", courbe="chart-line", eclair="flash", moteur="engine-off", arrivee="flag-checkered", info="information-outline", trier="sort", usb="usb", fil="printer-3d-nozzle-outline", fleche_h="arrow-up-bold", fleche_b="arrow-down-bold", fleche_g="arrow-left-bold", fleche_d="arrow-right-bold", eteindre="power", couleur="palette", envoyer="send", clavier="keyboard", bobine="ev-plug-type2", mesure="arrow-collapse-down")
I["bobine"] = "circle-double"
pl = ",".join("0x" + V[v] for v in I.values())
for t in (22, 30, 56): police(f"ico{t}", N + "@mdi/font/fonts/materialdesignicons-webfont.ttf", t, pl)
with open(S + "/polices.h", "w") as f:
    f.write("#pragma once\n#include \"lvgl.h\"\n#ifdef __cplusplus\nextern \"C\" {\n#endif\n" + "".join(f"LV_FONT_DECLARE({n})\n" for n in "txt14 txt16 txt18 txt22 txt30 num46 num84 ico22 ico30 ico56".split()) + "#ifdef __cplusplus\n}\n#endif\n")
    for k, v in I.items(): f.write(f'#define I_{k.upper()} "{"".join(f"\\x{b:02x}" for b in chr(int(V[v], 16)).encode())}"\n')
print("ok", len(I))
