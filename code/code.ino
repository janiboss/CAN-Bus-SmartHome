
#include <Arduino.h>
#include <Preferences.h>
#include <esp_system.h>
#include <esp_ota_ops.h>
#include <driver/twai.h>
#include <stddef.h>
#include <stdint.h>


#ifndef FW_VERSION_MAJOR
#define FW_VERSION_MAJOR 1
#endif
#ifndef FW_VERSION_MINOR
#define FW_VERSION_MINOR 0
#endif
#ifndef FW_VERSION_PATCH
#define FW_VERSION_PATCH 0
#endif

namespace cfg {


constexpr gpio_num_t PIN_CAN_TX = GPIO_NUM_3;
constexpr gpio_num_t PIN_CAN_RX = GPIO_NUM_4;
constexpr uint32_t CAN_BITRATE = 125000;


constexpr uint8_t PINS_ID[8] = {13, 14, 17, 18, 33, 1, 2, 38};


constexpr uint8_t ANZAHL_EINGAENGE = 3;
constexpr uint8_t PINS_EINGANG[ANZAHL_EINGAENGE] = {9, 10, 11};

constexpr uint8_t ANZAHL_AUSGAENGE = 2;
constexpr uint8_t PINS_AUSGANG[ANZAHL_AUSGAENGE] = {39, 40};  

constexpr uint8_t PIN_LED = 15;

constexpr uint8_t MAX_REGELN = 32;

constexpr uint32_t SELBSTTEST_FRIST_MS = 60000;  
constexpr uint8_t MAX_UNBESTAETIGTE_STARTS = 3;  
constexpr uint32_t OTA_TIMEOUT_MS = 20000;       

constexpr uint8_t HARDWARE_TYP = 0;

} 



namespace proto {

enum Typ : uint8_t {
  T_RESERVIERT = 0, 
  T_EREIGNIS = 1,  
  T_BEFEHL = 2,    
  T_ANTWORT = 3,    
  T_STATUS = 4,     
  T_KONFIG = 5,     
  T_OTA = 6,        
  T_OTA_DATEN = 7,  
};

constexpr uint8_t ID_PC = 0x00;
constexpr uint8_t ID_ALLE = 0xFF;

inline uint32_t baueId(uint8_t typ, uint8_t absender, uint8_t ziel, uint16_t zusatz) {
  return ((uint32_t)(typ & 0x0F) << 25) | ((uint32_t)absender << 17) | ((uint32_t)ziel << 9) |
         (uint32_t)(zusatz & 0x1FF);
}
inline uint8_t idTyp(uint32_t id) { return (id >> 25) & 0x0F; }
inline uint8_t idAbsender(uint32_t id) { return (id >> 17) & 0xFF; }
inline uint8_t idZiel(uint32_t id) { return (id >> 9) & 0xFF; }
inline uint16_t idZusatz(uint32_t id) { return id & 0x1FF; }


enum Quelle : uint8_t { Q_EINGANG = 1, Q_AUSGANG = 2 };
enum Ereignis : uint8_t {
  E_EIN = 1,
  E_AUS = 2,
  E_KURZ = 3,  
  E_LANG = 4,  
};



enum Befehl : uint8_t {
  B_EIN = 0x01,
  B_AUS = 0x02,
  B_UMSCHALTEN = 0x03,
  B_FOLGEN = 0x04,  
  B_HOCH = 0x05,    
  B_RUNTER = 0x06,  
  B_STOPP = 0x07,   
  B_IDENTIFIZIEREN = 0x20,    
  B_NEUSTART = 0x21,
  B_STATUS_ANFORDERN = 0x22,  
};



enum Ergebnis : uint8_t {
  R_OK = 0,
  R_UNBEKANNT = 1,           
  R_PARAMETER = 2,           
  R_BESETZT = 3,             
  R_NICHT_UNTERSTUETZT = 4,  
  R_SPEICHER = 5,            
  R_PRUEFSUMME = 6,          
  R_ZUSTAND = 7,             
  R_NICHT_GEFUNDEN = 8,      
  R_UNVOLLSTAENDIG = 9,      
};






enum StatusFlag : uint8_t {
  F_ID_UNGUELTIG = 0x01,
  F_ID_DOPPELT = 0x02,
  F_FW_UNBESTAETIGT = 0x04,  
  F_UPDATE_AKTIV = 0x08,
  F_BUSFEHLER = 0x10,        
  F_BUSAUSFALL = 0x20,       
  F_NVS_FEHLER = 0x40,
};


enum KonfigBefehl : uint8_t {
  K_REGEL_SETZEN = 0x01,      
  K_REGEL_LOESCHEN = 0x02,    
  K_REGEL_LESEN = 0x03,       
  K_REGELN_AUFLISTEN = 0x04,  
  K_PARAM_SETZEN = 0x10,      
  K_PARAM_LESEN = 0x11,       
  K_REGEL_DATEN = 0x83,       
  K_PARAM_WERT = 0x91,        
};

constexpr uint8_t BELIEBIG = 0xFF;

enum Parameter : uint8_t {
  P_HEARTBEAT_MS = 1,       
  P_BUSAUSFALL_MS = 2,      
  P_BUSAUSFALL_AKTION = 3,  
  P_ENTPRELL_MS = 4,        
};


enum OtaBefehl : uint8_t {
  O_BEGINN = 0x01,       
  O_BLOCK_START = 0x02,  
  O_BLOCK_ENDE = 0x03,   
  O_ABSCHLUSS = 0x04,    
  O_ABBRUCH = 0x05,
  O_FEHLT = 0x83,        
};
constexpr uint16_t OTA_BLOCKGROESSE = 4096;
constexpr uint16_t OTA_FRAMES_PRO_BLOCK = OTA_BLOCKGROESSE / 8;  

}  




namespace app {

void setup();
void loop();

}  





namespace canbus {

struct Frame {
  uint32_t id;
  uint8_t len;
  uint8_t data[8];
  bool extended;
};

struct Statistik {
  uint32_t gesendet_ok;     
  uint32_t sende_fehler;    
  uint32_t empfangen;
  uint32_t verpasst;        
  uint32_t bus_off_zaehler;
  uint8_t tec, rec;
  bool laeuft;              
  bool fehler_passiv;       
  bool fehler_gesehen;      
};


bool begin(uint32_t bitrate);


void loop();


void setzeAbsender(uint8_t id);
uint8_t absender();


bool senden(uint8_t typ, uint8_t ziel, uint16_t zusatz, const uint8_t *daten, uint8_t len, uint32_t warteMs = 10);


bool empfangen(Frame &f);

const Statistik &statistik();

}  





namespace inputs {


typedef void (*Rueckruf)(uint8_t kanal, bool ein);

void begin(Rueckruf rueckruf);


void loop(uint32_t entprellzeitMs);


uint8_t maske();

}  











