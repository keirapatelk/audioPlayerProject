#ifndef INPUT_H
#define INPUT_H

#include <Arduino.h>

enum Button {
  BTN_NONE = 0,
  BTN_UP,
  BTN_DOWN,
  BTN_LEFT,
  BTN_RIGHT,
  BTN_SELECT,
  BTN_BACK,
  BTN_VOL
};

void inputBegin();
Button getButton();

#endif