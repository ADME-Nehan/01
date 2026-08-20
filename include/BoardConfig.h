#ifndef CALMNEST_BOARD_CONFIG_H
#define CALMNEST_BOARD_CONFIG_H

// CalmNest Beta V1.7 GPIO map derived from the released Main Board schematic.
// This file is the firmware source of truth for the S3 board mapping.

namespace CalmNestBoard {

// User controls
constexpr int ROTARY_A = 18;
constexpr int ROTARY_B = 17;
constexpr int ROTARY_BUTTON = 21;
constexpr int WIRELESS_SWITCH = 47;
constexpr bool WIRELESS_SWITCH_ACTIVE_LOW = true;

// Wired audio I2S path to the Power Board
constexpr int I2S_BCLK = 1;
constexpr int I2S_LRCLK = 2;
constexpr int I2S_DATA_OUT = 3;
constexpr int AUDIO_SAMPLE_RATE = 44100;
constexpr int AUDIO_BITS_PER_SAMPLE = 16;
constexpr int AUDIO_CHANNELS = 2;

// SD card native SDMMC 1 bit interface
constexpr int SDMMC_CLK = 36;
constexpr int SDMMC_CMD = 35;
constexpr int SDMMC_D0 = 34;
constexpr int SD_CARD_DETECT = 33;
constexpr bool SD_CARD_DETECT_ACTIVE_LOW = true;

// Physical S3 to PICO D4 UART link through R21 and R22
// S3 TX0 GPIO37 -> PICO RX1 GPIO25
// PICO TX1 GPIO19 -> S3 RX0 GPIO48
constexpr int BOARD_UART_RX = 48;
constexpr int BOARD_UART_TX = 37;
constexpr unsigned long BOARD_UART_BAUD = 3000000UL;

// Power and charger status interface
constexpr int BATTERY_SENSE = 10;
constexpr int BATTERY_SENSE_ENABLE = 27;
constexpr int CHARGE_STATUS = 16;
constexpr int STANDBY_STATUS = 9;
constexpr float BATTERY_DIVIDER_RATIO = 13.0f / 3.0f;

// Touch controller
constexpr int TOUCH_INT = 11;
constexpr int TOUCH_SCL = 14;
constexpr int TOUCH_SDA = 15;
constexpr int TOUCH_RESET = 40;

// Display nets present on the V1.7 schematic. The fitted panel controller still
// needs hardware confirmation before CALMNEST_ENABLE_DISPLAY is enabled.
constexpr int DISPLAY_D0 = 41;
constexpr int DISPLAY_D1 = 5;
constexpr int DISPLAY_D2 = 6;
constexpr int DISPLAY_D3 = 7;
constexpr int DISPLAY_RESET = 8;
constexpr int DISPLAY_CS = 12;
constexpr int DISPLAY_TE = 13;
constexpr int DISPLAY_SCK = 38;
constexpr int DISPLAY_BACKLIGHT_ENABLE = 39;

// Compatibility alias used by the legacy display source.
constexpr int DISPLAY_RST = DISPLAY_RESET;

// NFC is physically assigned to the PICO D4 on V1.7, not to the S3.
// Keep invalid S3 values so the source remains buildable while the feature is off.
constexpr int NFC_SDA = -1;
constexpr int NFC_SCL = -1;
constexpr int NFC_IRQ = -1;
constexpr int NFC_RESET = -1;

}  // namespace CalmNestBoard

#endif
