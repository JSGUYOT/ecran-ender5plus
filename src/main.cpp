// Écran de l'Ender 5 Plus : affichage (cœur 1) et liaison avec l'imprimante (cœur 0), par Moonraker.
#include <Arduino.h>
#include <esp32_smartdisplay.h>
#include <ArduinoJson.h>
#include <ArduinoOTA.h>
#include <DNSServer.h>
#include <HTTPClient.h>
#include <Preferences.h>
#include <WebServer.h>
#include <WebSocketsClient.h>
#include <WiFi.h>
#include <deque>
#include <nvs_flash.h>
#include "etat.h"
#include "page.h"
#include "ui.h"
Etat E; Reglages R = {80, 15, 0, -1}; static SemaphoreHandle_t mx; static Preferences P;
static String hote, cle, reseau, passe; static uint16_t port = 80;
extern "C" { void *ui_malloc(size_t n) { return heap_caps_malloc_prefer(n, 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT, MALLOC_CAP_8BIT); } void *ui_realloc(void *p, size_t n) { return heap_caps_realloc_prefer(p, n, 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT, MALLOC_CAP_8BIT); } uint32_t ui_millis() { return millis(); } }
void verrou() { xSemaphoreTakeRecursive(mx, portMAX_DELAY); } void liberer() { xSemaphoreGiveRecursive(mx); }
struct Alloc : ArduinoJson::Allocator { void *allocate(size_t n) override { return ui_malloc(n); } void deallocate(void *p) override { free(p); } void *reallocate(void *p, size_t n) override { return ui_realloc(p, n); } }; static Alloc psram;

// --- demandes de l'interface : mises en file, envoyées par le cœur réseau
enum { ID_QUI = 1, ID_INFO, ID_OBJETS, ID_ABO, ID_DETAIL, ID_COURS, ID_CMD = 100 };
struct Dem { int id; String m, p; }; static std::deque<Dem> file; static volatile bool veut_fichiers, veut_maj, veut_scan, veut_wifi, veut_liaison, ouvrir_reglage, fermer_reglage; static String wn, wp, la, lc; static bool avec_a, avec_c;
static void demande(const char *m, const String &p = "{}", int id = ID_CMD) { verrou(); if (file.size() < 40) file.push_back({id, m, p}); liberer(); }
static String champ(const char *k, const char *v) { JsonDocument d; d[k] = v; String s; serializeJson(d, s); return s; }
void gcode(const char *f, ...) { char b[400]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a); demande("printer.gcode.script", champ("script", b)); }
void imprimer(const char *n) { demande("printer.print.start", champ("filename", n)); } void impression(const char *q) { demande((String("printer.print.") + q).c_str()); }
void urgence() { verrou(); file.clear(); file.push_back({ID_CMD, "printer.emergency_stop", "{}"}); liberer(); } void relancer(bool f) { demande(f ? "printer.firmware_restart" : "printer.restart"); }
void lire_fichiers() { veut_fichiers = true; } void lire_detail(const char *n) { E.d.ok = false; demande("server.files.metadata", champ("filename", n), ID_DETAIL); } void supprimer(const char *n) { demande("server.files.delete_file", champ("path", (String("gcodes/") + n).c_str())); }
void luminosite(int p) { smartdisplay_lcd_set_backlight(p / 100.f); } void garder_reglages() { Preferences q; q.begin("ender", false); q.putInt("lum", R.luminosite); q.putInt("veille", R.veille); q.putInt("accent", R.accent); q.putInt("langue", R.langue); q.end(); }
void ouvrir_maj() { veut_maj = true; } void oublier_wifi() { E.choix_wifi = true; E.nres = 0; E.vres++; veut_scan = true; } void wifi_choisi(const char *n, const char *p) { E.choix_wifi = false; if (n[0]) { wn = n; wp = p; veut_wifi = true; } else if (!reseau.length()) oublier_wifi(); }

