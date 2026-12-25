/*
 * Rueckewagenjoystick - Hydraulic crane control with Xbox 360 controller
 *
 * Hardware: Arduino Mega 2560, USB Host Shield, 16 MOSFET modules
 *           (HIGH = coil on), see WIRING.md
 * Library:  USB Host Shield Library 2.0
 * Settings: config.h
 *
 * Operation:
 *   After power-up, controller loss or stop, the crane is locked.
 *   BACK   unlock (only with all sticks and buttons released)
 *   START  stop, stays locked until BACK is pressed
 *
 * This software stop does not replace the hardware emergency stop
 * in the 12 V supply of the coils.
 */

#include <SPI.h>
#include <avr/wdt.h>
#include <util/atomic.h>
#include "config.h"

#if CONTROLLER_WIRELESS
#include <XBOXRECV.h>
#else
#include <XBOXUSB.h>
#endif

USB Usb;
#if CONTROLLER_WIRELESS
XBOXRECV Xbox(&Usb);
#else
XBOXUSB Xbox(&Usb);
#endif

const uint8_t SUPPORT_COUNT = 4;
const uint8_t AXIS_COUNT = 6;
const uint8_t OUTPUT_COUNT = SUPPORT_COUNT + 2 * AXIS_COUNT;

// Supports first, then NEG/POS pairs of the axes
const uint8_t OUTPUT_PINS[OUTPUT_COUNT] = {
  PIN_SUPPORT_LEFT_IN, PIN_SUPPORT_LEFT_OUT,
  PIN_SUPPORT_RIGHT_IN, PIN_SUPPORT_RIGHT_OUT,
  PIN_LEFT_X_NEG, PIN_LEFT_X_POS,
  PIN_LEFT_Y_NEG, PIN_LEFT_Y_POS,
  PIN_RIGHT_X_NEG, PIN_RIGHT_X_POS,
  PIN_RIGHT_Y_NEG, PIN_RIGHT_Y_POS,
  PIN_TRIGGER_NEG, PIN_TRIGGER_POS,
  PIN_SHOULDER_NEG, PIN_SHOULDER_POS
};

// PWM is generated in the Timer1 interrupt, so it does not depend on
// how long USB communication takes.
const uint8_t PWM_STEPS = 50;
const unsigned long PWM_TICK_HZ = (unsigned long)PWM_FREQUENCY * PWM_STEPS;
const uint16_t LOOP_TIMEOUT_TICKS = PWM_TICK_HZ * LOOP_TIMEOUT_MS / 1000;

volatile uint8_t *outputPort[OUTPUT_COUNT];
uint8_t outputMask[OUTPUT_COUNT];
volatile uint8_t duty[OUTPUT_COUNT];      // 0..PWM_STEPS
volatile uint16_t aliveTicks = 0;         // 0 = main loop hangs, outputs off

const unsigned long CONTROL_INTERVAL_MS = 10;

int target[AXIS_COUNT];                   // -1000..1000
int position[AXIS_COUNT];                 // target after the ramp
bool supports[SUPPORT_COUNT];

bool unlocked = false;
bool backWasPressed = true;
bool wasConnected = false;
unsigned long lastLoop = 0;
unsigned long lastControl = 0;

ISR(TIMER1_COMPA_vect)
{
  static uint8_t step = 0;
  if (++step >= PWM_STEPS)
    step = 0;
  if (aliveTicks > 0)
    aliveTicks--;
  bool alive = aliveTicks > 0;

  for (uint8_t i = 0; i < OUTPUT_COUNT; i++)
  {
    if (alive && step < duty[i])
      *outputPort[i] |= outputMask[i];
    else
      *outputPort[i] &= ~outputMask[i];
  }
}

void setup()
{
  wdt_disable();

  for (uint8_t i = 0; i < OUTPUT_COUNT; i++)
  {
    digitalWrite(OUTPUT_PINS[i], LOW);
    pinMode(OUTPUT_PINS[i], OUTPUT);
    outputPort[i] = portOutputRegister(digitalPinToPort(OUTPUT_PINS[i]));
    outputMask[i] = digitalPinToBitMask(OUTPUT_PINS[i]);
  }

  Serial.begin(SERIAL_BAUD_RATE);
  Serial.println(F("Rueckewagenjoystick"));

  if (Usb.Init() == -1)
  {
    Serial.println(F("USB Host Shield initialization failed!"));
    while (1); // outputs stay off
  }
  Serial.println(F("Waiting for Xbox controller..."));

  // Timer1: CTC mode, prescaler 8
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
  {
    TCCR1A = 0;
    TCCR1B = _BV(WGM12) | _BV(CS11);
    TCNT1 = 0;
    OCR1A = F_CPU / 8 / PWM_TICK_HZ - 1;
    TIMSK1 = _BV(OCIE1A);
  }

  lastLoop = millis();
  wdt_enable(WDTO_2S);
}

void loop()
{
  Usb.Task();
  wdt_reset();

  unsigned long now = millis();
  if (now - lastLoop >= LOOP_TIMEOUT_MS && unlocked)
    lockCrane(F("Locked: main loop was blocked"));
  lastLoop = now;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
  {
    aliveTicks = LOOP_TIMEOUT_TICKS;
  }

  if (!controllerConnected())
  {
    if (wasConnected)
      lockCrane(F("Locked: controller lost"));
    wasConnected = false;
    backWasPressed = true;
    return;
  }
  if (!wasConnected)
  {
    wasConnected = true;
    lockCrane(F("Controller connected. BACK = unlock, START = stop"));
  }

  if (Xbox.getButtonPress(START))
  {
    if (unlocked)
      lockCrane(F("STOP. BACK = unlock"));
  }

  if (now - lastControl < CONTROL_INTERVAL_MS)
    return;
  lastControl = now;

  readController();
  handleUnlock();
  if (unlocked)
    updateOutputs();
}

