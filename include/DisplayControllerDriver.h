#ifndef DISPLAY_DRIVER_H
#define DISPLAY_DRIVER_H

#include <Arduino.h>
#include <Arduino_GFX_Library.h>  // QSPI display driver support
#include "lvgl.h"

class DisplayDriver {
private:
    Arduino_GFX *gfx;           // Main GFX instance
    Arduino_ESP32QSPI *bus;          // QSPI interface for C05300
    bool initialized;
    uint8_t brightnessLevel;

    static void lvglFlushCallback(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p);

public:
    DisplayDriver();

    void initialize();
    void setBrightness(uint8_t level);
    void update();
    void clear(uint16_t color = 0x0000);
    void renderTest();
    void sleepMode(bool enable);
};

#endif
