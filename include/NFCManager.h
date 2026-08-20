#pragma once

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_PN532.h>

class NFCManager {
public:
    NFCManager();
    ~NFCManager();

    bool begin();
    bool detectTag(uint16_t timeoutMs = 50);
    String readTagUID();
    void loop();
    String getLastDetectedUID() const;
    bool isTagAvailable() const;
    bool isInitialized() const;

private:
    Adafruit_PN532 *_nfc;
    bool _initialized;
    bool _tagAvailable;
    String _lastUID;
};
