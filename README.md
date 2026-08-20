# CalmNest Beta ESP32 S3 Main Controller

## Purpose

This project is the S3 side of the CalmNest Beta dual MCU firmware. The handover baseline provides a reproducible architecture and safe default build while keeping hardware mappings that still require V1.7 board confirmation disabled.

## Implemented baseline

* Main runtime coordinator
* SD storage manager
* PCM audio buffering path
* I2S output manager
* User button manager with debounce
* WiFi credential storage and connection manager
* OTA service manager
* Inter MCU line transport class
* Battery ADC monitor class
* PN532 manager using the supported Adafruit I2C constructor model
* Legacy CO5300 QSPI display reference driver
* Generated UI reference source retained under `src/ui`

## Default feature state

See `include/BuildConfig.h`.

Enabled by default:

* Storage
* Audio
* WiFi
* OTA
* User input

Disabled pending hardware confirmation:

* Display
* NFC
* Battery monitor
* Inter MCU UART

## Important display note

Project records available during handover are inconsistent about the final Beta display controller and interface. The retained CO5300 driver is therefore a legacy source reference, not a claim that the fitted V1.7 display has been validated with that driver.

## UI note

The generated UI source in `src/ui` references EEZ framework dependencies that were not included in the received repository snapshot. It is excluded from the default build. The original SquareLine project is a separate handover asset.

## Build

From this folder:

```bash
pio run -e esp32-s3-devkitm-1
```

Full instructions are in the package root at `docs/BUILD_INSTRUCTIONS.md`.
