#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#include "display/Display.hpp"

// Bits of the PCF8574 port: data is on the upper four
#define LCD_BIT_RS        0x01
#define LCD_BIT_EN        0x04
#define LCD_BIT_BACKLIGHT 0x08

// Characters sent in one transmission: one line of a 20 x 4 display, in the order of its memory: line 1, 3, 2, 4
#define LCD_BLOCK 20

// Used to initialize the display only: it needs six transmissions per character, too slow for animations
static LiquidCrystal_I2C lcd(I2C_ADDRESS_LCD, LCD_CHAR_PER_LINE, LCD_LINES);

/** Appends one byte for the display to the running I2C transmission: two half bytes, each clocked in with EN */
static void queueByte(uint8_t value, uint8_t rs) {
  const uint8_t half[2] = { (uint8_t)(value & 0xF0), (uint8_t)(value << 4) };
  for (uint8_t h : half) {
    Wire.write(h | rs | LCD_BIT_BACKLIGHT | LCD_BIT_EN);
    Wire.write(h | rs | LCD_BIT_BACKLIGHT);
  }
}

void Display::begin() {
  lcd.init();
  lcd.clear();
  lcd.noCursor();
  lcd.noBlink();
  lcd.display();
  lcd.backlight();
  memset(shown, ' ', sizeof(shown));
}

void Display::show(const char *screen) {
  const int length = strnlen(screen, SCREEN_CELLS);
  for (int start = 0; start < length; start += LCD_BLOCK) {
    const int count = min(LCD_BLOCK, length - start);
    if (memcmp(shown + start, screen + start, count) == 0) continue;

    Wire.beginTransmission(I2C_ADDRESS_LCD);
    // The display memory continues at the second row address after 40 characters
    queueByte(0x80 | (start < 40 ? start : 0x40 + start - 40), 0);
    for (int i = start; i < start + count; i++) queueByte((uint8_t) screen[i], LCD_BIT_RS);
    // After a failed transmission the line is sent again next time
    if (Wire.endTransmission() == 0) memcpy(shown + start, screen + start, count);
  }
}
