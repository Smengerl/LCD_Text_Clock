#include <Arduino.h>
#include "ESPDateTime.h"

#include "Setup.hpp"
#include "display/Backlight.hpp"
#include "display/Display.hpp"
#include "input/ButtonPins.hpp"
#include "system/Network.hpp"
#include "text/TextAlignments.hpp"
#include "lcd_text_clock_config.hpp"

#if (LCD_LINES != 4 && LCD_LINES != 2)
#error "LCD_LINES must be 2 or 4"
#endif
#if (LCD_LINES == 4 && LCD_CHAR_PER_LINE != 20)
#error "Unsupported display type: 4 line display must have 20 character"
#endif
#if (LCD_LINES == 2 && LCD_CHAR_PER_LINE != 16)
#error "Unsupported display type: 2 line display must have 16 character"
#endif

static Display display;
static Buttons buttons;
static App *app;

/** Shows a message of the start-up, without animation */
static void showMessage(const char *message) {
  char screen[SCREEN_TEXT_SIZE];
  formatString(screen, message, LCD_CHAR_PER_LINE, LCD_LINES, H_TEXT_ALIGNMENT, V_TEXT_ALIGNMENT);
  display.show(screen);
}

void setup() {
  Serial.begin(115200);

  backlight::begin();
  display.begin();

  network::disableBluetooth();

  // Sync with NTP only on initial startup. After that, power off WiFi to save energy
  network::connect(showMessage);
  showMessage("NTP Sync");
  network::syncTime();
  network::disconnect();

  buttonPins::begin();
  app = &setupApp(display);
}

/** Any button switches the backlight on for BACKLIGHT_ON_TIME. Without buttons it stays on. */
static void updateBacklight(uint8_t down, time_t now) {
#if defined(HAS_BUTTONS) && defined(HAS_BACKLIGHT) && defined(BACKLIGHT_ON_TIME)
  static time_t onUntil = 0;
  if (down || onUntil == 0) onUntil = now + BACKLIGHT_ON_TIME;  // 0: on startup
  backlight::set(now < onUntil);
#endif
}

void loop() {
  const unsigned long t0 = micros();

  const time_t now = DateTime.now();
  const tm localNow = *localtime(&now);

  const uint8_t down = buttonPins::read();
  updateBacklight(down, now);

  ButtonEvent events[BUTTON_COUNT];
  const uint8_t count = buttons.update(down, millis(), app->longPressButtons(), events);
  for (uint8_t i = 0; i < count; i++) app->handle(events[i]);

  app->render(localNow);

  const unsigned long duration = (micros() - t0) / 1000;
  log_d("Rendering cycle took %dms", duration);

  // While animating, keep the frame rate. Else limit the speed of the loop to save energy
  const unsigned long target = app->animating() ? ANIMATION_FRAME_DURATION : IDLE_CYCLE;
  if (duration < target) {
    vTaskDelay(pdMS_TO_TICKS(target - duration));
  } else if (app->animating()) {
    log_w("Render cycle too slow");
  }
}
