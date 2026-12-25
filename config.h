/*
 * Configuration for Rueckewagenjoystick
 *
 * All settings live here and are used by Rueckewagenjoystick.ino.
 */

#ifndef CONFIG_H
#define CONFIG_H

// ========================================
// Controller
// ========================================

// 0 = wired Xbox 360 controller (recommended)
// 1 = wireless Xbox 360 controller with USB receiver
//     Note: loss of radio is only noticed when the receiver reports it.
#define CONTROLLER_WIRELESS 0

// Stick values below this are treated as center (0-32767)
#define STICK_DEADZONE 7500

// ========================================
// Pin assignment (Arduino Mega 2560)
// ========================================
// Do not use 50-53 (SPI) or 9/10 (INT/SS): needed by the USB Host Shield.
//
// MOSFET modules are wired in groups of four:
//   Group 1: 38 40 42 44  left stick
//   Group 2: 39 41 43 45  right stick
//   Group 3: 30 32 34 36  triggers and shoulder buttons
//   Group 4: 31 33 35 37  supports

// Supports, on/off
#define PIN_SUPPORT_LEFT_IN    31
#define PIN_SUPPORT_LEFT_OUT   33
#define PIN_SUPPORT_RIGHT_IN   35
#define PIN_SUPPORT_RIGHT_OUT  37

// Proportional functions: one coil per direction.
// _NEG = stick left/down, LT, LB     _POS = stick right/up, RT, RB
#define PIN_LEFT_X_NEG    38
#define PIN_LEFT_X_POS    40
#define PIN_LEFT_Y_NEG    42
#define PIN_LEFT_Y_POS    44
#define PIN_RIGHT_X_NEG   39
#define PIN_RIGHT_X_POS   41
#define PIN_RIGHT_Y_NEG   43
#define PIN_RIGHT_Y_POS   45
#define PIN_TRIGGER_NEG   30
#define PIN_TRIGGER_POS   32
#define PIN_SHOULDER_NEG  34
#define PIN_SHOULDER_POS  36

// Swap the direction of a function (true/false)
#define INVERT_LEFT_STICK_X   false
#define INVERT_LEFT_STICK_Y   false
#define INVERT_RIGHT_STICK_X  false
#define INVERT_RIGHT_STICK_Y  false
#define INVERT_TRIGGERS       false
#define INVERT_SHOULDERS      false

// ========================================
// Valves
// ========================================

// PWM frequency for the proportional valves (Hz)
#define PWM_FREQUENCY 200

// Duty cycle in percent at the start of the stick travel.
// Raise it until the function just does not move yet.
#define MIN_PWM_PERCENT 0

// Duty cycle in percent at full stick travel.
// Limited to 50 for commissioning, raise step by step.
#define MAX_PWM_PERCENT 50

// Time for 0 -> 100 % and 100 % -> 0 (milliseconds)
#define RAMP_UP_MS   500
#define RAMP_DOWN_MS 150

// ========================================
// Safety
// ========================================

// All outputs go off if the main loop hangs for this long (milliseconds)
#define LOOP_TIMEOUT_MS 100

#define SERIAL_BAUD_RATE 115200

#endif // CONFIG_H
