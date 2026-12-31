// Tout ce que l'interface sait de l'imprimante, et ce qu'elle peut demander. Rempli par le réseau (réel) ou par le simulateur.
#pragma once
#include <stdint.h>
#define N_FICHIERS 60
#define N_MACROS 24
#define N_CONSOLE 40
#define AP_NOM "Ecran-Ender"
#define AP_IP "192.168.4.1"                                          // Wi-Fi créé par l'écran pour le premier réglage
enum Lien { L_WIFI, L_IMPRIMANTE, L_REFUS, L_OK };                    // recherche du Wi-Fi, de l'imprimante, clé refusée, relié
enum Klipper { K_ABSENT, K_DEMARRE, K_PRET, K_ARRET, K_ERREUR };
enum Travail { T_REPOS, T_IMPRIME, T_PAUSE, T_FINI, T_ANNULE, T_ERREUR };
struct Fichier { char nom[96]; uint32_t taille; double date; };
struct Etat {
  Lien lien; Klipper klipper; Travail travail; char message[220];
  float buse, buse_c, plateau, plateau_c, buse_p, plateau_p; bool peut_extruder;
  float vent, vitesse, debit, z_reglage, x, y, z, vit_mm; bool ox, oy, oz;                       // origines connues
  char fichier[96]; float progres, duree, duree_totale, filament; int couche, couches;            // impression
  float est_temps, haut_couche, haut_premiere, haut_objet;                                        // vient du découpage
  Fichier f[N_FICHIERS]; int nf; uint32_t vf;
  struct { char nom[96]; float temps, poids, couche, hauteur; int buse, plateau; char matiere[24]; uint32_t couleur; bool ok; } d;   // détail du fichier choisi
  int mn; float mesh[9][9]; char profil[24]; uint32_t vm;                                         // carte du plateau
  char macro[N_MACROS][32]; int nmacro; uint32_t vmac;
  char console[N_CONSOLE][96]; uint32_t nc;                                                       // tampon tournant
  char ip[20], reseau[34]; int rssi; int heure, minute;                                           // heure = -1 si inconnue
  bool choix_wifi; char res[14][34]; int nres; uint32_t vres;                                     // choix du Wi-Fi demandé
  bool reglage, cle; char code[8], hote[66], ap_mdp[10]; int port;                                            // liaison avec l'imprimante : page ouverte, code de la page web, adresse
  char avis[120]; uint32_t vavis;                                                                 // message court à afficher
};
extern Etat E;
struct Reglages { int luminosite, veille, accent, langue; }; extern Reglages R;                   // %, minutes (0 = jamais), couleur, langue (-1 = jamais choisie)
void verrou(); void liberer();
void gcode(const char *fmt, ...); void imprimer(const char *nom); void impression(const char *quoi);   // pause, resume, cancel
void urgence(); void relancer(bool firmware); void lire_fichiers(); void lire_detail(const char *nom); void supprimer(const char *nom);
void luminosite(int pct); void garder_reglages(); void ouvrir_maj(); void oublier_wifi(); void reinitialiser(); void wifi_choisi(const char *nom, const char *passe);
void regler_imprimante(bool ouvrir); void imprimante_choisie(const char *adresse, const char *cle);   // nullptr = garder la valeur actuelle
