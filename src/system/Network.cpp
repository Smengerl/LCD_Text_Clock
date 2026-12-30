#include <Arduino.h>
#include <WiFiManager.h>
#include <WiFi.h>
#include "ESPDateTime.h"
#include "esp_bt.h"
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>

#include "system/Network.hpp"
#include "lcd_text_clock_config.hpp"

static SemaphoreHandle_t ntpSyncSemaphore = NULL;

static void DateTimeTask(void *pvParameters) {
  
  log_i("NTP synching, please wait... ");

  DateTime.setServer(NTP_SERVER);
  DateTime.setTimeZone(TIMEZONE);

  while (!DateTime.begin(NTP_SYNC_TIMEOUT)) {
    log_i("Timeout, retrying\n");
  }
  log_i("Sync NTP done");

  log_d("Date Now is %s\n", DateTime.toISOString().c_str());
  log_d("Timestamp is %ld\n", DateTime.now());

  xSemaphoreGive(ntpSyncSemaphore); // Give the semaphore to signal task completion
  vTaskDelete(NULL); // Delete this task when done
}

void network::syncTime() {
  ntpSyncSemaphore = xSemaphoreCreateBinary(); // Create the semaphore
  xTaskCreate(
    DateTimeTask, // Task function
    "NTPSync",    // Name of the task
    4096,         // Stack size (in words)
    NULL,         // Task input parameter
    1,            // Priority of the task
    NULL          // Task handle
  );

  while (!xSemaphoreTake(ntpSyncSemaphore, pdMS_TO_TICKS(500))) { 
    Serial.print(".");
  }
  vSemaphoreDelete(ntpSyncSemaphore); // Delete the semaphore
}

void network::connect(const std::function<void(const char *)> &show) {
  //WiFiManager, Local variable sufficient as once its business is done, there is no need to keep it any longer
  WiFiManager wm;

  log_i("WiFi connecting... ");

  char buf[100];
  snprintf(buf, sizeof(buf), "To setup Wifi connect to: %s", wm.getDefaultAPName().c_str());
  show(buf);

  // reset settings - wipe stored credentials for testing
  // these are stored by the esp library
  // wm.resetSettings();

  wm.setConfigPortalBlocking(false); // asynchroneous mode in order to display the message on the LED matrix
  if (!wm.autoConnect()) { // Try to reconnect to last WiFi or open non password protected AP with default name
    while (!wm.process()) {
      Serial.print(".");
    }
    log_i("WiFi successfully connected (using manual config in AP portal)");
  } else {
    log_i("WiFi successfully connected (using saved credentials)");
  }
}

void network::disconnect() {
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
  log_i("WiFi disabled");
}

void network::disableBluetooth() {
  if (esp_bt_controller_get_status() == ESP_BT_CONTROLLER_STATUS_ENABLED) {
      esp_err_t ret = esp_bt_controller_disable();
      if (ret != ESP_OK) {
          log_e("Bluetooth disable failed: %s\n", esp_err_to_name(ret));
          return;
      }
  }

  if (esp_bt_controller_get_status() == ESP_BT_CONTROLLER_STATUS_INITED) {
      esp_err_t ret = esp_bt_controller_deinit();
      if (ret != ESP_OK) {
          log_e("Bluetooth deinit failed: %s\n", esp_err_to_name(ret));
          return;
      }
  }

  log_i("Bluetooth disabled");
}
