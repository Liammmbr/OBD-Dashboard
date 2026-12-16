#include "dashboard.h"
#include "display.h"
#include <Arduino.h>
#include <chrono>
#include <lvgl.h>
#include <thread>

int testBoost = 0;

void setup() {
  Serial.begin(115200);

  if (!initializeDisplay()) {
    Serial.println("Display initialization failed");
    return;
  }

  createDashboard();
}

unsigned long lastUpdate = 0;

void loop() {
  if (lv_display_get_default()) {

    if (millis() - lastUpdate >= 100) {
      lastUpdate = millis();

      testBoost += 3;
      updateDashboard(3000, testBoost, 0, 0);
    }

    lv_timer_handler();
  }

  delay(5);
}