namespace outputs {


typedef void (*Rueckruf)(uint8_t kanal, bool ein);


void begin();
void setzeRueckruf(Rueckruf rueckruf);

uint8_t anzahl();



uint8_t ausfuehren(uint8_t befehl, uint8_t kanal);


void sichererZustand();


uint8_t maske();

}  






namespace rules {


struct Regel {
  uint8_t quelle;    
  uint8_t eingang;   
  uint8_t ereignis;  
  uint8_t aktion;    
  uint8_t ausgang;   
  uint8_t parameter; 
};

bool begin();  


uint8_t setzen(uint8_t platz, const Regel &r);
uint8_t loeschen(uint8_t platz);  
bool lesen(uint8_t platz, Regel &r);
uint8_t anzahl();



uint8_t anwenden(uint8_t quelle, uint8_t eingang, uint8_t ereignis);

}  





namespace settings {

bool begin();  


uint32_t lesen(uint8_t schluessel);
bool bekannt(uint8_t schluessel);


uint8_t schreiben(uint8_t schluessel, uint32_t wert);

}  





namespace nodeid {


uint8_t lesen();


inline bool gueltig(uint8_t id) { return id != 0 && id != 255; }

}  










namespace statusled {

enum Muster : uint8_t { OK, BUSPROBLEM, UPDATE, ID_UNGUELTIG };

void begin();
void setzeMuster(Muster m);
void identifizieren(uint8_t sekunden);
void loop();

}  














namespace ota {



void begin();


void loop(bool selbsttestOk);


void verarbeiten(const canbus::Frame &f, uint8_t typ, uint8_t absender, uint16_t zusatz);

bool aktiv();          
bool unbestaetigt();   

}  







uint32_t crc32_update(uint32_t crc, const uint8_t *data, size_t len);


static uint32_t tabelle[256];
static bool tabelle_bereit = false;

static void baue_tabelle() {
  for (uint32_t i = 0; i < 256; i++) {
    uint32_t c = i;
    for (int k = 0; k < 8; k++) c = (c & 1) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
    tabelle[i] = c;
  }
  tabelle_bereit = true;
}

uint32_t crc32_update(uint32_t crc, const uint8_t *data, size_t len) {
  if (!tabelle_bereit) baue_tabelle();
  crc = ~crc;
  for (size_t i = 0; i < len; i++) crc = tabelle[(crc ^ data[i]) & 0xFF] ^ (crc >> 8);
  return ~crc;
}


namespace nodeid {

uint8_t lesen() {
  for (uint8_t i = 0; i < 8; i++) pinMode(cfg::PINS_ID[i], INPUT);
  delay(2);  
  
  uint8_t letztes = 0;
  for (int versuch = 0; versuch < 5; versuch++) {
    uint8_t a = 0, b = 0;
    for (uint8_t i = 0; i < 8; i++)
      if (digitalRead(cfg::PINS_ID[i])) a |= (1 << i);
    delay(5);
    for (uint8_t i = 0; i < 8; i++)
      if (digitalRead(cfg::PINS_ID[i])) b |= (1 << i);
    letztes = b;
    if (a == b) return a;
  }
  return letztes;
}

}  


namespace statusled {

static Muster muster = OK;
static uint32_t identBis = 0;
static bool an = false;

void begin() {
  pinMode(cfg::PIN_LED, OUTPUT);
  digitalWrite(cfg::PIN_LED, LOW);
}

void setzeMuster(Muster m) { muster = m; }

void identifizieren(uint8_t sekunden) { identBis = millis() + (uint32_t)sekunden * 1000; }

static void schreibe(bool ein) {
  if (ein != an) {
    an = ein;
    digitalWrite(cfg::PIN_LED, ein ? HIGH : LOW);
  }
}

void loop() {
  uint32_t t = millis();
  if (identBis && (int32_t)(identBis - t) > 0) return schreibe((t / 100) % 2);
  identBis = 0;
  switch (muster) {
    case ID_UNGUELTIG:
      return schreibe((t / 200) % 2);
    case UPDATE:
      return schreibe((t / 50) % 2);
    case BUSPROBLEM: {
      uint32_t p = t % 2000;
      return schreibe(p < 60 || (p >= 200 && p < 260));
    }
    default:
      return schreibe(t % 2000 < 60);
  }
}

}  


namespace settings {

struct Definition {
  uint8_t schluessel;
  const char *nvsName;  
  uint32_t standard, minimum, maximum;
};


static const Definition DEFS[] = {
    {proto::P_HEARTBEAT_MS, "heartbeat", 5000, 1000, 60000},
    {proto::P_BUSAUSFALL_MS, "busausfall", 30000, 0, 600000},
    {proto::P_BUSAUSFALL_AKTION, "busaktion", 0, 0, 1},
    {proto::P_ENTPRELL_MS, "entprell", 30, 5, 500},
};
static constexpr size_t ANZAHL = sizeof(DEFS) / sizeof(DEFS[0]);

static uint32_t werte[ANZAHL];
static Preferences prefs;
static bool nvsOk = false;

static int index(uint8_t schluessel) {
  for (size_t i = 0; i < ANZAHL; i++)
    if (DEFS[i].schluessel == schluessel) return (int)i;
  return -1;
}

bool begin() {
  for (size_t i = 0; i < ANZAHL; i++) werte[i] = DEFS[i].standard;
  nvsOk = prefs.begin("einstellungen", false);
  if (!nvsOk) return false;
  for (size_t i = 0; i < ANZAHL; i++) {
    uint32_t v = prefs.getUInt(DEFS[i].nvsName, DEFS[i].standard);
    
    bool ok = (v >= DEFS[i].minimum && v <= DEFS[i].maximum) ||
              (DEFS[i].schluessel == proto::P_BUSAUSFALL_MS && v == 0);
    werte[i] = ok ? v : DEFS[i].standard;
  }
  return true;
}

bool bekannt(uint8_t schluessel) { return index(schluessel) >= 0; }

uint32_t lesen(uint8_t schluessel) {
  int i = index(schluessel);
  return i < 0 ? 0 : werte[i];
}

uint8_t schreiben(uint8_t schluessel, uint32_t wert) {
  int i = index(schluessel);
  if (i < 0) return proto::R_UNBEKANNT;
  const Definition &d = DEFS[i];
  bool aus = d.schluessel == proto::P_BUSAUSFALL_MS && wert == 0;
  if (!aus && (wert < d.minimum || wert > d.maximum)) return proto::R_PARAMETER;
  if (!nvsOk || prefs.putUInt(d.nvsName, wert) != sizeof(uint32_t)) return proto::R_SPEICHER;
  werte[i] = wert;
  return proto::R_OK;
}

}  


