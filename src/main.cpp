#include "display.h"
#include <Arduino.h>
#include <lvgl.h>

void setup() {
  Serial.begin(115200);
  delay(1000);

  if (!initializeDisplay()) {
    Serial.println("Display initialization failed");
    return;
  }

  lv_obj_t *screen = lv_screen_active();

  lv_obj_set_style_bg_color(screen, lv_color_hex(0x101010), 0);

  lv_obj_t *title = lv_label_create(screen);

  lv_label_set_text(title, "OBD-II Dashboard");

  lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), 0);

  lv_obj_center(title);

  Serial.println("System initialized");
}

void loop() {
  if (lv_display_get_default() != nullptr) {
    lv_timer_handler();
  }

  delay(5);
}