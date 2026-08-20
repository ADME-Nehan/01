#include "WiFiManager.h"

WiFiManager::WiFiManager() : connected(false) {}

void WiFiManager::begin() {
    prefs.begin("wifi", false);
    ssid = prefs.getString("ssid", "");
    password = prefs.getString("password", "");
    prefs.end();

    if (ssid.isEmpty() || password.isEmpty()) {
        Serial.println("[WiFiManager] No saved Wi-Fi credentials found.");
        return;
    }

    Serial.printf("[WiFiManager] Connecting to saved network: %s\n", ssid.c_str());
    WiFi.begin(ssid.c_str(), password.c_str());

    unsigned long startAttemptTime = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 10000) {
        Serial.print(".");
        delay(500);
    }

    if (WiFi.status() == WL_CONNECTED) {
        connected = true;
        Serial.printf("\n[WiFiManager] Connected! IP: %s\n", WiFi.localIP().toString().c_str());
    } else {
        connected = false;
        Serial.println("\n[WiFiManager] Connection failed.");
    }
}

bool WiFiManager::connect(const String& newSsid, const String& newPassword) {
    Serial.printf("[WiFiManager] Attempting connection to: %s\n", newSsid.c_str());
    WiFi.begin(newSsid.c_str(), newPassword.c_str());

    unsigned long startAttemptTime = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 10000) {
        Serial.print(".");
        delay(500);
    }

    if (WiFi.status() == WL_CONNECTED) {
        connected = true;
        ssid = newSsid;
        password = newPassword;

        prefs.begin("wifi", false);
        prefs.putString("ssid", ssid);
        prefs.putString("password", password);
        prefs.end();

        Serial.printf("\n[WiFiManager] Connected and saved! IP: %s\n", WiFi.localIP().toString().c_str());
        return true;
    } else {
        connected = false;
        Serial.println("\n[WiFiManager] Connection failed.");
        return false;
    }
}

void WiFiManager::disconnect() {
    WiFi.disconnect(true);
    connected = false;
    Serial.println("[WiFiManager] Disconnected from Wi-Fi.");
}

bool WiFiManager::isConnected() {
    return WiFi.status() == WL_CONNECTED;
}

String WiFiManager::getLocalIP() {
    if (WiFi.status() == WL_CONNECTED)
        return WiFi.localIP().toString();
    return "Not Connected";
}

void WiFiManager::clearCredentials() {
    prefs.begin("wifi", false);
    prefs.clear();
    prefs.end();
    Serial.println("[WiFiManager] Cleared saved credentials.");
}

void WiFiManager::reconnect() {
    if (!ssid.isEmpty() && !password.isEmpty()) {
        Serial.printf("[WiFiManager] Reconnecting to %s...\n", ssid.c_str());
        connect(ssid, password);
    } else {
        Serial.println("[WiFiManager] No saved credentials to reconnect.");
    }
}

void WiFiManager::printStatus() {
    if (WiFi.status() == WL_CONNECTED) {
        Serial.printf("[WiFiManager] Connected to %s, IP: %s\n",
                      ssid.c_str(), WiFi.localIP().toString().c_str());
    } else {
        Serial.println("[WiFiManager] Not connected.");
    }
}
