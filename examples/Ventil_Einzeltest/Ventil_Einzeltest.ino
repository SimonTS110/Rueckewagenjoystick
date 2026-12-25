// Einzeltest der 16 MOSFET-Module am Arduino Mega
//
// HIGH = Spule an. Kanaele in 4er-Gruppen wie verdrahtet:
//   Kanal  1- 4 = Pin 38 40 42 44   linker Stick
//   Kanal  5- 8 = Pin 39 41 43 45   rechter Stick
//   Kanal  9-12 = Pin 30 32 34 36   Zange, Teleskop
//   Kanal 13-16 = Pin 31 33 35 37   Stuetzen
// Pins 50-53 bleiben frei: SPI fuer das USB Host Shield.
//
// Serial Monitor: 115200 Baud, Zeilenende "Neue Zeile"
//   5 40   -> Kanal 5 mit 40 % fuer 1 Sekunde
//   0      -> alles aus (jede ungueltige Eingabe ebenso)
//
// Es ist immer hoechstens ein Kanal an, und er schaltet selbst wieder ab.

const uint8_t PINS[] = {
  38, 40, 42, 44,
  39, 41, 43, 45,
  30, 32, 34, 36,
  31, 33, 35, 37
};
const uint8_t ANZAHL = sizeof(PINS);
const unsigned long PULS_MS = 1000;       // Einschaltdauer pro Befehl
const unsigned long PERIODE_US = 10000;   // 10 ms = 100 Hz PWM

int aktiverPin = -1;                      // -1 = alles aus
unsigned long einschaltdauerUs = 0;
unsigned long startMs = 0;
unsigned long periodeStartUs = 0;

char zeile[16];
uint8_t laenge = 0;

void allesAus()
{
  aktiverPin = -1;
  for (uint8_t i = 0; i < ANZAHL; i++)
    digitalWrite(PINS[i], LOW);
}

void befehlAusfuehren()
{
  int kanal = 0;
  int prozent = 0;
  int gelesen = sscanf(zeile, "%d %d", &kanal, &prozent);

  allesAus();

  if (gelesen != 2 || kanal < 1 || kanal > ANZAHL || prozent < 1 || prozent > 100)
  {
    Serial.println(F("Alles aus. Eingabe: Kanal(1-16) Prozent(1-100), z.B. 5 40"));
    return;
  }

  int pin = PINS[kanal - 1];
  Serial.print(F("Kanal "));
  Serial.print(kanal);
  Serial.print(F(" / Pin "));
  Serial.print(pin);
  Serial.print(F(" / "));
  Serial.print(prozent);
  Serial.println(F(" %"));

  einschaltdauerUs = PERIODE_US / 100 * prozent;
  startMs = millis();
  periodeStartUs = micros();
  aktiverPin = pin;
}

void setup()
{
  for (uint8_t i = 0; i < ANZAHL; i++)
  {
    digitalWrite(PINS[i], LOW);
    pinMode(PINS[i], OUTPUT);
  }
  Serial.begin(115200);
  Serial.println(F("Einzeltest bereit. Eingabe: Kanal(1-16) Prozent(1-100), z.B. 5 40"));
}

void loop()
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

  if (aktiverPin < 0)
    return;

  if (millis() - startMs >= PULS_MS)
  {
    allesAus();
    Serial.println(F("aus"));
    return;
  }

  unsigned long phase = micros() - periodeStartUs;
  if (phase >= PERIODE_US)
  {
    periodeStartUs += PERIODE_US;
    phase -= PERIODE_US;
  }
  digitalWrite(aktiverPin, phase < einschaltdauerUs ? HIGH : LOW);
}
