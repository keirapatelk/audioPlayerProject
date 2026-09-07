#include "input.h"
#include "pins.h"

// Comment this out once real buttons are wired.
#define USE_SERIAL_BUTTONS

#ifdef USE_SERIAL_BUTTONS

void inputBegin() {
  Serial.begin(115200);
  delay(300);
  Serial.println(F("Serial buttons ready"));
  Serial.println(F("w/s/a/d = up/down/left/right"));
  Serial.println(F("e = select, q = back, v = volume"));
}

Button getButton() {
  if (!Serial.available()) return BTN_NONE;
  char c = Serial.read();
  switch (c) {
    case 'w': return BTN_UP;
    case 's': return BTN_DOWN;
    case 'a': return BTN_LEFT;
    case 'd': return BTN_RIGHT;
    case 'e': return BTN_SELECT;
    case 'q': return BTN_BACK;
    case 'v': return BTN_VOL;
    default:  return BTN_NONE;
  }
}

#else

static const uint8_t pins[] = {
  PIN_BTN_UP, PIN_BTN_DOWN, PIN_BTN_LEFT, PIN_BTN_RIGHT,
  PIN_BTN_SELECT, PIN_BTN_BACK, PIN_BTN_VOLUME
};
static const Button codes[] = {
  BTN_UP, BTN_DOWN, BTN_LEFT, BTN_RIGHT,
  BTN_SELECT, BTN_BACK, BTN_VOL
};
static const uint8_t NBTN = 7;

static bool lastState[NBTN];
static uint32_t lastChange[NBTN];
static const uint16_t DEBOUNCE_MS = 30;

void inputBegin() {
  Serial.begin(115200);
  for (uint8_t i = 0; i < NBTN; i++) {
    if (pins[i] >= 34) pinMode(pins[i], INPUT);
    else               pinMode(pins[i], INPUT_PULLUP);
    lastState[i]  = HIGH;
    lastChange[i] = 0;
  }
}

Button getButton() {
  uint32_t now = millis();
  for (uint8_t i = 0; i < NBTN; i++) {
    bool s = digitalRead(pins[i]);
    if (s != lastState[i] && (now - lastChange[i]) > DEBOUNCE_MS) {
      lastChange[i] = now;
      lastState[i]  = s;
      if (s == LOW) return codes[i];
    }
  }
  return BTN_NONE;
}

#endif