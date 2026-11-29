#include "dashboard.h"
#include <lvgl.h>

void createDashboard(void) {
  lv_obj_t *screen = lv_screen_active();

  lv_obj_set_style_bg_color(screen, lv_color_hex(0x101010), 0);

  lv_obj_t *title = lv_label_create(screen);

  lv_label_set_text(title, "OBD-II Dashboard");

  lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), 0);

  lv_obj_center(title);
}