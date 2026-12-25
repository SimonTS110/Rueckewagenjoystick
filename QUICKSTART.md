# Quick Start Guide / Schnellstart-Anleitung

## Deutsch - Schnellstart

### Schritt 1: Hardware vorbereiten
1. ✅ Arduino Mega 2560 (einzige unterstützte Plattform)
2. ✅ USB Host Shield aufgesteckt
3. ✅ Xbox Controller bereit
4. ✅ 12 PWM MOSFET Module (logic-level empfohlen)
5. ✅ 4 Digital MOSFET Module

### Schritt 2: Software installieren
1. Arduino IDE herunterladen und installieren
2. In Arduino IDE: `Sketch → Bibliothek einbinden → Bibliotheken verwalten`
3. Suchen: "USB Host Shield Library 2.0"
4. Installieren: Bibliothek von Oleg Mazurov

### Schritt 3: Test ohne Last
1. Öffnen Sie `examples/SimpleTest/SimpleTest.ino`
2. Wählen Sie Board: `Tools → Board → Arduino Mega or Mega 2560`
3. Wählen Sie Port: `Tools → Port → [Ihr COM Port]`
4. Hochladen: Klicken Sie auf den Upload-Button
5. Öffnen Sie Serial Monitor (Strg+Shift+M)
6. Stellen Sie Baudrate auf 115200
7. Schließen Sie Xbox Controller an
8. Überprüfen Sie, dass Controller erkannt wird

### Schritt 4: Verkabelung (siehe WIRING.md für Details)
⚠️ **WICHTIG: Externe Stromversorgung für MOSFETs verwenden! Gemeinsame Masse (GND) erforderlich.**

Pinbelegung und Anschluss der Module: [WIRING.md](WIRING.md)

### Schritt 5: Hauptprogramm hochladen
1. Öffnen Sie `Rueckewagenjoystick.ino`
2. Laden Sie es hoch
3. Öffnen Sie Serial Monitor
4. Überprüfen Sie Status-Meldungen

### Schritt 6: Konfiguration anpassen
1. Öffnen Sie `config.h`
2. Passen Sie Pin-Zuordnungen an Ihre Hardware an
3. Passen Sie Totzone an: `#define STICK_DEADZONE 7500`
4. Speichern und erneut hochladen

### Schritt 7: Testen mit Last
1. ⚠️ **Sicherstellen, dass Not-Aus verfügbar ist**
2. Verbinden Sie ein Ventil als Test
3. Testen Sie langsam mit kleinen Bewegungen
4. Überprüfen Sie Reaktion und Richtung
5. Bei Bedarf invertieren Sie Achsen in config.h

### Bedienung
Nach dem Einschalten ist der Kran gesperrt. Alles loslassen, dann BACK drücken. START stoppt und sperrt wieder.

| Bedienung | Pins |
|-----------|------|
| Linker Stick X / Y | 38, 40 / 42, 44 |
| Rechter Stick X / Y | 39, 41 / 43, 45 |
| LT / RT | 30 / 32 |
| LB / RB | 34 / 36 |
| A / B / X / Y (Stützen) | 31 / 33 / 35 / 37 |

### Troubleshooting
Siehe [TROUBLESHOOTING.md](TROUBLESHOOTING.md) für häufige Probleme

---

## English - Quick Start

### Step 1: Prepare Hardware
1. ✅ Arduino Mega 2560 (only supported platform)
2. ✅ USB Host Shield mounted
3. ✅ Xbox Controller ready
4. ✅ 12 PWM MOSFET Modules
5. ✅ 4 Digital MOSFET Modules

### Step 2: Install Software
1. Download and install Arduino IDE
2. In Arduino IDE: `Sketch → Include Library → Manage Libraries`
3. Search: "USB Host Shield Library 2.0"
4. Install: Library by Oleg Mazurov

### Step 3: Test Without Load
1. Open `examples/SimpleTest/SimpleTest.ino`
2. Select Board: `Tools → Board → Arduino Mega or Mega 2560`
3. Select Port: `Tools → Port → [Your COM Port]`
4. Upload: Click the Upload button
5. Open Serial Monitor (Ctrl+Shift+M)
6. Set baud rate to 115200
7. Connect Xbox Controller
8. Verify controller is detected

### Step 4: Wiring (see WIRING.md for details)
⚠️ **IMPORTANT: Use external power supply for MOSFETs!**

Pin assignment and module connection: [WIRING.md](WIRING.md)

### Step 5: Upload Main Program
1. Open `Rueckewagenjoystick.ino`
2. Upload it
3. Open Serial Monitor
4. Check status messages

### Step 6: Customize Configuration
1. Open `config.h`
2. Adjust pin assignments to your hardware
3. Adjust dead zone: `#define STICK_DEADZONE 7500`
4. Save and re-upload

### Step 7: Test With Load
1. ⚠️ **Ensure emergency stop is available**
2. Connect one valve for testing
3. Test slowly with small movements
4. Check response and direction
5. Invert axes in config.h if needed

### Operation
The crane is locked after power-up. Release everything, then press BACK. START stops and locks again.

| Control | Pins |
|---------|------|
| Left stick X / Y | 38, 40 / 42, 44 |
| Right stick X / Y | 39, 41 / 43, 45 |
| LT / RT | 30 / 32 |
| LB / RB | 34 / 36 |
| A / B / X / Y (supports) | 31 / 33 / 35 / 37 |

### Troubleshooting
See [TROUBLESHOOTING.md](TROUBLESHOOTING.md) for common issues

---

## Safety Checklist / Sicherheits-Checkliste

### Vor dem ersten Betrieb / Before First Operation
- [ ] Hardware-Not-Aus installiert / Hardware E-Stop installed
- [ ] Alle Massen verbunden / All grounds connected
- [ ] Separate Stromversorgung für MOSFETs / Separate power for MOSFETs
- [ ] Sicherungen für alle Ausgänge / Fuses for all outputs
- [ ] Test ohne Last erfolgreich / Test without load successful
- [ ] Ventile richtig verkabelt / Valves correctly wired
- [ ] Controller-Eingaben überprüft / Controller inputs verified
- [ ] Dokumentation gelesen / Documentation read

### Während des Betriebs / During Operation
- ⚠️ START = Software-Stopp, Not-Aus-Schalter griffbereit / software stop, keep E-stop within reach
- ⚠️ Controller im Blick behalten / Keep controller in sight
- ⚠️ Bei Problemen sofort stoppen / Stop immediately if issues
- ⚠️ Hydraulikdruck überwachen / Monitor hydraulic pressure

---

## Support

**Dokumentation:**
- [README.md](README.md) - Hauptdokumentation / Main documentation
- [WIRING.md](WIRING.md) - Verkabelung / Wiring
- [PARTS_LIST.md](PARTS_LIST.md) - Teileliste / Parts list
- [TROUBLESHOOTING.md](TROUBLESHOOTING.md) - Fehlerbehebung / Troubleshooting
- [config.h](config.h) - Konfiguration / Configuration

**Bei Problemen:**
1. Lesen Sie TROUBLESHOOTING.md
2. Überprüfen Sie Serial Monitor Ausgabe
3. Testen Sie mit SimpleTest Beispiel
4. Öffnen Sie Issue auf GitHub
