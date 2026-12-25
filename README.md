# Rueckewagenjoystick
Hydraulischer Kran Steuerung mit Xbox Controller / Hydraulic Crane Control with Xbox Controller

_Last updated: 2026-12-25_

## Deutsch

### Übersicht
Dieses Projekt ermöglicht die Steuerung eines hydraulischen Krans mit einem Xbox Controller, der über ein USB Host Shield an einen Arduino Mega 2560 angeschlossen ist.

**Features:**
- 12 PWM Ausgänge (200Hz) für proportionale Hydrauliksteuerung
- 4 digitale Ausgänge für Ein/Aus-Funktionen
- Xbox Controller Unterstützung via USB Host Shield
- Software-Stopp mit Verriegelung (START sperrt, BACK gibt frei)
- Totzone für Analog-Sticks
- Detaillierte Dokumentation und Beispiele

### Hardware-Anforderungen (Arduino Mega 2560)
- Arduino Mega 2560 (Dieses Projekt ist nur für den Mega 2560 ausgelegt)
- USB Host Shield 2.0 (kompatibel mit Mega via ICSP)
- Xbox Controller (USB)
- 12x PWM MOSFET Modules für Proportionalventile
- 4x Digital MOSFET Modules für Schaltfunktionen
- Externe Stromversorgung für MOSFETs

### Software-Anforderungen
- Arduino IDE (1.8.x oder höher) oder alternative: PlatformIO / Arduino CLI
- USB Host Shield Library 2.0 (über Library Manager) oder passende PlatformIO-Bibliothek

### Installation