static volatile bool veut_zero; void reinitialiser() { veut_zero = true; }
void regler_imprimante(bool o) { if (o) ouvrir_reglage = true; else fermer_reglage = true; } void imprimante_choisie(const char *a, const char *c) { if (veut_liaison) return; avec_a = a; avec_c = c; la = a ? a : ""; lc = c ? c : ""; veut_liaison = true; }

// --- lecture des réponses de l'imprimante
template <class T> static void pr(JsonVariantConst v, T &d) { if (!v.isNull()) d = v.as<T>(); }
static void copie(char *d, size_t n, const char *s) { strlcpy(d, s ? s : "", n); }
static void avis(const char *t) { copie(E.avis, sizeof E.avis, t); E.vavis++; }
static void ligne(const char *t) { copie(E.console[E.nc % N_CONSOLE], 96, t); E.nc++; }
static bool en_ligne, abonne; static uint32_t t_info;
static void klipper(const char *s) { Klipper k = !strcmp(s, "ready") ? K_PRET : !strcmp(s, "startup") ? K_DEMARRE : !strcmp(s, "shutdown") ? K_ARRET : !strcmp(s, "error") ? K_ERREUR : K_ABSENT; E.klipper = k; if (k == K_PRET) E.message[0] = 0; }
static void statut(JsonObjectConst s) {
  JsonVariantConst v = s["webhooks"]; if (v["state"].is<const char *>()) klipper(v["state"]); if (v["state_message"].is<const char *>() && E.klipper != K_PRET) { copie(E.message, sizeof E.message, v["state_message"]); for (char *p = E.message; *p; p++) if (*p == '\n') *p = ' '; }
  v = s["extruder"]; pr(v["temperature"], E.buse); pr(v["target"], E.buse_c); pr(v["power"], E.buse_p); pr(v["can_extrude"], E.peut_extruder); v = s["heater_bed"]; pr(v["temperature"], E.plateau); pr(v["target"], E.plateau_c); pr(v["power"], E.plateau_p);
  v = s["fan"]["speed"]; if (!v.isNull()) E.vent = v.as<float>() * 100; v = s["gcode_move"]; if (!v["speed_factor"].isNull()) E.vitesse = v["speed_factor"].as<float>() * 100; if (!v["extrude_factor"].isNull()) E.debit = v["extrude_factor"].as<float>() * 100; if (!v["homing_origin"].isNull()) E.z_reglage = v["homing_origin"][2]; if (!v["gcode_position"].isNull()) { E.x = v["gcode_position"][0]; E.y = v["gcode_position"][1]; E.z = v["gcode_position"][2]; }
  if (s["toolhead"]["homed_axes"].is<const char *>()) { const char *h = s["toolhead"]["homed_axes"]; E.ox = strchr(h, 'x'); E.oy = strchr(h, 'y'); E.oz = strchr(h, 'z'); } pr(s["motion_report"]["live_velocity"], E.vit_mm); pr(s["virtual_sdcard"]["progress"], E.progres); v = s["print_stats"]; pr(v["print_duration"], E.duree); pr(v["total_duration"], E.duree_totale); pr(v["filament_used"], E.filament);
  if (v["filename"].is<const char *>() && strcmp(E.fichier, v["filename"])) { copie(E.fichier, sizeof E.fichier, v["filename"]); E.est_temps = E.haut_couche = 0; E.couches = 0; if (E.fichier[0]) demande("server.files.metadata", champ("filename", E.fichier), ID_COURS); }
  if (v["state"].is<const char *>()) { const char *q = v["state"]; E.travail = !strcmp(q, "printing") ? T_IMPRIME : !strcmp(q, "paused") ? T_PAUSE : !strcmp(q, "complete") ? T_FINI : !strcmp(q, "cancelled") ? T_ANNULE : !strcmp(q, "error") ? T_ERREUR : T_REPOS; }
  if (E.couches > 0 && E.haut_couche > 0 && E.travail == T_IMPRIME) { int c = (int)((E.z - E.haut_premiere) / E.haut_couche + 1.5f); if (c >= 1 && c <= E.couches && (c - E.couche < 3 || E.couche == 0 || c < E.couche)) E.couche = c; }
  v = s["bed_mesh"]["probed_matrix"]; if (!v.isNull()) { int n = v.size(); if (n < 2 || n > 9 || v[0].size() != (size_t)n) n = 0; for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) E.mesh[i][j] = v[i][j]; E.mn = n; E.vm++; } }
