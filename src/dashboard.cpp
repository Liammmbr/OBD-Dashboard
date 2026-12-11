#include "dashboard.h"
#include <lvgl.h>

// ==================== LAYOUT ====================

// Title
static constexpr int TITLE_X = 0;
static constexpr int TITLE_Y = 10;

// RPM container
static constexpr int RPM_X = 0;
static constexpr int RPM_Y = 50;
static constexpr int RPM_WIDTH = 280;
static constexpr int RPM_HEIGHT = 60;

// Boost container
static constexpr int BOOST_X = 0;
static constexpr int BOOST_Y = 150;
static constexpr int BOOST_WIDTH = 280;
static constexpr int BOOST_HEIGHT = 150;

// Boost child offsets
static constexpr int BOOST_BAR_X = 0;
static constexpr int BOOST_BAR_Y = 0;
static constexpr int BOOST_LABEL_X = 0;
static constexpr int BOOST_LABEL_Y = 100;

// Coolant temperature container
static constexpr int COOLANT_TEMP_X = 10;
static constexpr int COOLANT_TEMP_Y = -10;
static constexpr int COOLANT_TEMP_WIDTH = 160;
static constexpr int COOLANT_TEMP_HEIGHT = 50;

// ==================== COLORS ====================

static constexpr uint32_t BG_COLOR = 0x101010;
static constexpr uint32_t TEXT_COLOR = 0xFFFFFF;

// ==================== GAUGE LIMITS ====================

static constexpr int MIN_BOOST = 0;
static constexpr int MAX_BOOST = 50;

// ==================== STRUCTS ====================

struct Gauge {
  lv_obj_t *container = nullptr;
  lv_obj_t *label = nullptr;
  lv_obj_t *bar = nullptr;
};

// ==================== DASHBOARD OBJECTS ====================

static Gauge rpm;
static Gauge boost;
static Gauge coolantTemp;

// ==================== HELPER FUNCTIONS ====================

static lv_obj_t *createContainer(lv_obj_t *parent, int width, int height,
                                 lv_align_t alignment, int x, int y) {

  lv_obj_t *container = lv_obj_create(parent);

  lv_obj_remove_style_all(container);
  // lv_obj_remove_flag(container, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_size(container, width, height);
  lv_obj_align(container, alignment, x, y);

  return container;
}

// ==================== CREATE COMPONENTS ====================

static void createTitle(lv_obj_t *screen) {
  lv_obj_t *title = lv_label_create(screen);

  lv_label_set_text(title, "OBD-II Dashboard");
  lv_obj_set_style_text_color(title, lv_color_hex(TEXT_COLOR), 0);
  lv_obj_align(title, LV_ALIGN_TOP_MID, TITLE_X, TITLE_Y);
}

static void createRPM(lv_obj_t *screen) {
  // RPM container
  rpm.container = createContainer(screen, RPM_WIDTH, RPM_HEIGHT,
                                  LV_ALIGN_TOP_MID, RPM_X, RPM_Y);

  // RPM label
  rpm.label = lv_label_create(rpm.container);

  lv_label_set_text(rpm.label, "3000");
  lv_obj_set_style_text_color(rpm.label, lv_color_hex(TEXT_COLOR), 0);
  lv_obj_set_style_text_font(rpm.label, &lv_font_montserrat_48, 0);
  lv_obj_align(rpm.label, LV_ALIGN_CENTER, 0, 0);
}

static void createBoost(lv_obj_t *screen) {
  // Boost container
  boost.container = createContainer(screen, BOOST_WIDTH, BOOST_HEIGHT,
                                    LV_ALIGN_TOP_MID, BOOST_X, BOOST_Y);

  // Boost bar
  boost.bar = lv_bar_create(boost.container);

  lv_bar_set_range(boost.bar, MIN_BOOST, MAX_BOOST);
  lv_bar_set_value(boost.bar, 22, LV_ANIM_OFF);
  lv_obj_align(boost.bar, LV_ALIGN_TOP_MID, BOOST_BAR_X, BOOST_BAR_Y);

  // Boost label
  boost.label = lv_label_create(boost.container);

  lv_label_set_text(boost.label, "22 PSI");
  lv_obj_set_style_text_color(boost.label, lv_color_hex(TEXT_COLOR), 0);
  lv_obj_set_style_text_font(boost.label, &lv_font_montserrat_32, 0);
  lv_obj_align(boost.label, LV_ALIGN_TOP_MID, BOOST_LABEL_X, BOOST_LABEL_Y);
}

static void createCoolantTemp(lv_obj_t *screen) {
  // Coolant temperature container
  coolantTemp.container =
      createContainer(screen, COOLANT_TEMP_WIDTH, COOLANT_TEMP_HEIGHT,
                      LV_ALIGN_BOTTOM_LEFT, COOLANT_TEMP_X, COOLANT_TEMP_Y);

  // Coolant temperature label
  coolantTemp.label = lv_label_create(coolantTemp.container);

  lv_label_set_text(coolantTemp.label, "183 Deg");
  lv_obj_set_style_text_color(coolantTemp.label, lv_color_hex(TEXT_COLOR), 0);
  lv_obj_set_style_text_font(coolantTemp.label, &lv_font_montserrat_32, 0);
  lv_obj_align(coolantTemp.label, LV_ALIGN_BOTTOM_LEFT, 0, 0);
}

// ==================== UPDATE COMPONENTS ====================

static void updateRPM(float value) {
  lv_label_set_text_fmt(rpm.label, "%d", static_cast<int>(value));
}

static void updateBoost(float value) {
  lv_bar_set_value(boost.bar, static_cast<int>(value), LV_ANIM_ON);

  lv_label_set_text_fmt(boost.label, "%d PSI", static_cast<int>(value));
}

static void updateCoolantTemp(float value) {
  lv_label_set_text_fmt(coolantTemp.label, "%d Deg", static_cast<int>(value));
}

// ==================== DASHBOARD FUNCTIONS ====================

void createDashboard(void) {
  lv_obj_t *screen = lv_screen_active();

  lv_obj_set_style_bg_color(screen, lv_color_hex(BG_COLOR), 0);

  createTitle(screen);
  createRPM(screen);
  createBoost(screen);
  createCoolantTemp(screen);
}

void updateDashboard(float rpmValue, float boostValue, float coolantTempValue) {

  updateRPM(rpmValue);
  updateBoost(boostValue);
  updateCoolantTemp(coolantTempValue);
}
