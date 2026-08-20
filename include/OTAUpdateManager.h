#ifndef OTA_UPDATE_MANAGER_H
#define OTA_UPDATE_MANAGER_H

#include <WiFi.h>
#include <ArduinoOTA.h>

class OTAUpdateManager {
private:
    bool otaEnabled;
    unsigned long otaStartTime;
    unsigned long otaTimeout;

public:
    OTAUpdateManager();

    void begin(const String& deviceName); // Prepares OTA but disabled
    void enable();                        // Enables OTA mode when triggered
    void handle();                        // Handles OTA process when active
    void disable();                       // Manually disable OTA mode
    bool isEnabled();                     // Returns current OTA state
};

#endif