static void objets(JsonArrayConst a) { E.nmacro = 0; for (const char *o : a) if (o && !strncmp(o, "gcode_macro ", 12)) { o += 12; if (o[0] == '_' || !strcmp(o, "PAUSE") || !strcmp(o, "RESUME") || !strcmp(o, "CANCEL_PRINT") || E.nmacro >= N_MACROS) continue; copie(E.macro[E.nmacro++], 32, o); } E.vmac++; }
static WebSocketsClient ws;
static void envoyer(int id, const char *m, const String &p) { errno = 0; String s = String("{\"jsonrpc\":\"2.0\",\"method\":\"") + m + "\",\"params\":" + p + ",\"id\":" + id + "}"; ws.sendTXT(s); }
static void abonner() { envoyer(ID_OBJETS, "printer.objects.list", "{}"); envoyer(ID_ABO, "printer.objects.subscribe", "{\"objects\":{\"webhooks\":null,\"extruder\":[\"temperature\",\"target\",\"power\",\"can_extrude\"],\"heater_bed\":[\"temperature\",\"target\",\"power\"],\"fan\":[\"speed\"],\"gcode_move\":[\"speed_factor\",\"extrude_factor\",\"homing_origin\",\"gcode_position\"],\"toolhead\":[\"homed_axes\"],\"motion_report\":[\"live_velocity\"],\"virtual_sdcard\":[\"progress\"],\"print_stats\":null,\"bed_mesh\":[\"probed_matrix\"]}}"); }
static void recu(uint8_t *b, size_t n) {
  JsonDocument d(&psram); if (deserializeJson(d, (const char *)b, n)) return; int id = d["id"] | 0; JsonVariantConst r = d["result"]; const char *m = d["method"] | ""; verrou();
  if (!d["error"].isNull()) { String t = d["error"]["message"] | "Demande refusée"; int k = t.indexOf("'message': '"); if (k >= 0) { t = t.substring(k + 12); k = t.indexOf("'}"); if (k > 0) t = t.substring(0, k); } t.replace("\\n", " "); if (id == ID_QUI) E.lien = L_REFUS; else if (id == ID_CMD) { if (t.startsWith("Must home")) avis("Fais d'abord les origines"); else avis(t.c_str()); ligne((String("!! ") + t).c_str()); } }
  else if (id == ID_QUI) { E.lien = L_OK; envoyer(ID_INFO, "server.info", "{}"); veut_fichiers = true; }
  else if (id == ID_INFO) { const char *k = r["klippy_state"] | "disconnected"; if (!abonne || E.klipper != K_PRET) klipper(k); if (!abonne && strcmp(k, "disconnected") && strcmp(k, "startup")) abonner(); }
  else if (id == ID_OBJETS) objets(r["objects"]); else if (id == ID_ABO) { abonne = true; statut(r["status"]); }
  else if (id == ID_DETAIL || id == ID_COURS) { if (id == ID_COURS) { E.est_temps = r["estimated_time"] | 0.f; E.haut_couche = r["layer_height"] | 0.f; E.haut_premiere = r["first_layer_height"] | .2f; E.haut_objet = r["object_height"] | 0.f; E.couches = r["layer_count"] | 0; E.couche = 0; }
    else { copie(E.d.nom, sizeof E.d.nom, r["filename"]); E.d.temps = r["estimated_time"] | 0.f; E.d.poids = r["filament_weight_total"] | 0.f; E.d.couche = r["layer_height"] | 0.f; E.d.hauteur = r["object_height"] | 0.f; E.d.buse = (int)(r["first_layer_extr_temp"] | 0.f); E.d.plateau = (int)(r["first_layer_bed_temp"] | 0.f); copie(E.d.matiere, sizeof E.d.matiere, r["filament_type"]); const char *c = r["filament_colors"][0] | ""; E.d.couleur = c[0] == '#' ? strtoul(c + 1, nullptr, 16) : 0; E.d.ok = true; } }
  else if (!strcmp(m, "notify_status_update")) statut(d["params"][0]); else if (!strcmp(m, "notify_klippy_ready")) { klipper("ready"); abonner(); } else if (!strcmp(m, "notify_klippy_shutdown")) klipper("shutdown"); else if (!strcmp(m, "notify_klippy_disconnected")) { abonne = false; klipper("disconnected"); E.travail = T_REPOS; }
  else if (!strcmp(m, "notify_gcode_response")) { const char *t = d["params"][0] | ""; ligne(t); if (!strncmp(t, "!!", 2) && !strstr(t, "Must home")) avis(t + 3); } else if (!strcmp(m, "notify_filelist_changed")) veut_fichiers = true;
  liberer(); }
