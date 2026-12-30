#pragma once

/** Backlight on PIN_LCD_BACKLIGHT, fading in a task of its own. Without HAS_BACKLIGHT it does nothing. */
namespace backlight {
  /** Sets up the pin and switches the backlight on */
  void begin();
  /** Fades to on or off. Returns at once, repeated calls with the same value are ignored. */
  void set(bool on);
}
