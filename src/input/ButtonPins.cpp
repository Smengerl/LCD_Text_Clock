#include <Arduino.h>
#include "input/ButtonPins.hpp"
#include "lcd_text_clock_config.hpp"

#ifdef HAS_BUTTONS

static const uint8_t PINS[] = { PIN_BUTTON_1, PIN_BUTTON_2, PIN_BUTTON_3, PIN_BUTTON_4 };

void buttonPins::begin() {
  // GPIO 34 to 39 have no internal pull resistors: the button module brings the pull-ups
  for (uint8_t pin : PINS) pinMode(pin, INPUT);
}

uint8_t buttonPins::read() {
  uint8_t down = 0;
  for (uint8_t i = 0; i < 4; i++) {
    if (!digitalRead(PINS[i])) down |= 1 << i;
  }
  return down;
}

#else

void buttonPins::begin() {}
uint8_t buttonPins::read() { return 0; }

#endif
