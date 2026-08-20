#include "DisplayControllerDriver.h"
#include "BoardConfig.h"


// Constructor
DisplayDriver::DisplayDriver()
    : gfx(nullptr), bus(nullptr), initialized(false), brightnessLevel(80) {}


// Initialize Display
void DisplayDriver::initialize() {
    if (initialized) return;

    Serial.println("[DisplayDriver] Initializing legacy CO5300 QSPI profile...");

bus = new Arduino_ESP32QSPI(
    CalmNestBoard::DISPLAY_CS,
    CalmNestBoard::DISPLAY_SCK,
    CalmNestBoard::DISPLAY_D0,
    CalmNestBoard::DISPLAY_D1,
    CalmNestBoard::DISPLAY_D2,
    CalmNestBoard::DISPLAY_D3
);

gfx = new Arduino_CO5300(
    bus,
    CalmNestBoard::DISPLAY_RST,
    0,      // rotation
    466,    // LCD_WIDTH
    466,    // LCD_HEIGHT
    20, 0, 0, 0  // panel offsets
);

    if (!gfx->begin()) {
        Serial.println("[DisplayDriver] Display init failed!");
        return;
    }

    gfx->fillScreen(BLACK);
    gfx->setCursor(10, 10);
    gfx->setTextSize(2);
    gfx->setTextColor(WHITE);
    gfx->println("CalmNest Beta Booting...");

    initialized = true;
}

// ========================================
// LVGL flush callback (for rendering)
// ========================================
void DisplayDriver::lvglFlushCallback(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
    Arduino_GFX *gfx = (Arduino_GFX *)disp->user_data;
    if (!gfx) return;

    uint16_t w = (area->x2 - area->x1 + 1);
    uint16_t h = (area->y2 - area->y1 + 1);

    gfx->draw16bitRGBBitmap(area->x1, area->y1, (uint16_t *)&color_p->full, w, h);
    lv_disp_flush_ready(disp);
}

// ========================================
// Adjust Brightness
// ========================================
void DisplayDriver::setBrightness(uint8_t level) {
    brightnessLevel = ((level > 100U) ? 100U : level);
    if (gfx) {
        static_cast<Arduino_CO5300 *>(gfx)->setBrightness(
            static_cast<uint8_t>((brightnessLevel * 255U) / 100U));
    }
}

// ========================================
// Clear Screen
// ========================================
void DisplayDriver::clear(uint16_t color) {
    if (gfx) gfx->fillScreen(color);
}

// ========================================
// Render a Test Frame
// ========================================
void DisplayDriver::renderTest() {
    if (!gfx) return;
    gfx->fillScreen(BLACK);
    gfx->setCursor(60, 200);
    gfx->setTextSize(3);
    gfx->setTextColor(WHITE);
    gfx->println("CalmNest Ready");
}

// ========================================
// Update LVGL
// ========================================
void DisplayDriver::update() {
    lv_timer_handler();
}

// ========================================
// Sleep Mode Control
// ========================================
void DisplayDriver::sleepMode(bool enable) {
    if (!gfx) return;
    if (enable) gfx->displayOff();
    else gfx->displayOn();
}