namespace outputs {

static bool zustand[cfg::ANZAHL_AUSGAENGE];
static Rueckruf rr = nullptr;

void begin() {
  
  
  for (uint8_t i = 0; i < cfg::ANZAHL_AUSGAENGE; i++) {
    digitalWrite(cfg::PINS_AUSGANG[i], LOW);
    pinMode(cfg::PINS_AUSGANG[i], OUTPUT);
    digitalWrite(cfg::PINS_AUSGANG[i], LOW);
    zustand[i] = false;
  }
}

void setzeRueckruf(Rueckruf rueckruf) { rr = rueckruf; }

uint8_t anzahl() { return cfg::ANZAHL_AUSGAENGE; }

static void setze(uint8_t index, bool ein) {
  if (zustand[index] == ein) return;
  zustand[index] = ein;
  digitalWrite(cfg::PINS_AUSGANG[index], ein ? HIGH : LOW);
  if (rr) rr(index + 1, ein);
}

uint8_t ausfuehren(uint8_t befehl, uint8_t kanal) {
  if (befehl == proto::B_HOCH || befehl == proto::B_RUNTER || befehl == proto::B_STOPP)
    return proto::R_NICHT_UNTERSTUETZT;  
  if (befehl != proto::B_EIN && befehl != proto::B_AUS && befehl != proto::B_UMSCHALTEN) return proto::R_UNBEKANNT;
  if (kanal != proto::ID_ALLE && (kanal < 1 || kanal > cfg::ANZAHL_AUSGAENGE)) return proto::R_PARAMETER;
  for (uint8_t i = 0; i < cfg::ANZAHL_AUSGAENGE; i++) {
    if (kanal != proto::ID_ALLE && kanal != i + 1) continue;
    bool neu = befehl == proto::B_EIN ? true : befehl == proto::B_AUS ? false : !zustand[i];
    setze(i, neu);
  }
  return proto::R_OK;
}

void sichererZustand() {
  for (uint8_t i = 0; i < cfg::ANZAHL_AUSGAENGE; i++) setze(i, false);
}

uint8_t maske() {
  uint8_t m = 0;
  for (uint8_t i = 0; i < cfg::ANZAHL_AUSGAENGE; i++)
    if (zustand[i]) m |= (1 << i);
  return m;
}

}  


namespace inputs {

static Rueckruf rr = nullptr;
static bool stabil[cfg::ANZAHL_EINGAENGE];      
static bool roh[cfg::ANZAHL_EINGAENGE];         
static uint32_t seit[cfg::ANZAHL_EINGAENGE];    

void begin(Rueckruf rueckruf) {
  rr = rueckruf;
  for (uint8_t i = 0; i < cfg::ANZAHL_EINGAENGE; i++) {
    pinMode(cfg::PINS_EINGANG[i], INPUT);  
    roh[i] = stabil[i] = digitalRead(cfg::PINS_EINGANG[i]);
    seit[i] = millis();
  }
  
}

void loop(uint32_t entprellzeitMs) {
  uint32_t jetzt = millis();
  for (uint8_t i = 0; i < cfg::ANZAHL_EINGAENGE; i++) {
    bool r = digitalRead(cfg::PINS_EINGANG[i]);
    if (r != roh[i]) {
      roh[i] = r;
      seit[i] = jetzt;  
    } else if (r != stabil[i] && jetzt - seit[i] >= entprellzeitMs) {
      stabil[i] = r;
      if (rr) rr(i + 1, r);
    }
  }
}

uint8_t maske() {
  uint8_t m = 0;
  for (uint8_t i = 0; i < cfg::ANZAHL_EINGAENGE; i++)
    if (stabil[i]) m |= (1 << i);
  return m;
}

}  


namespace rules {


static constexpr uint8_t FORMAT_VERSION = 1;
struct Platz {
  uint8_t belegt;
  Regel r;
};
struct Speicher {
  uint8_t version;
  Platz plaetze[cfg::MAX_REGELN];
};

static Speicher sp;
static Preferences prefs;

static bool speichern() {
  if (!prefs.begin("regeln", false)) return false;
  size_t n = prefs.putBytes("liste", &sp, sizeof(sp));
  prefs.end();
  return n == sizeof(sp);
}

bool begin() {
  memset(&sp, 0, sizeof(sp));
  sp.version = FORMAT_VERSION;
  if (!prefs.begin("regeln", true)) return true;  
  size_t n = prefs.getBytesLength("liste");
  bool ok = true;
  if (n == sizeof(sp)) {
    Speicher tmp;
    prefs.getBytes("liste", &tmp, sizeof(tmp));
    if (tmp.version == FORMAT_VERSION) {
      sp = tmp;
    } else {
      ok = false;  
    }
  } else if (n != 0) {
    ok = false;
  }
  prefs.end();
  return ok;
}

static bool regelGueltig(const Regel &r) {
  bool aktionOk = r.aktion == proto::B_EIN || r.aktion == proto::B_AUS || r.aktion == proto::B_UMSCHALTEN ||
                  r.aktion == proto::B_FOLGEN || r.aktion == proto::B_HOCH || r.aktion == proto::B_RUNTER ||
                  r.aktion == proto::B_STOPP;
  bool ereignisOk = r.ereignis == proto::BELIEBIG || (r.ereignis >= proto::E_EIN && r.ereignis <= proto::E_LANG);
  bool ausgangOk = r.ausgang == proto::ID_ALLE || (r.ausgang >= 1 && r.ausgang <= outputs::anzahl());
  bool eingangOk = r.eingang == proto::BELIEBIG || r.eingang >= 1;
  return aktionOk && ereignisOk && ausgangOk && eingangOk;
}

uint8_t setzen(uint8_t platz, const Regel &r) {
  if (platz >= cfg::MAX_REGELN || !regelGueltig(r)) return proto::R_PARAMETER;
  Platz alt = sp.plaetze[platz];
  sp.plaetze[platz].belegt = 1;
  sp.plaetze[platz].r = r;
  if (!speichern()) {
    sp.plaetze[platz] = alt;
    return proto::R_SPEICHER;
  }
  return proto::R_OK;
}

uint8_t loeschen(uint8_t platz) {
  if (platz != proto::ID_ALLE && platz >= cfg::MAX_REGELN) return proto::R_PARAMETER;
  Speicher alt = sp;
  if (platz == proto::ID_ALLE) {
    for (uint8_t i = 0; i < cfg::MAX_REGELN; i++) sp.plaetze[i].belegt = 0;
  } else {
    if (!sp.plaetze[platz].belegt) return proto::R_NICHT_GEFUNDEN;
    sp.plaetze[platz].belegt = 0;
  }
  if (!speichern()) {
    sp = alt;
    return proto::R_SPEICHER;
  }
  return proto::R_OK;
}

bool lesen(uint8_t platz, Regel &r) {
  if (platz >= cfg::MAX_REGELN || !sp.plaetze[platz].belegt) return false;
  r = sp.plaetze[platz].r;
  return true;
}

uint8_t anzahl() {
  uint8_t n = 0;
  for (uint8_t i = 0; i < cfg::MAX_REGELN; i++)
    if (sp.plaetze[i].belegt) n++;
  return n;
}

uint8_t anwenden(uint8_t quelle, uint8_t eingang, uint8_t ereignis) {
  uint8_t n = 0;
  for (uint8_t i = 0; i < cfg::MAX_REGELN; i++) {
    const Platz &p = sp.plaetze[i];
    if (!p.belegt) continue;
    const Regel &r = p.r;
    if (r.quelle != proto::BELIEBIG && r.quelle != quelle) continue;
    if (r.eingang != proto::BELIEBIG && r.eingang != eingang) continue;
    if (r.ereignis != proto::BELIEBIG && r.ereignis != ereignis) continue;

    uint8_t befehl = r.aktion;
    if (befehl == proto::B_FOLGEN) {
      if (ereignis == proto::E_EIN) befehl = proto::B_EIN;
      else if (ereignis == proto::E_AUS) befehl = proto::B_AUS;
      else continue;  
    }
    uint8_t erg = outputs::ausfuehren(befehl, r.ausgang);
    Serial.printf("Regel %u: Knoten %u Eingang %u Ereignis %u -> Aktion %u an Ausgang %u (%s)\n", i, quelle,
                  eingang, ereignis, r.aktion, r.ausgang, erg == proto::R_OK ? "ok" : "nicht möglich");
    n++;
  }
  return n;
}

}  