static void evenement(WStype_t t, uint8_t *b, size_t n) {
  if (t == WStype_CONNECTED) { en_ligne = true; abonne = false; JsonDocument d; d["client_name"] = "Ecran Ender"; d["version"] = "1.0"; d["type"] = "display"; d["url"] = "http://localhost"; if (cle.length()) d["api_key"] = cle; String s; serializeJson(d, s); envoyer(ID_QUI, "server.connection.identify", s); }
  else if (t == WStype_DISCONNECTED) { en_ligne = false; abonne = false; verrou(); if (E.lien != L_REFUS) E.lien = WiFi.isConnected() ? L_IMPRIMANTE : L_WIFI; liberer(); } else if (t == WStype_TEXT) recu(b, n); }
static void fichiers() {                                                                         // la liste passe par HTTP : elle peut dépasser la taille d'un message
  HTTPClient h; h.useHTTP10(true); h.setTimeout(6000); if (!h.begin(hote, port, "/server/files/list?root=gcodes")) return; if (cle.length()) h.addHeader("X-Api-Key", cle); if (h.GET() == 200) { JsonDocument f, d(&psram); f["result"][0]["path"] = f["result"][0]["size"] = f["result"][0]["modified"] = true;
      if (!deserializeJson(d, h.getStream(), DeserializationOption::Filter(f))) { static Fichier t[N_FICHIERS]; int n = 0; for (JsonObjectConst o : d["result"].as<JsonArrayConst>()) { Fichier x; const char *p = o["path"] | ""; if (strlen(p) >= sizeof x.nom || !p[0]) continue; strcpy(x.nom, p); x.taille = o["size"]; x.date = o["modified"]; int k = n < N_FICHIERS ? n++ : N_FICHIERS - 1; if (k == N_FICHIERS - 1 && n == N_FICHIERS && t[k].date > x.date && k != n - 1) continue; while (k > 0 && t[k - 1].date < x.date) { t[k] = t[k - 1]; k--; } t[k] = x; }
        verrou(); if (n != E.nf || memcmp(t, E.f, n * sizeof(Fichier))) { memcpy(E.f, t, n * sizeof(Fichier)); E.nf = n; E.vf++; } liberer(); } } h.end(); }
// --- liaison avec l'imprimante : adresse et clé, saisies sur l'écran ou par la page web (servie seulement pendant le réglage, protégée par le code affiché)
static WebServer web(80); static DNSServer dns; static bool ap, essai_wifi, echec_wifi; static uint32_t t_ap; static bool web_ouvert, relancer_ws, attend_lien; static int faux; static uint32_t t_reglage, t_lien;
static void nouveau_code() { faux = 0; verrou(); snprintf(E.code, sizeof E.code, "%06u", (unsigned)(esp_random() % 1000000)); liberer(); }
static void montrer_liaison() { verrou(); copie(E.hote, sizeof E.hote, hote.c_str()); E.port = port; E.cle = cle.length() > 0; liberer(); }
static const char *regler(String a, bool aa, String c, bool cc) {                                // renvoie l'erreur, ou nullptr
  uint16_t p = 80; if (aa) { a.trim(); if (a.startsWith("http://")) a = a.substring(7); int k = a.indexOf('/'); if (k >= 0) a = a.substring(0, k); k = a.indexOf(':'); if (k >= 0) { String q = a.substring(k + 1); long n = q.toInt(); if (n < 1 || n > 65535 || String(n) != q) return "Le port n'est pas valable."; p = n; a = a.substring(0, k); } if (!a.length() || a.length() > 64) return "L'adresse n'est pas valable."; for (char x : a) if (!isalnum((unsigned char)x) && x != '.' && x != '-') return "L'adresse n'est pas valable."; }
  if (cc) { c.trim(); if (c.length() > 128) return "La clé est trop longue."; for (char x : c) if (!isalnum((unsigned char)x) && !strchr("-_.=+/", x)) return "La clé contient un caractère inattendu."; }
  Preferences q; q.begin("ender", false); if (aa) { hote = a; port = p; q.putString("hote", hote); q.putUShort("port", port); } if (cc) { cle = c; q.putString("cle", cle); } q.end(); montrer_liaison(); verrou(); E.lien = L_IMPRIMANTE; file.clear(); liberer(); relancer_ws = attend_lien = true; t_lien = 0; return nullptr; }
