#include "display.h"
#include "app_config.h"
#include "drivers/lcd_st77922.h"

#include <Arduino.h>
#include <esp_heap_caps.h>
#include <lvgl.h>

static uint32_t getTick() { return millis(); }

static void flushDisplay(lv_display_t *display, const lv_area_t *area,
                         uint8_t *pixels) {

  lcd_draw(area->x1, area->y1, area->x2, area->y2,
           reinterpret_cast<uint16_t *>(pixels), lv_area_get_width(area));

  lv_display_flush_ready(display);
}

bool initializeDisplay() {
  lv_init();
  lv_tick_set_cb(getTick);

  pinMode(LCD_PIN_BL, OUTPUT);
  digitalWrite(LCD_PIN_BL, LOW);

  if (!lcd_init()) {
    return false;
  }

  const size_t bufferSize = LCD_NATIVE_W * LCD_NATIVE_H * 2;

  void *buffer = heap_caps_malloc(bufferSize, MALLOC_CAP_SPIRAM);

  if (buffer == nullptr) {
    return false;
  }

  lv_display_t *display = lv_display_create(LCD_NATIVE_W, LCD_NATIVE_H);

  lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565);

  lv_display_set_buffers(display, buffer, nullptr, bufferSize,
                         LV_DISPLAY_RENDER_MODE_FULL);

  lv_display_set_flush_cb(display, flushDisplay);

  digitalWrite(LCD_PIN_BL, HIGH);

  return true;
}