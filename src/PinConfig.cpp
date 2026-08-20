#include "PinConfig.h"
#include <Arduino.h>
#include "BoardConfig.h"

void PinConfig::initialize() {
    // Inputs from physical controls.
    pinMode(CalmNestBoard::ROTARY_A, INPUT_PULLUP);
    pinMode(CalmNestBoard::ROTARY_B, INPUT_PULLUP);
    pinMode(CalmNestBoard::ROTARY_BUTTON, INPUT_PULLUP);
    pinMode(CalmNestBoard::WIRELESS_SWITCH, INPUT_PULLUP);

    // SD card detect input. The SDMMC bus itself is configured by StorageManager.
    pinMode(CalmNestBoard::SD_CARD_DETECT, INPUT_PULLUP);

    // Power and charger status/control pins.
    pinMode(CalmNestBoard::BATTERY_SENSE, INPUT);
    pinMode(CalmNestBoard::BATTERY_SENSE_ENABLE, OUTPUT);
    digitalWrite(CalmNestBoard::BATTERY_SENSE_ENABLE, LOW);
    pinMode(CalmNestBoard::CHARGE_STATUS, INPUT_PULLUP);
    pinMode(CalmNestBoard::STANDBY_STATUS, INPUT_PULLUP);

    // Display backlight is held off until a verified display profile is enabled.
    pinMode(CalmNestBoard::DISPLAY_BACKLIGHT_ENABLE, OUTPUT);
    digitalWrite(CalmNestBoard::DISPLAY_BACKLIGHT_ENABLE, LOW);
}