static bool par_ap() { return ap && web.client().localIP() == WiFi.softAPIP(); }              // déjà protégé par le mot de passe affiché : pas de code en plus
static void routes() {
  web.on("/", HTTP_GET, [] { String s = FPSTR(PAGE); bool la = par_ap(); s.replace("%ADRESSE%", hote); s.replace("%PORT%", String(port)); s.replace("%LANG%", String(R.langue > 0 ? R.langue : 0)); s.replace("%MODE%", la ? "ap" : "lan"); s.replace("%CLE%", cle.length() ? "Une clé est enregistrée. Laisse vide pour la garder." : "Aucune clé enregistrée."); web.sendHeader("Cache-Control", "no-store"); web.send(200, "text/html; charset=utf-8", s); });
  web.on("/etat", HTTP_GET, [] { JsonDocument d; d["wifi"] = essai_wifi || veut_wifi ? 1 : echec_wifi ? 3 : WiFi.isConnected() ? 2 : 0; d["lien"] = (int)E.lien; d["ip"] = WiFi.isConnected() ? WiFi.localIP().toString() : String(); String s; serializeJson(d, s); web.sendHeader("Cache-Control", "no-store"); web.send(200, "application/json", s); });
  web.on("/reseaux", HTTP_GET, [] { if (!par_ap()) { web.send(403, "text/plain", ""); return; } if (web.hasArg("relire")) { veut_scan = true; } JsonDocument d; d["cherche"] = (bool)veut_scan; JsonArray a = d["noms"].to<JsonArray>(); verrou(); for (int i = 0; i < E.nres; i++) a.add(String(E.res[i])); liberer(); String s; serializeJson(d, s); web.send(200, "application/json", s); });
  web.on("/regler", HTTP_POST, [] { bool la = par_ap(); String k = web.arg("code"); k.replace(" ", ""); if (!la && (!E.reglage || k != E.code)) { if (++faux >= 5) nouveau_code(); vTaskDelay(pdMS_TO_TICKS(800)); web.send(403, "text/plain; charset=utf-8", "Ce code n'est pas le bon : regarde celui affiché sur l'écran."); return; } bool sans = web.hasArg("sans"); String c = web.arg("cle"); String rs = web.arg("reseau"), rp = web.arg("passe"), h = web.arg("adresse"), pt = web.arg("port"); h.trim(); if (h.length() && pt.length() && h.indexOf(':', h.startsWith("http://") ? 7 : 0) < 0) { while (h.endsWith("/")) h.remove(h.length() - 1); h += ":" + pt; }
    const char *e = la && (!rs.length() || rs.length() > 32) ? "Choisis un réseau Wi-Fi." : la && rp.length() && (rp.length() < 8 || rp.length() > 63) ? "Le mot de passe du Wi-Fi doit avoir de 8 à 63 caractères." : nullptr; if (!e && (h.length() || !la)) e = regler(h, true, sans ? String() : c, sans || c.length()); t_reglage = millis(); if (!e && la) { echec_wifi = false; verrou(); wifi_choisi(rs.c_str(), rp.c_str()); liberer(); } web.send(e ? 400 : 200, "text/plain; charset=utf-8", e ? e : "Enregistré. Connexion à l'imprimante…"); });
  web.onNotFound([] { if (par_ap()) { web.sendHeader("Location", "http://" AP_IP "/"); web.send(302, "text/plain", ""); } else web.send(404, "text/plain", "Page inconnue"); }); }
