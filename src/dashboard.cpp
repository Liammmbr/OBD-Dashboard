#include "dashboard.h"
#include <lvgl.h>

// ==================== LAYOUT ====================

// RPM container
static constexpr int RPM_X = 0;
static constexpr int RPM_Y = 20;
static constexpr int RPM_WIDTH = 280;
static constexpr int RPM_HEIGHT = 140;

// RPM children
static constexpr int RPM_LABEL_X = 0;
static constexpr int RPM_LABEL_Y = -20;
static constexpr int RPM_CAPTION_X = 0;
static constexpr int RPM_CAPTION_Y = 14;
static constexpr int RPM_BAR_X = 0;
static constexpr int RPM_BAR_Y = 46;

// RPM segments
static constexpr int RPM_SEGMENT_COUNT = 20;
static constexpr int RPM_SEGMENT_WIDTH = 11;
static constexpr int RPM_SEGMENT_HEIGHT = 20;
static constexpr int RPM_SEGMENT_GAP = 3;

// Boost container
static constexpr int BOOST_X = 0;
static constexpr int BOOST_Y = 170;
static constexpr int BOOST_WIDTH = 280;
static constexpr int BOOST_HEIGHT = 140;

// Boost children
static constexpr int BOOST_LABEL_X = 0;
static constexpr int BOOST_LABEL_Y = -20;
static constexpr int BOOST_CAPTION_X = 0;
static constexpr int BOOST_CAPTION_Y = 14;
static constexpr int BOOST_BAR_X = 0;
static constexpr int BOOST_BAR_Y = 44;
static constexpr int BOOST_BAR_WIDTH = 260;
static constexpr int BOOST_BAR_HEIGHT = 8;

// Coolant temperature container
static constexpr int COOLANT_TEMP_X = 10;
static constexpr int COOLANT_TEMP_Y = -30;
static constexpr int COOLANT_TEMP_WIDTH = 140;
static constexpr int COOLANT_TEMP_HEIGHT = 80;

// Coolant temperature children
static constexpr int COOLANT_TEMP_LABEL_X = 0;
static constexpr int COOLANT_TEMP_LABEL_Y = -10;
static constexpr int COOLANT_TEMP_BAR_X = 0;
static constexpr int COOLANT_TEMP_BAR_Y = 20;
static constexpr int COOLANT_TEMP_BAR_WIDTH = 120;
static constexpr int COOLANT_TEMP_BAR_HEIGHT = 8;

// Speed container
static constexpr int SPEED_X = -10;
static constexpr int SPEED_Y = -30;
static constexpr int SPEED_WIDTH = 140;
static constexpr int SPEED_HEIGHT = 80;

// Speed children
static constexpr int SPEED_LABEL_X = 0;
static constexpr int SPEED_LABEL_Y = -10;
static constexpr int SPEED_CAPTION_X = 0;
static constexpr int SPEED_CAPTION_Y = 20;

// ==================== COLORS ====================

static constexpr uint32_t BG_COLOR = 0x101010;
static constexpr uint32_t TEXT_COLOR = 0xFFFFFF;
static constexpr uint32_t CAPTION_COLOR = 0x999999;

static constexpr uint32_t BAR_BG_COLOR = 0x303030;
static constexpr uint32_t BAR_FILL_COLOR = 0xE34C4C;

// RPM segment colors
static constexpr uint32_t RPM_GREEN = 0x22C55E;
static constexpr uint32_t RPM_YELLOW = 0xEAB308;
static constexpr uint32_t RPM_RED = 0xEF4444;
static constexpr uint32_t RPM_INACTIVE = 0x292929;

// ==================== GAUGE LIMITS ====================

static constexpr int MIN_RPM = 0;
static constexpr int MAX_RPM = 6500;

static constexpr int MIN_BOOST = 0;
static constexpr int MAX_BOOST = 50;

static constexpr int MIN_COOLANT_TEMP = 50;
static constexpr int MAX_COOLANT_TEMP = 250;

// RPM color zones
static constexpr int RPM_GREEN_SEGMENTS = 10;
static constexpr int RPM_YELLOW_SEGMENTS = 6;

// ==================== STRUCTS ====================

struct Gauge {
  lv_obj_t *container = nullptr;
  lv_obj_t *label = nullptr;
  lv_obj_t *bar = nullptr;
  lv_obj_t *caption = nullptr;
};

// ==================== DASHBOARD OBJECTS ====================

static Gauge rpm;
static Gauge boost;
static Gauge coolantTemp;
static Gauge speed;

static lv_obj_t *rpmSegments[RPM_SEGMENT_COUNT] = {};