namespace canbus {

static Statistik stat = {};
static uint8_t eigeneId = proto::ID_ALLE;
static bool installiert = false;
static uint32_t bitrateGewaehlt = 125000;
static uint32_t letzterVersuch = 0;
static uint32_t letzteStatusAbfrage = 0;

static twai_timing_config_t timingFuer(uint32_t bitrate) {
  twai_timing_config_t t125 = TWAI_TIMING_CONFIG_125KBITS();
  twai_timing_config_t t250 = TWAI_TIMING_CONFIG_250KBITS();
  twai_timing_config_t t500 = TWAI_TIMING_CONFIG_500KBITS();
  if (bitrate == 250000) return t250;
  if (bitrate == 500000) return t500;
  return t125;
}

static bool installieren() {
  twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT(cfg::PIN_CAN_TX, cfg::PIN_CAN_RX, TWAI_MODE_NORMAL);
  g.tx_queue_len = 32;
  g.rx_queue_len = 64;  
  g.alerts_enabled = TWAI_ALERT_BUS_OFF | TWAI_ALERT_BUS_RECOVERED | TWAI_ALERT_ERR_PASS |
                     TWAI_ALERT_ERR_ACTIVE | TWAI_ALERT_TX_SUCCESS | TWAI_ALERT_TX_FAILED |
                     TWAI_ALERT_RX_QUEUE_FULL;
  twai_timing_config_t t = timingFuer(bitrateGewaehlt);
  
  twai_filter_config_t f = TWAI_FILTER_CONFIG_ACCEPT_ALL();
  if (twai_driver_install(&g, &t, &f) != ESP_OK) {
    Serial.println("CAN: Treiber-Installation fehlgeschlagen");
    return false;
  }
  if (twai_start() != ESP_OK) {
    Serial.println("CAN: Start fehlgeschlagen");
    twai_driver_uninstall();
    return false;
  }
  installiert = true;
  stat.laeuft = true;
  return true;
}

bool begin(uint32_t bitrate) {
  bitrateGewaehlt = bitrate;
  letzterVersuch = millis();
  bool ok = installieren();
  if (ok) Serial.printf("CAN: läuft mit %lu kbit/s\n", (unsigned long)(bitrate / 1000));
  return ok;
}

void setzeAbsender(uint8_t id) { eigeneId = id; }
uint8_t absender() { return eigeneId; }

void loop() {
  uint32_t jetzt = millis();
  if (!installiert) {
    
    if (jetzt - letzterVersuch > 5000) {
      letzterVersuch = jetzt;
      installieren();
    }
    return;
  }

  uint32_t alerts = 0;
  if (twai_read_alerts(&alerts, 0) == ESP_OK) {
    if (alerts & TWAI_ALERT_TX_SUCCESS) stat.gesendet_ok++;
    if (alerts & TWAI_ALERT_TX_FAILED) stat.sende_fehler++;
    if (alerts & TWAI_ALERT_RX_QUEUE_FULL) stat.verpasst++;
    if (alerts & TWAI_ALERT_ERR_PASS) {
      stat.fehler_gesehen = true;
      Serial.println("CAN: Error-Passive (viele Fehler, z. B. kein anderer Knoten am Bus)");
    }
    if (alerts & TWAI_ALERT_BUS_OFF) {
      
      stat.bus_off_zaehler++;
      stat.fehler_gesehen = true;
      stat.laeuft = false;
      Serial.println("CAN: BUS-OFF – starte automatische Recovery");
      twai_initiate_recovery();
    }
    if (alerts & TWAI_ALERT_BUS_RECOVERED) {
      Serial.println("CAN: Recovery abgeschlossen, Treiber startet wieder");
      if (twai_start() == ESP_OK) stat.laeuft = true;
    }
  }

  
  if (jetzt - letzteStatusAbfrage >= 1000) {
    letzteStatusAbfrage = jetzt;
    twai_status_info_t s;
    if (twai_get_status_info(&s) == ESP_OK) {
      stat.tec = s.tx_error_counter > 255 ? 255 : s.tx_error_counter;
      stat.rec = s.rx_error_counter > 255 ? 255 : s.rx_error_counter;
      stat.fehler_passiv = s.tx_error_counter >= 128 || s.rx_error_counter >= 128;
      stat.verpasst = s.rx_missed_count;
      stat.laeuft = s.state == TWAI_STATE_RUNNING;
      
      if (s.state == TWAI_STATE_STOPPED) {
        twai_start();
      } else if (s.state == TWAI_STATE_BUS_OFF) {
        twai_initiate_recovery();
      }
    }
  }
}

bool senden(uint8_t typ, uint8_t ziel, uint16_t zusatz, const uint8_t *daten, uint8_t len, uint32_t warteMs) {
  if (!installiert) return false;
  twai_message_t m = {};
  m.extd = 1;
  m.identifier = proto::baueId(typ, eigeneId, ziel, zusatz);
  m.data_length_code = len > 8 ? 8 : len;
  if (daten && len) memcpy(m.data, daten, m.data_length_code);
  if (twai_transmit(&m, pdMS_TO_TICKS(warteMs)) != ESP_OK) {
    stat.sende_fehler++;
    return false;
  }
  return true;
}

bool empfangen(Frame &f) {
  if (!installiert) return false;
  twai_message_t m;
  if (twai_receive(&m, 0) != ESP_OK) return false;
  stat.empfangen++;
  f.id = m.identifier;
  f.extended = m.extd;
  f.len = m.rtr ? 0 : (m.data_length_code > 8 ? 8 : m.data_length_code);
  memcpy(f.data, m.data, 8);
  return true;
}

const Statistik &statistik() { return stat; }

}  




