#include "OTAUpdateManager.h"

OTAUpdateManager::OTAUpdateManager()
    : otaEnabled(false), otaStartTime(0), otaTimeout(60000) {} // 60s active window

void OTAUpdateManager::begin(const String& deviceName) {
    ArduinoOTA.setHostname(deviceName.c_str());

    //signal from 
    ArduinoOTA.onStart([]() {
        String type = (ArduinoOTA.getCommand() == U_FLASH) ? "Firmware" : "Filesystem";
        Serial.println("[OTA] Starting " + type + " update...");
    });

    ArduinoOTA.onEnd([]() {
        Serial.println("[OTA] Update complete. Restarting...");
    });

    ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
        Serial.printf("[OTA] Progress: %u%%\r", (progress * 100) / total);
    });

    ArduinoOTA.onError([](ota_error_t error) {
        Serial.printf("[OTA] Error [%u]: ", error);
        if (error == OTA_AUTH_ERROR) Serial.println("Auth failed");
        else if (error == OTA_BEGIN_ERROR) Serial.println("Begin failed");
        else if (error == OTA_CONNECT_ERROR) Serial.println("Connect failed");
        else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive failed");
        else if (error == OTA_END_ERROR) Serial.println("End failed");
    });

    ArduinoOTA.begin();
    Serial.println("[OTA] Initialized, waiting for activation...");
}

void OTAUpdateManager::enable() {
    otaEnabled = true;
    otaStartTime = millis();
    Serial.println("[OTA] OTA mode enabled for 60 seconds.");
}

void OTAUpdateManager::handle() {
    if (otaEnabled) {
        ArduinoOTA.handle();
        if (millis() - otaStartTime > otaTimeout) {
            disable();
        }
    }
}

void OTAUpdateManager::disable() {
    otaEnabled = false;
    Serial.println("[OTA] OTA mode disabled.");
}

bool OTAUpdateManager::isEnabled() {
    return otaEnabled;
}
