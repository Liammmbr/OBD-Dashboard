#include "dashboard.h"
#include "display.h"
#include <Arduino.h>
#include <lvgl.h>

void setup() {
  Serial.begin(115200);

  if (!initializeDisplay()) {
    Serial.println("Display initialization failed");
    return;
  }

  createDashboard();
}

void loop() {
  if (lv_display_get_default()) {
    lv_timer_handler();
  }

  delay(5);
}