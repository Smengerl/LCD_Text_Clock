#pragma once
#include <stdint.h>

/** One character cell of the display */
struct Cell {
  uint16_t index;   /**< Position in the screen string */
  uint8_t column;   /**< Column on the display, from 0 */
  uint8_t line;     /**< Visible line on the display, from 0 at the top */
  char from;        /**< Character of the old text */
  char to;          /**< Character of the new text */
};

/** State of the running animation */
struct Step {
  uint16_t frame;      /**< Frames done, 0 to total */
  uint16_t remaining;  /**< Frames left, total - frame */
  uint16_t total;
  uint8_t width;
  uint8_t height;
  uint16_t length;     /**< Length of the new text */
};

/**
 * An effect returns the character to show in one cell. It is not asked for the last frame: that is always the new text.
 * To add an effect, write such a function and use it in a Transition.
 */
using Effect = char (*)(const Cell &cell, const Step &step);

namespace effects {
  char write(const Cell &cell, const Step &step);         /**< Builds up the new text character by character */
  char overlayLeft(const Cell &cell, const Step &step);   /**< New text replaces the old one from right to left */
  char overlayRight(const Cell &cell, const Step &step);  /**< New text replaces the old one from left to right */
  char matrix(const Cell &cell, const Step &step);        /**< Characters roll to their new value */
}

/** An effect with its duration in frames. 1 frame shows the new text at once. */
struct Transition {
  Effect effect;
  uint16_t frames;
};
