#pragma once
#include <stdint.h>

/** The button module on PIN_BUTTON_1 to 4. Without HAS_BUTTONS no button is ever down. */
namespace buttonPins {
  void begin();
  /** Bits of the buttons held down, see buttonBit() */
  uint8_t read();
}
