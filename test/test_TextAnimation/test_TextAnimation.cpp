#include <unity.h>

#include <Arduino.h>

#include <cstring>


#include <LiquidCrystal_I2C.h>
#include <WiFiManager.h>
#include <WiFi.h>
#include "ESPDateTime.h"
#include "esp_bt.h"

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>


#include "animation/TextAnimation.hpp"
#include "animation/TextAnimation.cpp"
#include "animation/Effects.cpp"


void setUp(void) {
    // set stuff up here
}

void tearDown(void) {
    // clean stuff up here
}


void test_animationState() {
    TextAnimation animation(20, 4);

    animation.start({ effects::write, 4 });
    for (int frame = 0; frame < 4; frame++) {
        TEST_ASSERT_FALSE(animation.isEnded());
        animation.tick();
    }
    TEST_ASSERT_TRUE(animation.isEnded());

    animation.start({ effects::write, 4 });
    animation.stop();
    TEST_ASSERT_TRUE(animation.isEnded());
}

void test_animationOverlayRight() {
    TextAnimation animation(5, 2);
    animation.start({ effects::overlayRight, 4 });

    char dest[11] = "";
    const char *expected[] = { "CCAAADDBBB", "CCCAADDDBB", "CCCCADDDDB", "CCCCCDDDDD" };
    for (const char *frame : expected) {
        animation.tick();
        animation.apply(dest, "AAAAABBBBB", "CCCCCDDDDD");
        TEST_ASSERT_EQUAL_STRING(frame, dest);
    }
}



void setup() {
    // NOTE!!! Wait for >2 secs
    // if board doesn't support software reset via Serial.DTR/RTS
    delay(2000);
    
    UNITY_BEGIN();

    RUN_TEST(test_animationState);
    RUN_TEST(test_animationOverlayRight);

    UNITY_END();
}

void loop() {
    // Not needed for Unity tests
}