extern "C" bool verifyRollbackLater() { return true; }

namespace ota {

using namespace proto;

struct Empfang {
  bool aktiv = false;
  uint8_t pc = 0;  
  esp_ota_handle_t handle = 0;
  const esp_partition_t *partition = nullptr;
  uint32_t groesse = 0, crcSoll = 0, crcIst = 0, geschrieben = 0;
  uint16_t naechsterBlock = 0;
  uint16_t blockNr = 0, blockLaenge = 0;
  bool blockOffen = false, blockDoppelt = false;
  uint8_t puffer[OTA_BLOCKGROESSE];
  uint8_t empfangen[OTA_FRAMES_PRO_BLOCK / 8];  
  uint32_t letzteAktivitaet = 0;
};

static Empfang e;
static uint32_t neustartUm = 0;
static bool istUnbestaetigt = false;
static uint32_t startZeit = 0;



static void antwort(uint8_t ziel, uint8_t befehl, uint8_t ergebnis, uint16_t zusatz, uint16_t wertA = 0,
                    uint16_t wertB = 0) {
  uint8_t d[8] = {T_OTA, befehl, ergebnis, (uint8_t)wertA, (uint8_t)(wertA >> 8), (uint8_t)wertB,
                  (uint8_t)(wertB >> 8), 0};
  canbus::senden(T_ANTWORT, ziel, zusatz, d, 8, 50);
}

static uint16_t u16(const uint8_t *p) { return p[0] | (p[1] << 8); }
static uint32_t u32(const uint8_t *p) { return p[0] | (p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24); }

static void abbrechen(const char *grund) {
  if (e.aktiv) {
    esp_ota_abort(e.handle);
    Serial.printf("OTA: abgebrochen (%s)\n", grund);
  }
  e.aktiv = false;
  e.blockOffen = false;
}

static uint16_t framesImBlock() { return (e.blockLaenge + 7) / 8; }

static bool frameDa(uint16_t i) { return e.empfangen[i / 8] & (1 << (i % 8)); }



void begin() {
  startZeit = millis();
  const esp_partition_t *laufend = esp_ota_get_running_partition();
  esp_ota_img_states_t st;
  bool idfPending = esp_ota_get_state_partition(laufend, &st) == ESP_OK && st == ESP_OTA_IMG_PENDING_VERIFY;

  
  Preferences p;
  bool markiert = false;
  uint8_t alteSub = 0, starts = 0;
  if (p.begin("ota", false)) {
    markiert = p.getBool("pruefen", false);
    alteSub = p.getUChar("alt", 0);
    starts = p.getUChar("starts", 0);
    if (markiert && laufend->subtype == alteSub) {
      
      Serial.println("OTA: ROLLBACK – die neue Firmware hat den Selbsttest nicht bestanden, alte Firmware läuft");
      p.putBool("pruefen", false);
      markiert = false;
    } else if (markiert) {
      starts++;
      p.putUChar("starts", starts);
    }
    p.end();
  }

  istUnbestaetigt = idfPending || markiert;
  if (istUnbestaetigt) {
    Serial.printf("OTA: neue Firmware in %s, Selbsttest läuft (Start %u)\n", laufend->label, starts);
    if (markiert && starts > cfg::MAX_UNBESTAETIGTE_STARTS) {
      
      const esp_partition_t *alt = esp_ota_get_next_update_partition(nullptr);
      Serial.println("OTA: zu viele Starts ohne Bestätigung – wechsle zur alten Firmware");
      if (esp_ota_set_boot_partition(alt) == ESP_OK) esp_restart();
    }
  }
}



static void bestaetigen() {
  esp_ota_mark_app_valid_cancel_rollback();
  Preferences p;
  if (p.begin("ota", false)) {
    p.putBool("pruefen", false);
    p.putUChar("starts", 0);
    p.end();
  }
  istUnbestaetigt = false;
  Serial.println("OTA: Selbsttest bestanden – neue Firmware ist jetzt bestätigt");
}

static void zurueckrollen() {
  Serial.println("OTA: Selbsttest NICHT bestanden – Rollback auf die alte Firmware");
  esp_ota_mark_app_invalid_rollback_and_reboot();  
  const esp_partition_t *alt = esp_ota_get_next_update_partition(nullptr);
  if (esp_ota_set_boot_partition(alt) == ESP_OK) esp_restart();
}

void loop(bool selbsttestOk) {
  uint32_t jetzt = millis();
  if (istUnbestaetigt) {
    if (selbsttestOk)
      bestaetigen();
    else if (jetzt - startZeit > cfg::SELBSTTEST_FRIST_MS)
      zurueckrollen();
  }
  if (e.aktiv && jetzt - e.letzteAktivitaet > cfg::OTA_TIMEOUT_MS) abbrechen("Zeitüberschreitung");
  if (neustartUm && (int32_t)(jetzt - neustartUm) >= 0) {
    Serial.println("OTA: Neustart in die neue Firmware");
    Serial.flush();
    esp_restart();
  }
}

bool aktiv() { return e.aktiv; }
bool unbestaetigt() { return istUnbestaetigt; }



static void beginn(uint8_t von, uint16_t seq, const uint8_t *d) {
  if (e.aktiv && von != e.pc) return antwort(von, O_BEGINN, R_BESETZT, seq);
  if (e.aktiv) abbrechen("Neubeginn");
  if (istUnbestaetigt) return antwort(von, O_BEGINN, R_ZUSTAND, seq);  
  uint32_t groesse = d[1] | (d[2] << 8) | ((uint32_t)d[3] << 16);
  const esp_partition_t *ziel = esp_ota_get_next_update_partition(nullptr);
  if (!ziel || groesse == 0 || groesse > ziel->size) return antwort(von, O_BEGINN, R_PARAMETER, seq);
  
  if (esp_ota_begin(ziel, OTA_WITH_SEQUENTIAL_WRITES, &e.handle) != ESP_OK)
    return antwort(von, O_BEGINN, R_SPEICHER, seq);
  e.aktiv = true;
  e.pc = von;
  e.partition = ziel;
  e.groesse = groesse;
  e.crcSoll = u32(&d[4]);
  e.crcIst = 0;
  e.geschrieben = 0;
  e.naechsterBlock = 0;
  e.blockOffen = false;
  e.letzteAktivitaet = millis();
  Serial.printf("OTA: Update gestartet, %lu Bytes nach %s\n", (unsigned long)groesse, ziel->label);
  antwort(von, O_BEGINN, R_OK, seq, OTA_BLOCKGROESSE, OTA_FRAMES_PRO_BLOCK);
}

static void blockStart(uint8_t von, uint16_t seq, const uint8_t *d) {
  uint16_t nr = u16(&d[1]), len = u16(&d[3]);
  if (nr < e.naechsterBlock) {
    
    e.blockNr = nr;
    e.blockOffen = true;
    e.blockDoppelt = true;
    return;
  }
  uint32_t rest = e.groesse - e.geschrieben;
  bool letzter = rest <= OTA_BLOCKGROESSE;
  if (nr != e.naechsterBlock || len == 0 || len > OTA_BLOCKGROESSE || (!letzter && len != OTA_BLOCKGROESSE) ||
      (letzter && len != rest))
    return antwort(von, O_BLOCK_START, R_PARAMETER, seq, nr);
  e.blockNr = nr;
  e.blockLaenge = len;
  e.blockOffen = true;
  e.blockDoppelt = false;
  memset(e.empfangen, 0, sizeof(e.empfangen));
}

static void daten(uint16_t index, const canbus::Frame &f) {
  if (!e.blockOffen || e.blockDoppelt || index >= framesImBlock()) return;
  uint16_t ofs = index * 8;
  uint16_t n = e.blockLaenge - ofs < 8 ? e.blockLaenge - ofs : 8;
  if (f.len < n) return;  
  memcpy(&e.puffer[ofs], f.data, n);
  e.empfangen[index / 8] |= (1 << (index % 8));
}

static void blockEnde(uint8_t von, uint16_t seq, const uint8_t *d) {
  uint16_t nr = u16(&d[1]);
  uint32_t crc = u32(&d[3]);
  if (nr < e.naechsterBlock) {
    e.blockOffen = false;
    return antwort(von, O_BLOCK_ENDE, R_OK, seq, nr);
  }
  if (!e.blockOffen || nr != e.blockNr) return antwort(von, O_BLOCK_ENDE, R_ZUSTAND, seq, nr);

  
  uint16_t fehlend = 0, bereiche = 0;
  uint16_t n = framesImBlock();
  for (uint16_t i = 0; i < n;) {
    if (frameDa(i)) {
      i++;
      continue;
    }
    uint16_t start = i;
    while (i < n && !frameDa(i)) i++;
    fehlend += i - start;
    if (bereiche < 16) {
      uint8_t m[8] = {O_FEHLT, (uint8_t)nr, (uint8_t)(nr >> 8), (uint8_t)start, (uint8_t)(start >> 8),
                      (uint8_t)(i - start), (uint8_t)((i - start) >> 8), 0};
      canbus::senden(T_OTA, von, seq, m, 8, 50);
      bereiche++;
    }
  }
  if (fehlend) return antwort(von, O_BLOCK_ENDE, R_UNVOLLSTAENDIG, seq, nr, fehlend);

  if (crc32_update(0, e.puffer, e.blockLaenge) != crc) {
    memset(e.empfangen, 0, sizeof(e.empfangen));  
    return antwort(von, O_BLOCK_ENDE, R_PRUEFSUMME, seq, nr);
  }
  if (esp_ota_write(e.handle, e.puffer, e.blockLaenge) != ESP_OK) {
    abbrechen("Schreibfehler");
    return antwort(von, O_BLOCK_ENDE, R_SPEICHER, seq, nr);
  }
  e.crcIst = crc32_update(e.crcIst, e.puffer, e.blockLaenge);
  e.geschrieben += e.blockLaenge;
  e.naechsterBlock++;
  e.blockOffen = false;
  antwort(von, O_BLOCK_ENDE, R_OK, seq, nr);
}

static void abschluss(uint8_t von, uint16_t seq) {
  if (!e.aktiv) return antwort(von, O_ABSCHLUSS, R_ZUSTAND, seq);
  if (e.geschrieben != e.groesse) return antwort(von, O_ABSCHLUSS, R_UNVOLLSTAENDIG, seq);
  if (e.crcIst != e.crcSoll) {
    abbrechen("Gesamt-CRC falsch");
    return antwort(von, O_ABSCHLUSS, R_PRUEFSUMME, seq);
  }
  e.aktiv = false;
  if (esp_ota_end(e.handle) != ESP_OK) {
    Serial.println("OTA: Image ungültig (esp_ota_end)");
    return antwort(von, O_ABSCHLUSS, R_PRUEFSUMME, seq);
  }
  const esp_partition_t *laufend = esp_ota_get_running_partition();
  
  Preferences p;
  if (p.begin("ota", false)) {
    p.putBool("pruefen", true);
    p.putUChar("alt", laufend->subtype);
    p.putUChar("starts", 0);
    p.end();
  }
  if (esp_ota_set_boot_partition(e.partition) != ESP_OK) {
    if (p.begin("ota", false)) {
      p.putBool("pruefen", false);
      p.end();
    }
    return antwort(von, O_ABSCHLUSS, R_SPEICHER, seq);
  }
  Serial.printf("OTA: Update vollständig (CRC32 %08lX), Neustart …\n", (unsigned long)e.crcIst);
  antwort(von, O_ABSCHLUSS, R_OK, seq);
  neustartUm = millis() + 500;  
}

void verarbeiten(const canbus::Frame &f, uint8_t typ, uint8_t absender, uint16_t zusatz) {
  if (typ == T_OTA_DATEN) {
    if (e.aktiv && absender == e.pc) {
      e.letzteAktivitaet = millis();
      daten(zusatz, f);
    }
    return;
  }
  if (f.len < 1) return;
  if (e.aktiv && absender == e.pc) e.letzteAktivitaet = millis();
  uint8_t befehl = f.data[0];
  if (befehl == O_BEGINN) {
    if (f.len < 8) return antwort(absender, befehl, R_PARAMETER, zusatz);
    return beginn(absender, zusatz, f.data);
  }
  if (!e.aktiv || absender != e.pc) {
    if (befehl == O_ABBRUCH) return antwort(absender, befehl, R_OK, zusatz);
    return antwort(absender, befehl, R_ZUSTAND, zusatz);
  }
  switch (befehl) {
    case O_BLOCK_START:
      if (f.len < 5) return antwort(absender, befehl, R_PARAMETER, zusatz);
      return blockStart(absender, zusatz, f.data);
    case O_BLOCK_ENDE:
      if (f.len < 7) return antwort(absender, befehl, R_PARAMETER, zusatz);
      return blockEnde(absender, zusatz, f.data);
    case O_ABSCHLUSS:
      return abschluss(absender, zusatz);
    case O_ABBRUCH:
      abbrechen("vom PC");
      return antwort(absender, befehl, R_OK, zusatz);
    default:
      return antwort(absender, befehl, R_UNBEKANNT, zusatz);
  }
}

}  