// ==================== HELPER FUNCTIONS ====================

static lv_obj_t *createContainer(lv_obj_t *parent, int width, int height,
                                 lv_align_t alignment, int x, int y) {

  lv_obj_t *container = lv_obj_create(parent);

  lv_obj_remove_style_all(container);
  lv_obj_set_size(container, width, height);
  lv_obj_align(container, alignment, x, y);

  return container;
}

static lv_obj_t *createLabel(lv_obj_t *parent, const char *text,
                             const lv_font_t *font, uint32_t color, int x,
                             int y) {

  lv_obj_t *label = lv_label_create(parent);

  lv_label_set_text(label, text);

  lv_obj_set_style_text_color(label, lv_color_hex(color), 0);

  lv_obj_set_style_text_font(label, font, 0);

  lv_obj_align(label, LV_ALIGN_CENTER, x, y);

  return label;
}

static lv_obj_t *createBar(lv_obj_t *parent, int width, int height,
                           int minValue, int maxValue, int initialValue, int x,
                           int y) {

  lv_obj_t *bar = lv_bar_create(parent);

  lv_obj_remove_style_all(bar);

  lv_obj_set_size(bar, width, height);

  lv_bar_set_range(bar, minValue, maxValue);
  lv_bar_set_value(bar, initialValue, LV_ANIM_OFF);

  // Background
  lv_obj_set_style_bg_color(bar, lv_color_hex(BAR_BG_COLOR), LV_PART_MAIN);

  lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_MAIN);

  lv_obj_set_style_radius(bar, 4, LV_PART_MAIN);

  // Indicator
  lv_obj_set_style_bg_color(bar, lv_color_hex(BAR_FILL_COLOR),
                            LV_PART_INDICATOR);

  lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_INDICATOR);

  lv_obj_set_style_radius(bar, 4, LV_PART_INDICATOR);

  lv_obj_align(bar, LV_ALIGN_CENTER, x, y);

  return bar;
}

// ==================== RPM SHIFT LIGHTS ====================

static uint32_t getRPMSegmentColor(int index, float value) {

  float threshold =
      MIN_RPM + (MAX_RPM - MIN_RPM) * (index + 1.0f) / RPM_SEGMENT_COUNT;

  // Segment is inactive
  if (value < threshold) {
    return RPM_INACTIVE;
  }

  // Green zone
  if (index < RPM_GREEN_SEGMENTS) {
    return RPM_GREEN;
  }

  // Yellow zone
  if (index < RPM_GREEN_SEGMENTS + RPM_YELLOW_SEGMENTS) {
    return RPM_YELLOW;
  }

  // Red zone
  return RPM_RED;
}

static void createRPMBar(lv_obj_t *parent) {

  constexpr int totalWidth = RPM_SEGMENT_COUNT * RPM_SEGMENT_WIDTH +
                             (RPM_SEGMENT_COUNT - 1) * RPM_SEGMENT_GAP;

  // Parent container for all RPM segments
  rpm.bar = createContainer(parent, totalWidth, RPM_SEGMENT_HEIGHT,
                            LV_ALIGN_CENTER, RPM_BAR_X, RPM_BAR_Y);

  for (int i = 0; i < RPM_SEGMENT_COUNT; i++) {

    rpmSegments[i] = lv_obj_create(rpm.bar);

    lv_obj_remove_style_all(rpmSegments[i]);

    lv_obj_set_size(rpmSegments[i], RPM_SEGMENT_WIDTH, RPM_SEGMENT_HEIGHT);

    lv_obj_set_style_bg_opa(rpmSegments[i], LV_OPA_COVER, 0);

    lv_obj_set_style_bg_color(rpmSegments[i], lv_color_hex(RPM_INACTIVE), 0);

    lv_obj_set_style_radius(rpmSegments[i], 2, 0);

    int x = i * (RPM_SEGMENT_WIDTH + RPM_SEGMENT_GAP);

    lv_obj_align(rpmSegments[i], LV_ALIGN_LEFT_MID, x, 0);
  }
}

static void updateRPMBar(float value) {

  for (int i = 0; i < RPM_SEGMENT_COUNT; i++) {

    uint32_t color = getRPMSegmentColor(i, value);

    lv_obj_set_style_bg_color(rpmSegments[i], lv_color_hex(color), 0);
  }
}

// ==================== CREATE COMPONENTS ====================

