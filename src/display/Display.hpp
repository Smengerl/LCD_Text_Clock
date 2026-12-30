#pragma once
#include <stdint.h>
#include "lcd_text_clock_config.hpp"

/** Characters of the whole display */
#define SCREEN_CELLS (LCD_CHAR_PER_LINE * LCD_LINES)
/** Size of a buffer for one screen or the text of a page */
#define SCREEN_TEXT_SIZE (SCREEN_CELLS + 20)

/**
 * Driver of the character LCD. A screen is one string in the order of the display memory (see formatString()).
 * The driver remembers what the display shows and only sends the lines that changed.
 */
class Display {
  public:
    void begin();

    /** Writes the screen from the first cell. A shorter string leaves the remaining cells as they are. */
    void show(const char *screen);

  private:
    char shown[SCREEN_CELLS];
};
