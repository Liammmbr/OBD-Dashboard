#include "dashboard.h"
#include <lvgl.h>
#include <stdio.h>

static lv_obj_t *rpmLabel;
static lv_obj_t *speedLabel;
static lv_obj_t *boostLabel;
static lv_obj_t *coolantLabel;
static lv_obj_t *rpmBar;

void createDashboard() {
  lv_obj_t *screen = lv_screen_active();

  // Background
  lv_obj_set_style_bg_color(screen, lv_color_hex(0x101010), 0);
  lv_obj_set_style_text_color(screen, lv_color_hex(0xFFFFFF), 0);

  // RPM label
  rpmLabel = lv_label_create(screen);
  lv_label_set_text(rpmLabel, "3000 RPM");
  lv_obj_align(rpmLabel, LV_ALIGN_TOP_MID, 0, 15);

  // RPM bar
  rpmBar = lv_bar_create(screen);
  lv_obj_set_size(rpmBar, 440, 20);
  lv_obj_align(rpmBar, LV_ALIGN_TOP_MID, 0, 45);
  lv_bar_set_range(rpmBar, 0, 7000);
  lv_bar_set_value(rpmBar, 3000, LV_ANIM_OFF);

  lv_obj_set_style_bg_color(rpmBar, lv_color_hex(0x333333), LV_PART_MAIN);

  lv_obj_set_style_bg_color(rpmBar, lv_color_hex(0xFF3333), LV_PART_INDICATOR);

  // Speed
  speedLabel = lv_label_create(screen);
  lv_label_set_text(speedLabel, "45 MPH");
  lv_obj_align(speedLabel, LV_ALIGN_CENTER, 0, 0);

  // Boost
  boostLabel = lv_label_create(screen);
  lv_label_set_text(boostLabel, "BOOST: 11.6 PSI");
  lv_obj_align(boostLabel, LV_ALIGN_BOTTOM_LEFT, 20, -30);

  // Coolant temperature
  coolantLabel = lv_label_create(screen);
  lv_label_set_text(coolantLabel, "COOLANT: 194 F");
  lv_obj_align(coolantLabel, LV_ALIGN_BOTTOM_RIGHT, -20, -30);
}

void updateDashboard(float rpm, float speed, float boost, float coolant) {
  char buffer[64];

  snprintf(buffer, sizeof(buffer), "%.0f RPM", rpm);
  lv_label_set_text(rpmLabel, buffer);

  lv_bar_set_value(rpmBar, (int)rpm, LV_ANIM_OFF);

  snprintf(buffer, sizeof(buffer), "%.0f MPH", speed);
  lv_label_set_text(speedLabel, buffer);

  snprintf(buffer, sizeof(buffer), "BOOST: %.1f PSI", boost);
  lv_label_set_text(boostLabel, buffer);

  snprintf(buffer, sizeof(buffer), "COOLANT: %.0f F", coolant);
  lv_label_set_text(coolantLabel, buffer);
}