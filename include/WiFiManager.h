#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>
#include <Preferences.h>

class WiFiManager {
private:
    String ssid;
    String password;
    Preferences prefs;
    bool connected;

public:
    WiFiManager();

    void begin();                         // Initialize and connect using saved credentials
    bool connect(const String& ssid, const String& password); // Manual connect from app
    void disconnect();                    // Disconnect from WiFi
    bool isConnected();                   // Check connection state
    String getLocalIP();                  // Return IP as string
    void clearCredentials();              // Clear stored WiFi data
    void reconnect();                     // Reconnect using stored credentials
    void printStatus();                   // Debug utility
};

#endif