bool controllerConnected()
{
#if CONTROLLER_WIRELESS
  return Xbox.XboxReceiverConnected && Xbox.Xbox360Connected[0];
#else
  return Xbox.Xbox360Connected;
#endif
}

void lockCrane(const __FlashStringHelper *reason)
{
  unlocked = false;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
  {
    for (uint8_t i = 0; i < OUTPUT_COUNT; i++)
      duty[i] = 0;
  }
  for (uint8_t i = 0; i < AXIS_COUNT; i++)
    position[i] = 0;
  Serial.println(reason);
}

void handleUnlock()
{
  bool back = Xbox.getButtonPress(BACK);
  bool pressed = back && !backWasPressed;
  backWasPressed = back;

  if (!pressed || unlocked)
    return;

  bool released = !Xbox.getButtonPress(START);
  for (uint8_t i = 0; i < AXIS_COUNT; i++)
    if (target[i] != 0)
      released = false;
  if (Xbox.getButtonPress(A) || Xbox.getButtonPress(B) ||
      Xbox.getButtonPress(X) || Xbox.getButtonPress(Y))
    released = false;

  if (released)
  {
    unlocked = true;
    Serial.println(F("Unlocked"));
  }
  else
  {
    Serial.println(F("Not unlocked: release all sticks and buttons"));
  }
}

void readController()
{
  target[0] = stickToTarget(Xbox.getAnalogHat(LeftHatX), INVERT_LEFT_STICK_X);
  target[1] = stickToTarget(Xbox.getAnalogHat(LeftHatY), INVERT_LEFT_STICK_Y);
  target[2] = stickToTarget(Xbox.getAnalogHat(RightHatX), INVERT_RIGHT_STICK_X);
  target[3] = stickToTarget(Xbox.getAnalogHat(RightHatY), INVERT_RIGHT_STICK_Y);
  target[4] = pairToTarget(triggerToTarget(Xbox.getButtonPress(LT)),
                           triggerToTarget(Xbox.getButtonPress(RT)), INVERT_TRIGGERS);
  target[5] = pairToTarget(Xbox.getButtonPress(LB) ? 1000 : 0,
                           Xbox.getButtonPress(RB) ? 1000 : 0, INVERT_SHOULDERS);

  // Supports: opposite directions pressed together = off
  bool a = Xbox.getButtonPress(A);
  bool b = Xbox.getButtonPress(B);
  bool x = Xbox.getButtonPress(X);
  bool y = Xbox.getButtonPress(Y);
  supports[0] = a && !b;
  supports[1] = b && !a;
  supports[2] = x && !y;
  supports[3] = y && !x;
}

int stickToTarget(int raw, bool invert)
{
  long value = raw; // long, because -(-32768) does not fit into int
  bool negative = value < 0;
  if (negative)
    value = -value;
  if (value <= STICK_DEADZONE)
    return 0;
  value = (value - STICK_DEADZONE) * 1000L / (32767L - STICK_DEADZONE);
  if (value > 1000)
    value = 1000;
  return (negative != invert) ? -(int)value : (int)value;
}

int triggerToTarget(uint8_t raw)
{
  const uint8_t TRIGGER_DEADZONE = 20;
  if (raw <= TRIGGER_DEADZONE)
    return 0;
  return (long)(raw - TRIGGER_DEADZONE) * 1000 / (255 - TRIGGER_DEADZONE);
}

int pairToTarget(int neg, int pos, bool invert)
{
  if (neg > 0 && pos > 0) // both pressed = off
    return 0;
  return invert ? neg - pos : pos - neg;
}

// Moves from current towards wanted. Reversing always passes through 0.
int ramp(int current, int wanted)
{
  const int UP = 1000L * CONTROL_INTERVAL_MS / RAMP_UP_MS;
  const int DOWN = 1000L * CONTROL_INTERVAL_MS / RAMP_DOWN_MS;

  if (current < 0 || (current == 0 && wanted < 0))
    return -ramp(-current, -wanted);
  if (wanted > current)
    return min(current + UP, wanted);
  return max(current - DOWN, max(wanted, 0));
}

uint8_t toDuty(int value) // 0..1000 -> 0..PWM_STEPS
{
  if (value <= 0)
    return 0;
  long percent10 = MIN_PWM_PERCENT * 10L +
                   (long)value * (MAX_PWM_PERCENT - MIN_PWM_PERCENT) / 100;
  return (percent10 * PWM_STEPS + 500) / 1000;
}

void updateOutputs()
{
  uint8_t next[OUTPUT_COUNT];

  for (uint8_t i = 0; i < SUPPORT_COUNT; i++)
    next[i] = supports[i] ? PWM_STEPS : 0;

  for (uint8_t i = 0; i < AXIS_COUNT; i++)
  {
    position[i] = ramp(position[i], target[i]);
    next[SUPPORT_COUNT + 2 * i] = toDuty(-position[i]);
    next[SUPPORT_COUNT + 2 * i + 1] = toDuty(position[i]);
  }

  ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
  {
    for (uint8_t i = 0; i < OUTPUT_COUNT; i++)
      duty[i] = next[i];
  }
}