#### 1. Arduino IDE installieren
Laden Sie die Arduino IDE von [arduino.cc](https://www.arduino.cc/en/software) herunter und installieren Sie sie.

#### 2. USB Host Shield Library installieren
1. Öffnen Sie Arduino IDE (oder nutzen Sie PlatformIO)
2. In Arduino IDE: `Sketch → Bibliothek einbinden → Bibliotheken verwalten`
3. Suchen Sie nach "USB Host Shield Library 2.0" und installieren Sie sie (Autor: Oleg Mazurov)
4. Bei PlatformIO: fügen Sie die entsprechende Library in `platformio.ini` hinzu

#### 3. Sketch hochladen
1. Öffnen Sie `Rueckewagenjoystick.ino` in Arduino IDE oder in Ihrem PlatformIO-Projekt
2. Wählen Sie Board: `Arduino Mega or Mega 2560`
3. Wählen Sie den richtigen COM-Port
4. Klicken Sie auf "Hochladen"

### Verkabelung
Detaillierte Verkabelungsanweisungen finden Sie in [WIRING.md](WIRING.md). Beispiele finden Sie auch unter [examples/SimpleTest](examples/SimpleTest).

### Verwendung
1. Schließen Sie das USB Host Shield an den Arduino Mega an
2. Laden Sie den Sketch hoch
3. Verbinden Sie den Xbox Controller mit dem USB Host Shield
4. Öffnen Sie den Seriellen Monitor (115200 Baud) zur Diagnose
5. Warten Sie auf "Controller connected", dann alle Bedienelemente loslassen und BACK drücken
6. Steuern Sie den Kran mit dem Controller

**Controller Layout** (Pins siehe [WIRING.md](WIRING.md)):
- **Linker / rechter Stick**: 4 Kranfunktionen, proportional
- **LT/RT**: 5. Kranfunktion, proportional
- **LB/RB**: 6. Kranfunktion, mit Rampe
- **A/B/X/Y**: Stützen
- **BACK**: Freigeben (nur wenn alles losgelassen ist)
- **START**: Stopp, bleibt gesperrt bis BACK

### Sicherheitshinweise
⚠️ **WICHTIG:**
- Testen Sie das System ohne Last, bevor Sie es mit Hydraulik verbinden
- Implementieren Sie zusätzliche Hardware-Sicherungen
- Die START-Taste ist nur ein Software-Stopp und ersetzt keinen Hardware-Not-Aus in der 12-V-Versorgung der Spulen
- Verwenden Sie immer eine separate Stromversorgung für MOSFETs
- Stellen Sie sicher, dass alle Massen verbunden sind

### Konfiguration
Alle Einstellungen stehen in `config.h`:
- `CONTROLLER_WIRELESS` - 0 = Kabel-Controller, 1 = Funk mit USB-Empfänger
- `PIN_...` - Pinbelegung
- `INVERT_...` - Richtung einer Funktion tauschen
- `MIN_PWM_PERCENT` / `MAX_PWM_PERCENT` - Tastgrad am Anfang und Ende des Stickwegs. MAX steht zur Inbetriebnahme auf 50 %
- `RAMP_UP_MS` / `RAMP_DOWN_MS` - Rampen
- `STICK_DEADZONE` - Totzone (Standard: 7500)
- `PWM_FREQUENCY` - PWM-Frequenz (Standard: 200 Hz)

### Fehlerbehebung
- **"USB Host Shield initialization failed"**: Überprüfen Sie USB Host Shield Verbindung
- **"Waiting for Xbox Controller"**: Controller anschließen und einschalten
- **Keine Ausgaben**: Überprüfen Sie MOSFET Verkabelung und Stromversorgung

---

## English

### Overview
This project enables control of a hydraulic crane using an Xbox Controller connected to an Arduino Mega 2560 via a USB Host Shield.

**Features:**
- 12 PWM outputs (200Hz) for proportional hydraulic control
- 4 digital outputs for on/off functions
- Xbox Controller support via USB Host Shield
- Latching software stop (START locks, BACK unlocks)
- Dead zone for analog sticks
- Detailed documentation and examples

### Hardware Requirements
- Arduino Mega 2560
- USB Host Shield 2.0
- Xbox Controller (USB)
- 12x PWM MOSFET Modules for proportional valves
- 4x Digital MOSFET Modules for switching functions
- External power supply for MOSFETs

### Software Requirements
- Arduino IDE (1.8.x or higher)
- USB Host Shield Library 2.0

### Installation

#### 1. Install Arduino IDE
Download and install Arduino IDE from [arduino.cc](https://www.arduino.cc/en/software).

#### 2. Install USB Host Shield Library
1. Open Arduino IDE
2. Go to: `Sketch → Include Library → Manage Libraries`
3. Search for "USB Host Shield Library 2.0"
4. Install the library by Oleg Mazurov

#### 3. Upload Sketch
1. Open `Rueckewagenjoystick.ino` in Arduino IDE
2. Select Board: `Arduino Mega or Mega 2560`
3. Select the correct COM port
4. Click "Upload"

### Wiring
See [WIRING.md](WIRING.md) for detailed wiring instructions.

### Usage
1. Connect USB Host Shield to Arduino Mega
2. Upload the sketch
3. Connect Xbox Controller to USB Host Shield
4. Open Serial Monitor (115200 baud) for diagnostics
5. Wait for "Controller connected", release all controls and press BACK
6. Control the crane with the controller

**Controller Layout** (pins: see [WIRING.md](WIRING.md)):
- **Left / right stick**: 4 crane functions, proportional
- **LT/RT**: 5th crane function, proportional
- **LB/RB**: 6th crane function, ramped
- **A/B/X/Y**: supports
- **BACK**: unlock (only with all controls released)
- **START**: stop, stays locked until BACK

### Safety Notes
⚠️ **IMPORTANT:**
- Test the system without load before connecting to hydraulics
- Implement additional hardware safety measures
- START is only a software stop and does not replace a hardware emergency stop in the 12 V supply of the coils
- Always use separate power supply for MOSFETs
- Ensure all grounds are connected

### Configuration
All settings are in `config.h`:
- `CONTROLLER_WIRELESS` - 0 = wired controller, 1 = wireless with USB receiver
- `PIN_...` - pin assignment
- `INVERT_...` - swap the direction of a function
- `MIN_PWM_PERCENT` / `MAX_PWM_PERCENT` - duty cycle at start and end of stick travel. MAX is set to 50 % for commissioning
- `RAMP_UP_MS` / `RAMP_DOWN_MS` - ramps
- `STICK_DEADZONE` - dead zone (default: 7500)
- `PWM_FREQUENCY` - PWM frequency (default: 200 Hz)

### Troubleshooting
- **"USB Host Shield initialization failed"**: Check USB Host Shield connection
- **"Waiting for Xbox Controller"**: Connect and turn on controller
- **No outputs**: Check MOSFET wiring and power supply

### License
This project is open source. Use at your own risk.

### Contributing
Contributions are welcome! Please open an issue or pull request.

### Author
SimonTS110