static void ap_boucle(bool c) {                                                                 // le Wi-Fi de l'écran n'existe que pendant le choix du réseau
  if (E.choix_wifi && !ap) { char m[10]; snprintf(m, sizeof m, "%08u", (unsigned)(esp_random() % 100000000)); WiFi.mode(WIFI_AP_STA); if (WiFi.softAP(AP_NOM, m, 1, 0, 2)) { ap = true; dns.start(53, "*", WiFi.softAPIP()); verrou(); copie(E.ap_mdp, sizeof E.ap_mdp, m); liberer(); } }
  if (E.choix_wifi || essai_wifi || veut_wifi) t_ap = millis(); if (!ap) return; dns.processNextRequest();
  if (millis() - t_ap > 12000) { dns.stop(); WiFi.softAPdisconnect(true); WiFi.mode(WIFI_STA); ap = false; verrou(); E.ap_mdp[0] = 0; liberer(); if (web_ouvert && !E.reglage) { web.stop(); web_ouvert = false; } } }
static void reglage_boucle(bool c) {
  ap_boucle(c);  if (c && !hote.length() && !E.reglage && !E.choix_wifi) ouvrir_reglage = true;
  if (ouvrir_reglage) { ouvrir_reglage = false; nouveau_code(); montrer_liaison(); t_reglage = millis(); attend_lien = false; verrou(); E.reglage = true; liberer(); }
  if ((ap || (E.reglage && c)) && !web_ouvert) { web.begin(); web_ouvert = true; }
  if (veut_liaison) { const char *e = regler(la, avec_a, lc, avec_c); t_reglage = millis(); veut_liaison = false; if (e) { verrou(); avis(e); liberer(); } }
  if (web_ouvert) web.handleClient();
  if (attend_lien && E.lien == L_OK) { if (!t_lien) t_lien = millis() | 1; else if (millis() - t_lien > 4000) { attend_lien = false; fermer_reglage = true; verrou(); avis("Imprimante reliée"); liberer(); } } else t_lien = 0;
  if (E.reglage && hote.length() && millis() - t_reglage > 900000) fermer_reglage = true;
  if (fermer_reglage) { fermer_reglage = false; if (hote.length()) { if (web_ouvert && !ap) { web.stop(); web_ouvert = false; } verrou(); E.reglage = false; E.code[0] = 0; liberer(); } } }
