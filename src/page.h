// Page web de réglage, ouverte depuis un ordinateur. La clé enregistrée n'est jamais renvoyée au navigateur.
#pragma once
static const char PAGE[] PROGMEM = R"HTML(<!doctype html><html lang="fr"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Régler l'écran</title><style>
*{box-sizing:border-box}body{margin:0;min-height:100vh;display:grid;place-items:center;padding:24px;background:#0a0e17;color:#e8eef9;font:16px/1.5 system-ui,sans-serif}
main{width:100%;max-width:460px;background:#151d2e;border:1px solid #24314c;border-radius:22px;padding:28px}h1{margin:0 0 4px;font-size:24px}p,small{color:#8b9ab8}p{margin:0 0 20px}
label{display:block;margin:18px 0 6px;font-weight:600}input:not([type=checkbox]),select{width:100%;padding:13px 14px;border:1px solid #33456b;border-radius:12px;background:#1e2940;color:inherit;font:inherit}
input:focus-visible,button:focus-visible{outline:2px solid #3dd6c6;outline-offset:2px}h2{margin:28px 0 0;font-size:18px;color:#3dd6c6}#autre{margin-top:10px}#re{margin-top:10px;padding:10px;background:#1e2940;color:#e8eef9;font-size:15px}[hidden]{display:none!important}#code{font-size:24px;letter-spacing:.2em}.c{display:flex;gap:10px;align-items:center;font-weight:400;margin-top:12px}
button{width:100%;margin-top:24px;padding:14px;border:0;border-radius:14px;background:#3dd6c6;color:#0a0e17;font:600 17px system-ui,sans-serif;cursor:pointer}button:disabled{opacity:.5}#m{margin:18px 0 0;min-height:24px}.ok{color:#3ddc97}.non{color:#ff6b7d}
</style></head><body><main><h1>Régler l'écran</h1><p>Ces réglages restent dans la mémoire de l'écran.</p><form id="f">
<div id="lan" hidden><label for="code">Code affiché sur l'écran</label><input id="code" name="code" inputmode="numeric" autocomplete="off" maxlength="7"></div>
<div id="ap" hidden><h2>Ton Wi-Fi</h2><label for="r">Réseau</label><select id="r"><option value="">Recherche…</option></select><input id="autre" placeholder="Nom du réseau" maxlength="32" aria-label="Nom du réseau" hidden><button type="button" id="re">Relire la liste</button>
<label for="p">Mot de passe du Wi-Fi</label><input id="p" name="passe" type="password" maxlength="63" autocomplete="off"><label class="c"><input type="checkbox" id="voir"> Afficher le mot de passe</label></div>
<h2>Ton imprimante</h2>
<label for="a">Adresse de l'imprimante</label><input id="a" name="adresse" value="%ADRESSE%" placeholder="192.168.1.20" autocomplete="off" spellcheck="false"><label for="o">Port</label><input id="o" name="port" value="%PORT%" inputmode="numeric" maxlength="5"><small>80 si tu passes par Fluidd ou Mainsail, 7125 pour Moonraker en direct.</small>
<label for="k">Clé d'API</label><input id="k" name="cle" type="password" autocomplete="off" spellcheck="false"><small><span>%CLE%</span> <span>Dans Fluidd, elle se trouve dans les paramètres, partie Authentification.</span></small>
<label class="c"><input type="checkbox" name="sans" value="1"> Mon imprimante ne demande pas de clé</label><button>Enregistrer et connecter</button></form><p id="m" role="status"></p></main><script>
const LG=%LANG%,D={"Régler l'écran":["Set up the screen","Display einrichten","Configurar la pantalla","Configura lo schermo"],
"Ces réglages restent dans la mémoire de l'écran.":["These settings stay in the screen's memory.","Diese Einstellungen bleiben im Display gespeichert.","Estos ajustes se quedan en la memoria de la pantalla.","Queste impostazioni restano nella memoria dello schermo."],
"Code affiché sur l'écran":["Code shown on the screen","Code auf dem Display","Código que muestra la pantalla","Codice mostrato sullo schermo"],
"Ton Wi-Fi":["Your Wi-Fi","Dein WLAN","Tu Wi-Fi","Il tuo Wi-Fi"],
"Réseau":["Network","Netzwerk","Red","Rete"],
"Recherche…":["Searching…","Suche…","Buscando…","Ricerca…"],
"Nom du réseau":["Network name","Netzwerkname","Nombre de la red","Nome della rete"],
"Relire la liste":["Refresh the list","Liste aktualisieren","Actualizar la lista","Aggiorna l'elenco"],
"Autre réseau…":["Other network…","Anderes Netzwerk…","Otra red…","Altra rete…"],
"Mot de passe du Wi-Fi":["Wi-Fi password","WLAN-Passwort","Contraseña del Wi-Fi","Password del Wi-Fi"],
"Afficher le mot de passe":["Show password","Passwort anzeigen","Mostrar la contraseña","Mostra la password"],
"Ton imprimante":["Your printer","Dein Drucker","Tu impresora","La tua stampante"],
"Adresse de l'imprimante":["Printer address","Adresse des Druckers","Dirección de la impresora","Indirizzo della stampante"],
"Port":["Port","Port","Puerto","Porta"],
"80 si tu passes par Fluidd ou Mainsail, 7125 pour Moonraker en direct.":["80 through Fluidd or Mainsail, 7125 for Moonraker directly.","80 über Fluidd oder Mainsail, 7125 für Moonraker direkt.","80 a través de Fluidd o Mainsail, 7125 para Moonraker directo.","80 tramite Fluidd o Mainsail, 7125 per Moonraker diretto."],
"Clé d'API":["API key","API-Schlüssel","Clave API","Chiave API"],
"Une clé est enregistrée. Laisse vide pour la garder.":["A key is saved. Leave empty to keep it.","Ein Schlüssel ist gespeichert. Leer lassen, um ihn zu behalten.","Hay una clave guardada. Déjalo vacío para conservarla.","Una chiave è salvata. Lascia vuoto per mantenerla."],
"Aucune clé enregistrée.":["No key saved.","Kein Schlüssel gespeichert.","Ninguna clave guardada.","Nessuna chiave salvata."],
"Dans Fluidd, elle se trouve dans les paramètres, partie Authentification.":["In Fluidd, it is in the settings, under Authentication.","In Fluidd steht er in den Einstellungen unter Authentifizierung.","En Fluidd está en los ajustes, sección Autenticación.","In Fluidd si trova nelle impostazioni, sezione Autenticazione."],
"Mon imprimante ne demande pas de clé":["My printer needs no key","Mein Drucker braucht keinen Schlüssel","Mi impresora no pide clave","La mia stampante non richiede una chiave"],
"Enregistrer et connecter":["Save and connect","Speichern und verbinden","Guardar y conectar","Salva e collega"],
"Envoi…":["Sending…","Senden…","Enviando…","Invio…"],
"Wi-Fi relié. Connexion à l'imprimante…":["Wi-Fi connected. Connecting to the printer…","WLAN verbunden. Verbindung zum Drucker…","Wi-Fi conectado. Conectando con la impresora…","Wi-Fi collegato. Connessione alla stampante…"],
"L'écran a changé de Wi-Fi : regarde le résultat affiché dessus.":["The screen has switched Wi-Fi: check the result shown on it.","Das Display hat das WLAN gewechselt: Das Ergebnis steht dort.","La pantalla ha cambiado de Wi-Fi: mira el resultado en ella.","Lo schermo ha cambiato Wi-Fi: guarda il risultato lì."],
"Connexion au Wi-Fi impossible. Vérifie le mot de passe.":["Could not connect to Wi-Fi. Check the password.","WLAN-Verbindung nicht möglich. Prüfe das Passwort.","No se pudo conectar al Wi-Fi. Comprueba la contraseña.","Connessione al Wi-Fi impossibile. Controlla la password."],
"C'est relié ! Tu peux fermer cette page.":["Connected! You can close this page.","Verbunden! Du kannst diese Seite schließen.","¡Conectado! Puedes cerrar esta página.","Collegato! Puoi chiudere questa pagina."],
"L'imprimante refuse cette clé.":["The printer refuses this key.","Der Drucker lehnt diesen Schlüssel ab.","La impresora rechaza esta clave.","La stampante rifiuta questa chiave."],
"Wi-Fi relié ! La suite est affichée sur l'écran.":["Wi-Fi connected! The next step is on the screen.","WLAN verbunden! Weiter geht es am Display.","¡Wi-Fi conectado! Sigue en la pantalla.","Wi-Fi collegato! Continua sullo schermo."],
"L'imprimante ne répond pas. Vérifie l'adresse et qu'elle est allumée.":["The printer is not answering. Check the address and that it is on.","Der Drucker antwortet nicht. Prüfe die Adresse und ob er an ist.","La impresora no responde. Comprueba la dirección y que esté encendida.","La stampante non risponde. Controlla l'indirizzo e che sia accesa."],
"L'écran ne répond plus. Regarde ce qu'il affiche.":["The screen stopped answering. Check what it shows.","Das Display antwortet nicht mehr. Sieh nach, was es anzeigt.","La pantalla ya no responde. Mira lo que muestra.","Lo schermo non risponde più. Guarda cosa mostra."],
"Ce code n'est pas le bon : regarde celui affiché sur l'écran.":["Wrong code: check the one shown on the screen.","Falscher Code: Sieh auf dem Display nach.","Código incorrecto: mira el que muestra la pantalla.","Codice errato: guarda quello sullo schermo."],
"Choisis un réseau Wi-Fi.":["Choose a Wi-Fi network.","Wähle ein WLAN.","Elige una red Wi-Fi.","Scegli una rete Wi-Fi."],
"Le mot de passe du Wi-Fi doit avoir de 8 à 63 caractères.":["The Wi-Fi password must have 8 to 63 characters.","Das WLAN-Passwort muss 8 bis 63 Zeichen haben.","La contraseña del Wi-Fi debe tener de 8 a 63 caracteres.","La password del Wi-Fi deve avere da 8 a 63 caratteri."],
"Enregistré. Connexion à l'imprimante…":["Saved. Connecting to the printer…","Gespeichert. Verbindung zum Drucker…","Guardado. Conectando con la impresora…","Salvato. Connessione alla stampante…"],
"Le port n'est pas valable.":["The port is not valid.","Der Port ist ungültig.","El puerto no es válido.","La porta non è valida."],
"L'adresse n'est pas valable.":["The address is not valid.","Die Adresse ist ungültig.","La dirección no es válida.","L'indirizzo non è valido."],
"La clé est trop longue.":["The key is too long.","Der Schlüssel ist zu lang.","La clave es demasiado larga.","La chiave è troppo lunga."],
"La clé contient un caractère inattendu.":["The key contains an unexpected character.","Der Schlüssel enthält ein unerwartetes Zeichen.","La clave contiene un carácter inesperado.","La chiave contiene un carattere inatteso."]},T=x=>LG&&D[x]?D[x][LG-1]:x;
if(LG){document.documentElement.lang=['fr','en','de','es','it'][LG];const w=document.createTreeWalker(document.documentElement,NodeFilter.SHOW_TEXT);for(let n;n=w.nextNode();){const k=n.data.trim();if(D[k])n.data=n.data.replace(k,()=>T(k))}for(const e of document.querySelectorAll('[placeholder]')){e.placeholder=T(e.placeholder);if(e.ariaLabel)e.ariaLabel=T(e.ariaLabel)}}
const $=i=>document.getElementById(i),f=$('f'),m=$('m'),b=f.querySelector('button:not([type])'),ap='%MODE%'=='ap',dire=(t,c)=>{m.textContent=T(t);m.className=c||''},pause=t=>new Promise(r=>setTimeout(r,t));
$(ap?'ap':'lan').hidden=false;if(!ap){$('code').required=true;$('a').required=true;$('code').value=location.hash.slice(1,7);history.replaceState(0,'','/')}
async function liste(q){const r=$('r');try{for(let i=0;i<15;i++){const d=await(await fetch('/reseaux'+(q&&!i?'?relire=1':''))).json();if(!d.cherche&&d.noms.length){const v=r.value;r.replaceChildren(...d.noms.map(n=>new Option(n,n)),new Option(T('Autre réseau…'),'\u0000'));if(d.noms.includes(v))r.value=v;break}await pause(1500)}}catch(x){}if(r.options.length==1&&!r.value)r.replaceChildren(new Option(T('Autre réseau…'),'\u0000'));r.onchange()}
$('r').onchange=()=>{$('autre').hidden=$('r').value!='\u0000'};$('re').onclick=()=>liste(1);$('voir').onchange=e=>{$('p').type=e.target.checked?'text':'password'};if(ap)liste();
f.onsubmit=async e=>{e.preventDefault();b.disabled=true;dire("Envoi…");const d=new URLSearchParams(new FormData(f));if(ap)d.set('reseau',$('r').value=='\u0000'?$('autre').value:$('r').value);
try{const r=await fetch('/regler',{method:'POST',body:d}),t=await r.text();dire(t,r.ok?'':'non');if(r.ok){let s={},perdu=0;for(let i=0;i<32;i++){await pause(1000);try{s=await(await fetch('/etat')).json();perdu=0}catch(x){if(++perdu>3)break}
if(s.wifi==3||(s.wifi==2&&(s.lien==2||s.lien==3||(ap&&!d.get('adresse')))))break;if(s.wifi==2)dire("Wi-Fi relié. Connexion à l'imprimante…")}
perdu>3?dire("L'écran a changé de Wi-Fi : regarde le résultat affiché dessus."):s.wifi==3?dire("Connexion au Wi-Fi impossible. Vérifie le mot de passe.",'non'):s.lien==3?dire("C'est relié ! Tu peux fermer cette page.",'ok'):s.lien==2?dire("L'imprimante refuse cette clé.",'non'):ap&&s.wifi==2&&!d.get('adresse')?dire("Wi-Fi relié ! La suite est affichée sur l'écran.",'ok'):dire("L'imprimante ne répond pas. Vérifie l'adresse et qu'elle est allumée.",'non')}}catch(x){dire("L'écran ne répond plus. Regarde ce qu'il affiche.",'non')}b.disabled=false}
</script></body></html>)HTML";
