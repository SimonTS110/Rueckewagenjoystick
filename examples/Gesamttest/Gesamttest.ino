// Gesamttest: Xbox-Controller, USB Host Shield und 16 MOSFET-Module
//
// NUR ZUM TESTEN: mit Lampen oder ohne Hydraulikdruck, nicht zum Kranfahren.
//
// Serieller Monitor: 115200 Baud, Zeilenende "Neue Zeile"
//
// Mit Controller (Xbox 360 Kabel, Xbox 360 Funk oder Xbox One Kabel):
//   Gesperrt:    Der Monitor zeigt, welche Funktion du bedienst. Ausgaenge aus.
//   BACK         Ausgaenge freigeben (alles andere loslassen)
//   START        Ausgaenge sperren
//
// Mit der Tastatur (nur solange gesperrt):
//   5 40         Kanal 5 mit 40 % fuer 1 Sekunde
//   0            alles aus und sperren

#include <SPI.h>
#include <util/atomic.h>
#include <XBOXUSB.h>
#undef XBOX_MAX_ENDPOINTS                // jede Klasse hat ihren eigenen Wert
#include <XBOXRECV.h>
#include <XBOXONE.h>

USB Usb;
XBOXUSB kabel360(&Usb);
XBOXRECV funk360(&Usb);
XBOXONE kabelOne(&Usb);

const uint8_t MAX_PROZENT = 40;           // Tastgrad bei vollem Ausschlag
const int TOTZONE = 7500;                 // Sticks, 0..32767
const uint8_t TOTZONE_TRIGGER = 20;       // LT/RT, 0..255
const unsigned long PULS_MS = 1000;       // Dauer beim Test per Tastatur
const unsigned long ANZEIGE_MS = 500;

const uint8_t ANZAHL = 16;
const uint8_t PINS[ANZAHL] = {
  38, 40, 42, 44,                         // linker Stick
  39, 41, 43, 45,                         // rechter Stick
  30, 32, 34, 36,                         // LT RT LB RB
  31, 33, 35, 37                          // A B X Y
};
const char *const NAMEN[ANZAHL] = {
  "Stick L links   Schwenken links",
  "Stick L rechts  Schwenken rechts",
  "Stick L zurueck Knickarm rein",
  "Stick L vor     Knickarm raus",
  "Stick R links   Rotator links",
  "Stick R rechts  Rotator rechts",
  "Stick R zurueck Hauptarm heben",
  "Stick R vor     Hauptarm senken",
  "LT              Zange oeffnen",
  "RT              Zange schliessen",
  "LB              Teleskop ein",
  "RB              Teleskop aus",
  "A               Stuetze links ein",
  "B               Stuetze links aus",
  "X               Stuetze rechts ein",
  "Y               Stuetze rechts aus"
};

// PWM im Timer1-Interrupt: 10 kHz / 100 Schritte = 100 Hz
const uint8_t SCHRITTE = 100;
const uint16_t WACHZEIT = 2000;           // 200 ms ohne loop() -> alles aus
volatile uint8_t *port[ANZAHL];
uint8_t maske[ANZAHL];
volatile uint8_t tastgrad[ANZAHL];        // 0..100 %
volatile uint16_t wach = 0;

uint8_t eingabe[ANZAHL];                  // 0..100 % Ausschlag
uint8_t letzteEingabe[ANZAHL];
bool usbOk = false;
bool frei = false;
bool backVorher = true;
uint8_t controllerVorher = 0;
unsigned long letzteAnzeige = 0;
unsigned long pulsStart = 0;
bool pulsAktiv = false;
char zeile[16];
uint8_t laenge = 0;

ISR(TIMER1_COMPA_vect)
{
  static uint8_t schritt = 0;
  if (++schritt >= SCHRITTE)
    schritt = 0;
  if (wach > 0)
    wach--;
  bool an = wach > 0;
  for (uint8_t i = 0; i < ANZAHL; i++)
  {
    if (an && schritt < tastgrad[i])
      *port[i] |= maske[i];
    else
      *port[i] &= ~maske[i];
  }
}

