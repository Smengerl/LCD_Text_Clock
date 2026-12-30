#include <Arduino.h>
#include "driver/gpio.h"
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>

#include "display/Backlight.hpp"
#include "lcd_text_clock_config.hpp"

#ifdef HAS_BACKLIGHT

static bool backlightEnabled;  // Target state: set as soon as a change is requested, also while it is still fading
SemaphoreHandle_t backlightMutex = NULL;  // One fade at a time, created in begin()

bool isBacklightEnabled() {
  return backlightEnabled;
}

void setBacklightEnabled(bool value) {
  if (value) {
    log_d("Backlight enabled");
  } else {
    log_d("Backlight disabled");
  }
  digitalWrite(PIN_LCD_BACKLIGHT, value);
  backlightEnabled = value;
}

void fadeBacklight(bool value, uint16_t duration) {
  if (duration > 0) {
    if (value) {
      // Dimmen zum Einschalten
      log_d("Dim backlight from off to on in %d ms", duration);
      for (int i = 0; i < duration; i = i + DIMMING_BACKLIGHT_STEPSIZE) {
        float t = ((float)255 * i) / duration;
        analogWrite(PIN_LCD_BACKLIGHT, (int)t);
        vTaskDelay(pdMS_TO_TICKS(DIMMING_BACKLIGHT_STEPSIZE));
      }
    } else {
      // Dimmen zum Ausschalten
      log_d("Dim backlight from on to off in %d ms", duration);
      for (int i = 0; i < duration; i = i + DIMMING_BACKLIGHT_STEPSIZE) {
        float t = 255 - ((float)255 * i) / duration;
        analogWrite(PIN_LCD_BACKLIGHT, (int)t);
        vTaskDelay(pdMS_TO_TICKS(DIMMING_BACKLIGHT_STEPSIZE));
      }
    }
  }
  // Known limitation: once analogWrite() has been used, digitalWrite() does not take over the pin again. The last PWM
  // value of the fade stays: nearly full after fading in, 1/255 (a faint glow) after fading out.
  // Finally use regular "digital" write to ensure the backlight is fully on/off.
  // Does not touch backlightEnabled: a newer request may already be waiting.
  digitalWrite(PIN_LCD_BACKLIGHT, value);
}



/**
 * Helper function to be used in separate task to run asynchronously
 */
void fadeBacklightTask(void *pvParameters) {
  xSemaphoreTake(backlightMutex, portMAX_DELAY);

  // The parameter provided when the task was created determines if this is to fade the backlight in or out
  if ((bool) pvParameters ) {
    fadeBacklight(true, BACKLIGHT_DIMMING_DURATION_ON);
  } else {
    fadeBacklight(false, BACKLIGHT_DIMMING_DURATION_OFF);
  }

  xSemaphoreGive(backlightMutex);
  vTaskDelete(NULL); // Delete this task when done
}

void backlight::begin() {
  pinMode(PIN_LCD_BACKLIGHT, OUTPUT);
  // The GPIO may feed the backlight LED directly: weaken the output driver, see the README
  gpio_set_drive_capability((gpio_num_t)PIN_LCD_BACKLIGHT, BACKLIGHT_DRIVE_STRENGTH);
  backlightMutex = xSemaphoreCreateMutex();
  setBacklightEnabled(true);
}

void backlight::set(bool on) {
  if (on == isBacklightEnabled()) return;
  log_i("Turning backlight %s", on ? "on" : "off");

#ifdef BACKLIGHT_DIMMING_DURATION_ON
  if (on) {
    backlightEnabled = true;  // before the task runs, so that only one is started
    xTaskCreate(fadeBacklightTask, "fadeInBacklight", 4096, (void*)true, 1, NULL);
    return;
  }
#endif
#ifdef BACKLIGHT_DIMMING_DURATION_OFF
  if (!on) {
    backlightEnabled = false;  // before the task runs, so that only one is started
    xTaskCreate(fadeBacklightTask, "fadeOutBacklight", 4096, (void*)false, 1, NULL);
    return;
  }
#endif
  setBacklightEnabled(on);
}

#else

void backlight::begin() {
  pinMode(PIN_LCD_BACKLIGHT, OUTPUT);
}

void backlight::set(bool) {}

#endif
