#include "input/Buttons.hpp"

uint8_t Buttons::update(uint8_t down, uint32_t now, uint8_t longMask, ButtonEvent events[BUTTON_COUNT]) {
  uint8_t count = 0;
  for (uint8_t i = 0; i < BUTTON_COUNT; i++) {
    const uint8_t bit = 1 << i;
    const Button button = static_cast<Button>(i);

    if (down & bit) {
      if (!(held & bit)) {
        since[i] = now;
        if (longMask & bit) waiting |= bit;
        else events[count++] = { button, Press::Short };
      } else if ((waiting & bit) && now - since[i] >= BUTTON_LONG_PRESS_MS) {
        waiting &= ~bit;
        events[count++] = { button, Press::Long };
      }
    } else if (waiting & bit) {
      waiting &= ~bit;
      events[count++] = { button, Press::Short };
    }
  }
  held = down;
  return count;
}
