# Verkabelung / Wiring

Arduino Mega 2560 + USB Host Shield + 16 MOSFET-Module. Die Pins stehen in `config.h`.
Pins are defined in `config.h`.

## Belegung / Pin assignment

Die Module sind in 4er-Gruppen angeschlossen: / The modules are wired in groups of four:

| Gruppe / Group | Pins | Bedienung / Control |
|---|---|---|
| 1 | 38, 40, 42, 44 | Linker Stick / Left stick |
| 2 | 39, 41, 43, 45 | Rechter Stick / Right stick |
| 3 | 30, 32, 34, 36 | LT, RT, LB, RB |
| 4 | 31, 33, 35, 37 | A, B, X, Y |

### Stützen (Ein/Aus) / Supports (on/off)

| Pin | Taste / Button | Funktion | Function |
|-----|----------------|----------|----------|
| D31 | A | Stütze Links Einfahren | Support Left Retract |
| D33 | B | Stütze Links Ausfahren | Support Left Extend |
| D35 | X | Stütze Rechts Einfahren | Support Right Retract |
| D37 | Y | Stütze Rechts Ausfahren | Support Right Extend |

### Kranfunktionen (PWM, 200 Hz) / Crane functions (PWM, 200 Hz)

Je Richtung eine Spule. / One coil per direction.

| Pin | Bedienung | Control | Kranfunktion / Crane function |
|-----|-----------|---------|-------------------------------|
| D38 / D40 | Linker Stick links / rechts | Left stick left / right | Schwenken links / rechts, Slew left / right |
| D42 / D44 | Linker Stick unten / oben | Left stick down / up | Knickarm rein / raus, Outer boom in / out |
| D39 / D41 | Rechter Stick links / rechts | Right stick left / right | Rotator links / rechts, Rotator left / right |
| D43 / D45 | Rechter Stick unten / oben | Right stick down / up | Hauptarm heben / senken, Main boom up / down |
| D30 / D32 | LT / RT | LT / RT | Zange öffnen / schließen, Grapple open / close |
| D34 / D36 | LB / RB (mit Rampe, ohne Zwischenstufen) | LB / RB (ramped, no intermediate values) | Teleskop ein / aus, Telescope in / out |

### Freihalten / Keep free

| Pin | Grund / Reason |
|-----|----------------|
| D50, D51, D52 | SPI für das USB Host Shield / SPI for the USB Host Shield |
| D53 | SS, muss Ausgang bleiben / must stay an output |
| D9, D10 | INT und SS des Shields / INT and SS of the shield |

## MOSFET-Module / MOSFET modules

Übliche Module schalten die **Minusseite** der Last (am eigenen Modul prüfen):
Common modules switch the **negative side** of the load (check your module):

```
+12 V -- Sicherung/Fuse -- Not-Aus/E-stop --+-- VIN+ Modul --- OUT+ -- Spule/Coil -- OUT-
Batterie minus / Battery minus -------------+-- VIN- Modul --- GND Arduino
Arduino D30..D45 ------------------------------ Signal/TRIG Modul
```

- Jede Spule braucht eine eigene Minusleitung zum Modul. Spulen mit gemeinsamer Masse am Ventilblock funktionieren so nicht. / Each coil needs its own negative wire to the module. Coils sharing a common ground at the valve block will not work.
- Freilaufdiode an jede Spule, falls nicht vorhanden (z. B. SB560, Ring an +12 V). / Flyback diode on every coil if not present (e.g. SB560, band to +12 V).
- Der Not-Aus trennt die +12 V der Spulen, nicht nur den Arduino. / The emergency stop cuts the +12 V of the coils, not just the Arduino.
- GND von Arduino und Modulen verbinden. / Connect the grounds of Arduino and modules.