static void reseau_boucle(void *) {
  routes();
  WiFi.mode(WIFI_STA); WiFi.setHostname("ecran-ender"); WiFi.setSleep(false); WiFi.setAutoReconnect(true); if (reseau.length()) WiFi.begin(reseau.c_str(), passe.c_str()); configTzTime("CET-1CEST,M3.5.0,M10.5.0/3", "fr.pool.ntp.org", "pool.ntp.org"); bool lance = false, essai = false; uint32_t t1 = 0, t_maj = 0, t_essai = 0, t_wifi = millis(); String an, ap;
  for (;;) {
    if (veut_zero) { vTaskDelay(pdMS_TO_TICKS(1200)); verrou(); ws.disconnect(); WiFi.disconnect(true, true); vTaskDelay(200); WiFi.mode(WIFI_OFF); nvs_flash_deinit(); nvs_flash_erase(); ESP.restart(); }   // efface Wi-Fi, adresse, clé et réglages
    bool c = WiFi.isConnected(); reglage_boucle(c); if (relancer_ws) { relancer_ws = false; if (lance) ws.disconnect(); lance = en_ligne = abonne = false; } if (c && !lance && hote.length()) { ws.begin(hote.c_str(), port, "/websocket"); ws.setExtraHeaders(cle.length() ? (String("X-Api-Key: ") + cle).c_str() : "X-Client: ecran-ender"); ws.onEvent(evenement); ws.setReconnectInterval(3000); ws.enableHeartbeat(15000, 5000, 2); lance = true; } if (lance) { errno = 0; ws.loop(); }   // errno restant d'une requête HTTP : WiFiClient croirait la liaison coupée
    if (millis() - t1 > 1000) { t1 = millis(); struct tm h; bool ok = getLocalTime(&h, 0); verrou(); E.heure = ok ? h.tm_hour : -1; E.minute = ok ? h.tm_min : 0; E.rssi = c ? WiFi.RSSI() : -100; copie(E.ip, sizeof E.ip, c ? WiFi.localIP().toString().c_str() : "–"); copie(E.reseau, sizeof E.reseau, reseau.c_str()); if (!c) E.lien = L_WIFI; else if (E.lien == L_WIFI) E.lien = L_IMPRIMANTE; bool relire = en_ligne && E.lien == L_OK && (!abonne || E.klipper != K_PRET); liberer();
      if (relire && millis() - t_info > 3000) { t_info = millis(); envoyer(ID_INFO, "server.info", "{}"); } if (c) t_wifi = millis(); else if (!essai && !veut_scan && !E.choix_wifi && reseau.length() && millis() - t_wifi > 30000) { t_wifi = millis(); WiFi.disconnect(); WiFi.begin(reseau.c_str(), passe.c_str()); } }
    if (en_ligne && E.lien == L_OK) { Dem x; bool a = false; verrou(); if (!file.empty()) { x = file.front(); file.pop_front(); a = true; } liberer(); if (a) envoyer(x.id, x.m.c_str(), x.p); if (veut_fichiers) { veut_fichiers = false; fichiers(); } } else { verrou(); if (!file.empty()) { file.clear(); avis("Imprimante non reliée"); } liberer(); }
    if (veut_scan) { veut_scan = false; if (!c) WiFi.disconnect(); int n = WiFi.scanNetworks(); verrou(); E.nres = 0; for (int i = 0; i < n && E.nres < 14; i++) { String s = WiFi.SSID(i); bool deja = !s.length(); for (int k = 0; k < E.nres; k++) deja |= s == E.res[k]; if (!deja) copie(E.res[E.nres++], 34, s.c_str()); } E.vres++; liberer(); WiFi.scanDelete(); }
    if (veut_wifi) { veut_wifi = false; essai_wifi = true; echec_wifi = false; an = reseau; ap = passe; reseau = wn; passe = wp; WiFi.disconnect(); vTaskDelay(200); WiFi.begin(reseau.c_str(), passe.c_str()); essai = true; t_essai = millis(); }
    if (essai && millis() - t_essai > 1500) { if (WiFi.isConnected() && WiFi.SSID() == reseau) { essai = essai_wifi = false; Preferences q; q.begin("ender", false); q.putString("reseau", reseau); q.putString("passe", passe); q.end(); verrou(); avis("Wi-Fi enregistré"); liberer(); } else if (millis() - t_essai > 20000) { essai = essai_wifi = false; echec_wifi = true; reseau = an; passe = ap; verrou(); avis("Connexion impossible : mot de passe ?"); liberer(); if (reseau.length()) WiFi.begin(reseau.c_str(), passe.c_str()); else oublier_wifi(); } }
    if (veut_maj) { veut_maj = false; t_maj = millis() | 1; ArduinoOTA.setHostname("ecran-ender"); ArduinoOTA.begin(); } if (t_maj) { ArduinoOTA.handle(); if (millis() - t_maj > 600000) { ArduinoOTA.end(); t_maj = 0; } }
    vTaskDelay(pdMS_TO_TICKS(5)); } }