using namespace proto;

namespace app {

static uint8_t meineId = 0;
static bool idGueltig = false;
static bool idDoppelt = false;
static bool nvsFehler = false;
static bool busAusfall = false;
static uint32_t letzterFremderFrame = 0;  
static uint32_t letzterHeartbeat = 0;
static uint32_t heartbeatsGesendet = 0;
static uint32_t okVorHeartbeat = 0;
static bool heartbeatBestaetigt = false;   
static uint32_t letzteDoppelMeldung = 0;
static uint32_t neustartUm = 0;



static void sendeAntwort(uint8_t ziel, uint8_t bezugTyp, uint8_t bezugBefehl, uint8_t ergebnis, uint16_t zusatz,
                         uint8_t d3 = 0, uint8_t d4 = 0) {
  uint8_t d[8] = {bezugTyp, bezugBefehl, ergebnis, d3, d4, 0, 0, 0};
  canbus::senden(T_ANTWORT, ziel, zusatz, d, 8, 20);
}

static uint8_t flags() {
  const canbus::Statistik &s = canbus::statistik();
  uint8_t f = 0;
  if (!idGueltig) f |= F_ID_UNGUELTIG;
  if (idDoppelt) f |= F_ID_DOPPELT;
  if (ota::unbestaetigt()) f |= F_FW_UNBESTAETIGT;
  if (ota::aktiv()) f |= F_UPDATE_AKTIV;
  if (s.fehler_passiv || s.fehler_gesehen) f |= F_BUSFEHLER;
  if (busAusfall) f |= F_BUSAUSFALL;
  if (nvsFehler) f |= F_NVS_FEHLER;
  return f;
}

static void sendeStatus(uint8_t seite) {
  uint8_t d[8];
  if (seite == 0) {
    d[0] = FW_VERSION_MAJOR;
    d[1] = FW_VERSION_MINOR;
    d[2] = FW_VERSION_PATCH;
    d[3] = cfg::HARDWARE_TYP;
    d[4] = outputs::maske();
    d[5] = inputs::maske();
    d[6] = flags();
    d[7] = rules::anzahl();
  } else {
    const canbus::Statistik &s = canbus::statistik();
    uint32_t sek = millis() / 1000;
    d[0] = sek;
    d[1] = sek >> 8;
    d[2] = sek >> 16;
    d[3] = sek >> 24;
    d[4] = s.tec;
    d[5] = s.rec;
    d[6] = s.bus_off_zaehler > 255 ? 255 : s.bus_off_zaehler;
    d[7] = (uint8_t)esp_reset_reason();
  }
  canbus::senden(T_STATUS, ID_ALLE, seite, d, 8, 5);
}

static void sendeEreignis(uint8_t quelle, uint8_t kanal, uint8_t ereignis) {
  uint8_t maske = quelle == Q_EINGANG ? inputs::maske() : outputs::maske();
  uint8_t d[4] = {quelle, kanal, ereignis, maske};
  canbus::senden(T_EREIGNIS, ID_ALLE, 0, d, 4, 20);
}



static void eingangGeaendert(uint8_t kanal, bool ein) {
  uint8_t ereignis = ein ? E_EIN : E_AUS;
  Serial.printf("Eingang %u: %s\n", kanal, ein ? "an" : "aus");
  if (!idGueltig) return;  
  sendeEreignis(Q_EINGANG, kanal, ereignis);
  rules::anwenden(meineId, kanal, ereignis);  
}

static void ausgangGeaendert(uint8_t kanal, bool ein) {
  Serial.printf("Ausgang %u: %s\n", kanal, ein ? "an" : "aus");
  if (idGueltig) sendeEreignis(Q_AUSGANG, kanal, ein ? E_EIN : E_AUS);
}



static void befehl(const canbus::Frame &f, uint8_t von, uint8_t ziel, uint16_t seq) {
  if (f.len < 1) return;
  uint8_t b = f.data[0];
  uint8_t kanal = f.len > 1 ? f.data[1] : ID_ALLE;
  uint8_t erg;
  switch (b) {
    case B_EIN:
    case B_AUS:
    case B_UMSCHALTEN:
    case B_HOCH:
    case B_RUNTER:
    case B_STOPP:
      erg = outputs::ausfuehren(b, kanal);
      break;
    case B_IDENTIFIZIEREN:
      statusled::identifizieren(f.len > 2 && f.data[2] ? f.data[2] : 5);
      erg = R_OK;
      break;
    case B_NEUSTART:
      neustartUm = millis() + 200;
      erg = R_OK;
      break;
    case B_STATUS_ANFORDERN:
      sendeStatus(0);
      sendeStatus(1);
      erg = R_OK;
      break;
    default:
      erg = R_UNBEKANNT;
  }
  
  if (ziel == meineId) sendeAntwort(von, T_BEFEHL, b, erg, seq, outputs::maske());
}



static void sendeRegel(uint8_t an, uint16_t seq, uint8_t platz, const rules::Regel &r) {
  uint8_t d[8] = {K_REGEL_DATEN, platz, r.quelle, r.eingang, r.ereignis, r.aktion, r.ausgang, r.parameter};
  canbus::senden(T_KONFIG, an, seq, d, 8, 50);
}

static void konfig(const canbus::Frame &f, uint8_t von, uint16_t seq) {
  if (f.len < 2) return sendeAntwort(von, T_KONFIG, f.len ? f.data[0] : 0, R_PARAMETER, seq);
  uint8_t k = f.data[0];
  switch (k) {
    case K_REGEL_SETZEN: {
      if (f.len < 8) return sendeAntwort(von, T_KONFIG, k, R_PARAMETER, seq);
      rules::Regel r = {f.data[2], f.data[3], f.data[4], f.data[5], f.data[6], f.data[7]};
      return sendeAntwort(von, T_KONFIG, k, rules::setzen(f.data[1], r), seq, f.data[1]);
    }
    case K_REGEL_LOESCHEN:
      return sendeAntwort(von, T_KONFIG, k, rules::loeschen(f.data[1]), seq, f.data[1]);
    case K_REGEL_LESEN: {
      rules::Regel r;
      if (!rules::lesen(f.data[1], r)) return sendeAntwort(von, T_KONFIG, k, R_NICHT_GEFUNDEN, seq, f.data[1]);
      return sendeRegel(von, seq, f.data[1], r);
    }
    case K_REGELN_AUFLISTEN: {
      uint8_t n = 0;
      for (uint8_t i = 0; i < cfg::MAX_REGELN; i++) {
        rules::Regel r;
        if (rules::lesen(i, r)) {
          sendeRegel(von, seq, i, r);
          n++;
        }
      }
      return sendeAntwort(von, T_KONFIG, k, R_OK, seq, n);
    }
    case K_PARAM_SETZEN: {
      if (f.len < 6) return sendeAntwort(von, T_KONFIG, k, R_PARAMETER, seq);
      uint32_t wert = f.data[2] | (f.data[3] << 8) | ((uint32_t)f.data[4] << 16) | ((uint32_t)f.data[5] << 24);
      return sendeAntwort(von, T_KONFIG, k, settings::schreiben(f.data[1], wert), seq, f.data[1]);
    }
    case K_PARAM_LESEN: {
      if (!settings::bekannt(f.data[1])) return sendeAntwort(von, T_KONFIG, k, R_UNBEKANNT, seq, f.data[1]);
      uint32_t w = settings::lesen(f.data[1]);
      uint8_t d[8] = {K_PARAM_WERT, f.data[1], (uint8_t)w, (uint8_t)(w >> 8), (uint8_t)(w >> 16),
                      (uint8_t)(w >> 24), 0, 0};
      canbus::senden(T_KONFIG, von, seq, d, 8, 20);
      return;
    }
    default:
      return sendeAntwort(von, T_KONFIG, k, R_UNBEKANNT, seq);
  }
}



static void verarbeite(const canbus::Frame &f) {
  if (!f.extended) return;  
  uint8_t typ = idTyp(f.id), von = idAbsender(f.id), ziel = idZiel(f.id);
  uint16_t zusatz = idZusatz(f.id);

  if (von != meineId) letzterFremderFrame = millis();

  
  if (idGueltig && von == meineId) {
    idDoppelt = true;
    if (millis() - letzteDoppelMeldung > 10000) {
      letzteDoppelMeldung = millis();
      Serial.printf("WARNUNG: Ein anderer Knoten benutzt ebenfalls die ID %u!\n", meineId);
    }
    return;
  }
  if (!idGueltig) return;  

  bool anMich = ziel == meineId;
  bool anAlle = ziel == ID_ALLE;
  switch (typ) {
    case T_EREIGNIS:
      if (f.len >= 3 && f.data[0] == Q_EINGANG) rules::anwenden(von, f.data[1], f.data[2]);
      break;
    case T_BEFEHL:
      if (anMich || anAlle) befehl(f, von, ziel, zusatz);
      break;
    case T_KONFIG:
      if (anMich) konfig(f, von, zusatz);
      break;
    case T_OTA:
    case T_OTA_DATEN:
      if (anMich) ota::verarbeiten(f, typ, von, zusatz);
      break;
    default:
      break;  
  }
}



static void busUeberwachen() {
  uint32_t grenze = settings::lesen(P_BUSAUSFALL_MS);
  const canbus::Statistik &s = canbus::statistik();
  bool still = grenze > 0 && millis() - letzterFremderFrame > grenze;
  bool ausfall = still || !s.laeuft;
  if (ausfall && !busAusfall) {
    busAusfall = true;
    Serial.println(still ? "Busausfall: seit langem kein anderer Knoten zu hören" : "Busausfall: CAN-Treiber läuft nicht");
    if (settings::lesen(P_BUSAUSFALL_AKTION) == 1) {
      Serial.println("Busausfall: schalte alle Ausgänge aus (sicherer Zustand)");
      outputs::sichererZustand();
    }
  } else if (!ausfall && busAusfall) {
    busAusfall = false;
    Serial.println("Bus wieder verfügbar");
  }
}



void setup() {
  outputs::begin();  
  statusled::begin();
  Serial.begin(115200);
  delay(50);
  Serial.printf("\nSmartHome-Knoten, Firmware %d.%d.%d\n", FW_VERSION_MAJOR, FW_VERSION_MINOR, FW_VERSION_PATCH);

  nvsFehler = !settings::begin();
  ota::begin();
  if (!rules::begin()) {
    nvsFehler = true;
    Serial.println("Regeln: gespeicherte Daten unlesbar – starte ohne Regeln");
  }

  meineId = nodeid::lesen();
  idGueltig = nodeid::gueltig(meineId);
  if (idGueltig) {
    Serial.printf("Knoten-ID %u (0x%02X), %u Regeln geladen\n", meineId, meineId, rules::anzahl());
  } else {
    Serial.printf("FEHLER: Knoten-ID %u ist ungültig (0 = PC, 255 = alle). DIP-Schalter prüfen!\n", meineId);
    statusled::setzeMuster(statusled::ID_UNGUELTIG);
  }

  outputs::setzeRueckruf(ausgangGeaendert);
  inputs::begin(eingangGeaendert);

  canbus::setzeAbsender(meineId);
  canbus::begin(cfg::CAN_BITRATE);
  letzterFremderFrame = millis();
  letzterHeartbeat = millis() - settings::lesen(P_HEARTBEAT_MS);  
}

void loop() {
  canbus::loop();
  canbus::Frame f;
  for (int i = 0; i < 64 && canbus::empfangen(f); i++) verarbeite(f);

  inputs::loop(settings::lesen(P_ENTPRELL_MS));

  
  uint32_t jetzt = millis();
  if (jetzt - letzterHeartbeat >= settings::lesen(P_HEARTBEAT_MS) + meineId * 3) {
    letzterHeartbeat = jetzt;
    okVorHeartbeat = canbus::statistik().gesendet_ok;
    sendeStatus(0);
    heartbeatsGesendet++;
  }
  
  if (heartbeatsGesendet && canbus::statistik().gesendet_ok > okVorHeartbeat) heartbeatBestaetigt = true;

  busUeberwachen();

  
  bool selbsttestOk = idGueltig && canbus::statistik().laeuft && heartbeatBestaetigt && !nvsFehler;
  ota::loop(selbsttestOk);

  if (idGueltig) {
    const canbus::Statistik &s = canbus::statistik();
    if (ota::aktiv())
      statusled::setzeMuster(statusled::UPDATE);
    else if (busAusfall || s.fehler_passiv || !s.laeuft)
      statusled::setzeMuster(statusled::BUSPROBLEM);
    else
      statusled::setzeMuster(statusled::OK);
  }
  statusled::loop();

  if (neustartUm && (int32_t)(jetzt - neustartUm) >= 0) {
    Serial.println("Neustart auf Anforderung");
    Serial.flush();
    esp_restart();
  }
  delay(1);
}

}  


void setup() {
#if defined(CAN_SIM) && defined(SIM_TEST_DEFEKT)
  abort();
#endif
  app::setup();
}

void loop() { app::loop(); }