void setup()
{
  for (uint8_t i = 0; i < ANZAHL; i++)
  {
    digitalWrite(PINS[i], LOW);
    pinMode(PINS[i], OUTPUT);
    port[i] = portOutputRegister(digitalPinToPort(PINS[i]));
    maske[i] = digitalPinToBitMask(PINS[i]);
  }

  Serial.begin(115200);
  Serial.println(F("\r\n=== Gesamttest Rueckewagen ==="));

  usbOk = Usb.Init() != -1;
  if (usbOk)
    Serial.println(F("USB-Shield: OK. Warte auf Controller..."));
  else
    Serial.println(F("USB-Shield: FEHLER. Sitz und Stromversorgung pruefen, dann Reset."));
  Serial.println(F("Tastatur: Kanal(1-16) Prozent(1-100), z.B. 5 40"));

  ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
  {
    TCCR1A = 0;
    TCCR1B = _BV(WGM12) | _BV(CS11);
    TCNT1 = 0;
    OCR1A = 199;
    TIMSK1 = _BV(OCIE1A);
  }
}

void loop()
{
  if (usbOk)
    Usb.Task();
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
  {
    wach = WACHZEIT;
  }

  tastaturLesen();
  if (pulsAktiv && millis() - pulsStart >= PULS_MS)
  {
    allesAus();
    Serial.println(F("  aus"));
  }

  uint8_t typ = controllerTyp();
  if (typ != controllerVorher)
  {
    controllerVorher = typ;
    sperren();
    backVorher = true;
    controllerMelden(typ);
  }
  if (typ == 0)
    return;

  eingabenLesen();
  freigabePruefen();
  if (frei)
    ausgaengeSetzen();
  anzeigen();
}

// ---------- Controller ----------

uint8_t controllerTyp()
{
  if (!usbOk)
    return 0;
  if (kabel360.Xbox360Connected)
    return 1;
  if (funk360.XboxReceiverConnected)
    return funk360.Xbox360Connected[0] ? 2 : 4;
  if (kabelOne.XboxOneConnected)
    return 3;
  return 0;
}

void controllerMelden(uint8_t typ)
{
  switch (typ)
  {
    case 0: Serial.println(F("Controller: getrennt, Ausgaenge gesperrt")); break;
    case 1: Serial.println(F("Controller: Xbox 360 KABEL  -> config.h: CONTROLLER_WIRELESS 0")); break;
    case 2: Serial.println(F("Controller: Xbox 360 FUNK  -> config.h: CONTROLLER_WIRELESS 1")); break;
    case 3: Serial.println(F("Controller: Xbox ONE KABEL  -> Hauptprogramm kann den noch nicht")); break;
    case 4: Serial.println(F("Funkempfaenger erkannt, Controller noch nicht verbunden")); break;
  }
  if (typ >= 1 && typ <= 3)
    Serial.println(F("Gesperrt. Jede Taste ausprobieren, dann BACK = Ausgaenge frei, START = sperren"));
}

int taste(ButtonEnum b)
{
  switch (controllerVorher)
  {
    case 1: return kabel360.getButtonPress(b);
    case 2: return funk360.getButtonPress(b);
    case 3: return kabelOne.getButtonPress(b);
  }
  return 0;
}

int stick(AnalogHatEnum a)
{
  switch (controllerVorher)
  {
    case 1: return kabel360.getAnalogHat(a);
    case 2: return funk360.getAnalogHat(a);
    case 3: return kabelOne.getAnalogHat(a);
  }
  return 0;
}

void stickLesen(AnalogHatEnum a, uint8_t kanalMinus, uint8_t kanalPlus)
{
  long wert = stick(a);
  long betrag = wert < 0 ? -wert : wert;
  uint8_t prozent = 0;
  if (betrag > TOTZONE)
    prozent = min((betrag - TOTZONE) * 100 / (32767L - TOTZONE), 100L);
  eingabe[kanalMinus] = wert < 0 ? prozent : 0;
  eingabe[kanalPlus] = wert > 0 ? prozent : 0;
}

uint8_t triggerLesen(ButtonEnum b)
{
  int wert = taste(b);
  if (controllerVorher == 3)              // Xbox One liefert 0..1023
    wert /= 4;
  if (wert <= TOTZONE_TRIGGER)
    return 0;
  return (long)(wert - TOTZONE_TRIGGER) * 100 / (255 - TOTZONE_TRIGGER);
}

void eingabenLesen()
{
  stickLesen(LeftHatX, 0, 1);
  stickLesen(LeftHatY, 2, 3);
  stickLesen(RightHatX, 4, 5);
  stickLesen(RightHatY, 6, 7);
  eingabe[8] = triggerLesen(LT);
  eingabe[9] = triggerLesen(RT);
  eingabe[10] = taste(LB) ? 100 : 0;
  eingabe[11] = taste(RB) ? 100 : 0;
  eingabe[12] = taste(A) ? 100 : 0;
  eingabe[13] = taste(B) ? 100 : 0;
  eingabe[14] = taste(X) ? 100 : 0;
  eingabe[15] = taste(Y) ? 100 : 0;
}