// --- affichage, veille et petite console USB (etat, page N, photo) pour les contrôles depuis le PC
static lv_color_t *copie_ecran; static void (*vrai_flush)(lv_disp_drv_t *, const lv_area_t *, lv_color_t *);
static void flush2(lv_disp_drv_t *d, const lv_area_t *a, lv_color_t *p) { if (copie_ecran) for (int y = a->y1; y <= a->y2; y++) memcpy(copie_ecran + y * 800 + a->x1, p + (y - a->y1) * lv_area_get_width(a), lv_area_get_width(a) * 2); vrai_flush(d, a, p); }
static void console_usb() {
  static String s; while (Serial.available()) { char c = Serial.read(); if (c != '\n') { if (s.length() < 60) s += c; continue; } s.trim();
    if (s == "etat") Serial.printf("ETAT lien=%d klipper=%d travail=%d buse=%.1f/%.0f plateau=%.1f/%.0f fichiers=%d macros=%d mesh=%d heure=%02d:%02d rssi=%d ip=%s libre=%u interne=%u duree=%lus msg=%s\n", E.lien, E.klipper, E.travail, E.buse, E.buse_c, E.plateau, E.plateau_c, E.nf, E.nmacro, E.mn, E.heure, E.minute, E.rssi, E.ip, ESP.getFreePsram(), ESP.getFreeHeap(), millis() / 1000, E.message);
    else if (s == "regler") regler_imprimante(true); else if (s == "fermer") regler_imprimante(false);
    else if (s == "intro") ui_intro(); else if (s == "reinitialiser") reinitialiser();
    else if (s == "wifi") oublier_wifi(); else if (s == "retour") { if (reseau.length()) E.choix_wifi = false; }
    else if (s.startsWith("page ")) { int n = s.substring(5).toInt(); if (n >= 0 && n < 7) ui_page(n); } else if (s == "photo") { copie_ecran = (lv_color_t *)ps_malloc(800 * 480 * 2); if (copie_ecran) { lv_obj_invalidate(lv_scr_act()); lv_refr_now(nullptr); Serial.print("PHOTO\n"); Serial.write((uint8_t *)copie_ecran, 800 * 480 * 2); free(copie_ecran); copie_ecran = nullptr; } } s = ""; } }
void setup() {
  Serial.setRxBufferSize(512); Serial.begin(115200); mx = xSemaphoreCreateRecursiveMutex(); smartdisplay_init(); smartdisplay_lcd_set_backlight(0); lv_disp_drv_t *d = lv_disp_get_default()->driver; vrai_flush = d->flush_cb; d->flush_cb = flush2;
  P.begin("ender", false); reseau = P.getString("reseau", ""); passe = P.getString("passe", ""); cle = P.getString("cle", ""); hote = P.getString("hote", ""); port = P.getUShort("port", 80); R.luminosite = P.getInt("lum", 80); R.veille = P.getInt("veille", 15); R.accent = P.getInt("accent", 0); R.langue = P.getInt("langue", -1); P.end();
  montrer_liaison(); E.heure = -1; E.vitesse = E.debit = 100; ui_creer(); ui_intro(); if (!reseau.length()) oublier_wifi(); lv_refr_now(nullptr); luminosite(R.luminosite); xTaskCreatePinnedToCore(reseau_boucle, "reseau", 16384, nullptr, 1, nullptr, 0); Serial.printf("Ecran Ender pret (wifi %s, adresse %s, cle %s)\n", reseau.length() ? "oui" : "non", hote.length() ? "oui" : "non", cle.length() ? "oui" : "non"); }
void loop() {
  static uint32_t t = 0; static bool dort = false; verrou(); lv_timer_handler(); if (millis() - t > 200) { t = millis(); ui_maj(); } console_usb();
  uint32_t i = lv_disp_get_inactive_time(nullptr); bool actif = E.travail == T_IMPRIME || E.travail == T_PAUSE || E.choix_wifi || E.reglage; if (actif) { if (dort) { dort = false; lv_disp_trig_activity(nullptr); luminosite(R.luminosite); } } else if (!dort && R.veille && i > R.veille * 60000u) { dort = true; smartdisplay_lcd_set_backlight(0); } else if (dort && i < 1000) { dort = false; luminosite(R.luminosite); lv_indev_wait_release(lv_indev_get_next(nullptr)); }   // le premier appui réveille, sans rien déclencher
  liberer(); delay(4); }