static void createRPM(lv_obj_t *screen) {

  // RPM container
  rpm.container = createContainer(screen, RPM_WIDTH, RPM_HEIGHT,
                                  LV_ALIGN_TOP_MID, RPM_X, RPM_Y);

  // RPM value
  rpm.label = createLabel(rpm.container, "3000", &lv_font_montserrat_48,
                          TEXT_COLOR, RPM_LABEL_X, RPM_LABEL_Y);

  // RPM caption
  rpm.caption = createLabel(rpm.container, "RPM", &lv_font_montserrat_16,
                            CAPTION_COLOR, RPM_CAPTION_X, RPM_CAPTION_Y);

  // Segmented RPM shift lights
  createRPMBar(rpm.container);

  updateRPMBar(3000);
}

static void createBoost(lv_obj_t *screen) {

  // Boost container
  boost.container = createContainer(screen, BOOST_WIDTH, BOOST_HEIGHT,
                                    LV_ALIGN_TOP_MID, BOOST_X, BOOST_Y);

  // Boost value
  boost.label = createLabel(boost.container, "22 PSI", &lv_font_montserrat_48,
                            TEXT_COLOR, BOOST_LABEL_X, BOOST_LABEL_Y);

  // Boost caption
  boost.caption = createLabel(boost.container, "BOOST", &lv_font_montserrat_16,
                              CAPTION_COLOR, BOOST_CAPTION_X, BOOST_CAPTION_Y);

  // Boost bar
  boost.bar = createBar(boost.container, BOOST_BAR_WIDTH, BOOST_BAR_HEIGHT,
                        MIN_BOOST, MAX_BOOST, 22, BOOST_BAR_X, BOOST_BAR_Y);
}

static void createCoolantTemp(lv_obj_t *screen) {

  // Coolant temperature container
  coolantTemp.container =
      createContainer(screen, COOLANT_TEMP_WIDTH, COOLANT_TEMP_HEIGHT,
                      LV_ALIGN_BOTTOM_LEFT, COOLANT_TEMP_X, COOLANT_TEMP_Y);

  // Coolant temperature value
  coolantTemp.label =
      createLabel(coolantTemp.container, "183 °F", &lv_font_montserrat_32,
                  TEXT_COLOR, COOLANT_TEMP_LABEL_X, COOLANT_TEMP_LABEL_Y);

  // Coolant temperature bar
  coolantTemp.bar =
      createBar(coolantTemp.container, COOLANT_TEMP_BAR_WIDTH,
                COOLANT_TEMP_BAR_HEIGHT, MIN_COOLANT_TEMP, MAX_COOLANT_TEMP,
                183, COOLANT_TEMP_BAR_X, COOLANT_TEMP_BAR_Y);
}

static void createSpeed(lv_obj_t *screen) {

  // Speed container
  speed.container = createContainer(screen, SPEED_WIDTH, SPEED_HEIGHT,
                                    LV_ALIGN_BOTTOM_RIGHT, SPEED_X, SPEED_Y);

  // Speed value
  speed.label = createLabel(speed.container, "54 MPH", &lv_font_montserrat_32,
                            TEXT_COLOR, SPEED_LABEL_X, SPEED_LABEL_Y);

  // Speed caption
  speed.caption = createLabel(speed.container, "SPEED", &lv_font_montserrat_16,
                              CAPTION_COLOR, SPEED_CAPTION_X, SPEED_CAPTION_Y);
}

// ==================== UPDATE COMPONENTS ====================

static void updateRPM(float value) {

  lv_label_set_text_fmt(rpm.label, "%d", static_cast<int>(value));

  updateRPMBar(value);
}

static void updateBoost(float value) {

  lv_bar_set_value(boost.bar, static_cast<int>(value), LV_ANIM_ON);

  lv_label_set_text_fmt(boost.label, "%d PSI", static_cast<int>(value));
}

static void updateCoolantTemp(float value) {

  lv_bar_set_value(coolantTemp.bar, static_cast<int>(value), LV_ANIM_ON);

  lv_label_set_text_fmt(coolantTemp.label, "%d °F", static_cast<int>(value));
}

static void updateSpeed(float value) {

  lv_label_set_text_fmt(speed.label, "%d MPH", static_cast<int>(value));
}

// ==================== DASHBOARD FUNCTIONS ====================

void createDashboard(void) {

  lv_obj_t *screen = lv_screen_active();

  lv_obj_set_style_bg_color(screen, lv_color_hex(BG_COLOR), 0);

  createRPM(screen);
  createBoost(screen);
  createCoolantTemp(screen);
  createSpeed(screen);
}

void updateDashboard(float rpmValue, float boostValue, float coolantTempValue,
                     float speedValue) {

  updateRPM(rpmValue);
  updateBoost(boostValue);
  updateCoolantTemp(coolantTempValue);
  updateSpeed(speedValue);
}