void freigabePruefen()
{
  if (taste(START))
  {
    if (frei)
      Serial.println(F("START: gesperrt"));
    sperren();
  }

  bool back = taste(BACK);
  bool gedrueckt = back && !backVorher;
  backVorher = back;
  if (!gedrueckt || frei || taste(START))
    return;

  for (uint8_t i = 0; i < ANZAHL; i++)
  {
    if (eingabe[i] > 0)
    {
      Serial.println(F("BACK: nicht frei, erst alles loslassen"));
      return;
    }
  }
  allesAus();
  frei = true;
  Serial.println(F("BACK: Ausgaenge FREI"));
}

// ---------- Ausgaenge ----------

void allesAus()
{
  pulsAktiv = false;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
  {
    for (uint8_t i = 0; i < ANZAHL; i++)
      tastgrad[i] = 0;
  }
}

void sperren()
{
  if (frei)
    allesAus();
  frei = false;
}

void ausgaengeSetzen()
{
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
  {
    for (uint8_t i = 0; i < ANZAHL; i++)
    {
      uint8_t gegen = i ^ 1;              // Gegenrichtung: 0/1, 2/3, ...
      if (eingabe[i] > 0 && eingabe[gegen] == 0)
        tastgrad[i] = max((int)eingabe[i] * MAX_PROZENT / 100, 1);
      else
        tastgrad[i] = 0;
    }
  }
}

// ---------- Monitor ----------

void kanalAusgeben(uint8_t i, uint8_t prozent)
{
  Serial.print(F("Kanal "));
  Serial.print(i + 1);
  Serial.print(F("  Pin "));
  Serial.print(PINS[i]);
  Serial.print(F("  "));
  Serial.print(NAMEN[i]);
  Serial.print(F("  "));
  Serial.print(prozent);
  Serial.print(F(" %"));
}

void anzeigen()
{
  // Sofort bei neuer oder losgelassener Eingabe, sonst alle 500 ms
  bool aktiv = false;
  bool neu = false;
  for (uint8_t i = 0; i < ANZAHL; i++)
  {
    if (eingabe[i] > 0)
      aktiv = true;
    if ((eingabe[i] > 0) != (letzteEingabe[i] > 0))
      neu = true;
  }
  if (!neu && !(aktiv && millis() - letzteAnzeige >= ANZEIGE_MS))
    return;
  letzteAnzeige = millis();

  for (uint8_t i = 0; i < ANZAHL; i++)
  {
    letzteEingabe[i] = eingabe[i];
    if (eingabe[i] == 0)
      continue;
    kanalAusgeben(i, frei ? tastgrad[i] : eingabe[i]);
    if (!frei)
      Serial.println(F(" Ausschlag (gesperrt)"));
    else if (tastgrad[i] == 0)
      Serial.println(F("  beide Richtungen = aus"));
    else
      Serial.println(F("  AN"));
  }
}

void tastaturLesen()
{
  while (Serial.available())
  {
    char c = Serial.read();
    if (c == '\r')
      continue;
    if (c == '\n')
    {
      zeile[laenge] = '\0';
      laenge = 0;
      befehlAusfuehren();
    }
    else if (laenge < sizeof(zeile) - 1)
    {
      zeile[laenge++] = c;
    }
  }
}

void befehlAusfuehren()
{
  int kanal = 0;
  int prozent = 0;
  int gelesen = sscanf(zeile, "%d %d", &kanal, &prozent);
  bool warFrei = frei;

  allesAus();
  frei = false;

  if (gelesen != 2 || kanal < 1 || kanal > ANZAHL || prozent < 1 || prozent > 100)
  {
    Serial.println(F("Alles aus, gesperrt. Eingabe: Kanal(1-16) Prozent(1-100), z.B. 5 40"));
    return;
  }
  if (warFrei)
  {
    Serial.println(F("Controller war frei, jetzt gesperrt. Eingabe wiederholen"));
    return;
  }

  kanalAusgeben(kanal - 1, prozent);
  Serial.println(F("  AN"));
  tastgrad[kanal - 1] = prozent;
  pulsStart = millis();
  pulsAktiv = true;
}
