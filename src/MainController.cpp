#include "MainController.h"
#include "BoardConfig.h"
#include "BuildConfig.h"
#include "PinConfig.h"

MainController::MainController()
    : _audio(&_dac, &_audioProcessor),
      _boardComm(Serial2),
      _initialized(false),
      _lastHeartbeatMs(0) {}

void MainController::coordinateSystem() {
    Serial.begin(115200);
    delay(50);
    Serial.println("\n=== CalmNest Beta ESP32 S3 Boot ===");

    PinConfig::initialize();

#if CALMNEST_ENABLE_INPUT
    _input.begin(CalmNestBoard::ROTARY_A,
                 CalmNestBoard::ROTARY_B,
                 CalmNestBoard::ROTARY_BUTTON,
                 CalmNestBoard::WIRELESS_SWITCH,
                 CalmNestBoard::WIRELESS_SWITCH_ACTIVE_LOW);
#endif

#if CALMNEST_ENABLE_STORAGE
    if (!_storage.begin()) {
        Serial.println("[MainController] Storage unavailable. Audio files cannot be opened.");
    }
#endif

#if CALMNEST_ENABLE_BOARD_COMM
    if (!_boardComm.begin(CalmNestBoard::BOARD_UART_BAUD,
                          CalmNestBoard::BOARD_UART_RX,
                          CalmNestBoard::BOARD_UART_TX)) {
        Serial.println("[MainController] Board UART initialization failed.");
    }
#endif

#if CALMNEST_ENABLE_AUDIO
    if (!_audio.begin(_storage, CALMNEST_ENABLE_BOARD_COMM ? &_boardComm : nullptr)) {
        Serial.println("[MainController] Audio initialization incomplete.");
    }
    _audio.setWirelessEnabled(_input.wirelessEnabled());
#endif

#if CALMNEST_ENABLE_WIFI
    _wifi.begin();
#endif

#if CALMNEST_ENABLE_OTA
    _ota.begin("CalmNest-Beta-S3");
#endif

#if CALMNEST_ENABLE_DISPLAY
    _display.initialize();
#endif

#if CALMNEST_ENABLE_NFC
    if (!_nfc.begin()) {
        Serial.println("[MainController] NFC initialization failed.");
    }
#endif

#if CALMNEST_ENABLE_POWER
    _power.begin(CalmNestBoard::BATTERY_SENSE,
                 CalmNestBoard::BATTERY_SENSE_ENABLE,
                 CalmNestBoard::CHARGE_STATUS,
                 CalmNestBoard::STANDBY_STATUS,
                 CalmNestBoard::BATTERY_DIVIDER_RATIO);
#endif

    printFeatureStatus();
    _initialized = true;
    Serial.println("[MainController] Initialization complete.");
}

void MainController::manageRuntime() {
    if (!_initialized) return;

#if CALMNEST_ENABLE_INPUT
    _input.update();
    if (_input.wasPressed()) {
        Serial.println("[Input] Rotary button pressed.");
    }
    const int encoderDelta = _input.consumeEncoderDelta();
    if (encoderDelta != 0) {
        Serial.printf("[Input] Encoder delta: %d\n", encoderDelta);
    }
    if (_input.wirelessStateChanged()) {
        const bool wireless = _input.wirelessEnabled();
        Serial.printf("[Input] Wireless mode: %s\n", wireless ? "enabled" : "disabled");
#if CALMNEST_ENABLE_AUDIO
        _audio.setWirelessEnabled(wireless);
#endif
    }
#endif

#if CALMNEST_ENABLE_AUDIO
    _audio.update();
#endif

#if CALMNEST_ENABLE_OTA
    _ota.handle();
#endif

#if CALMNEST_ENABLE_DISPLAY
    _display.update();
#endif

#if CALMNEST_ENABLE_NFC
    _nfc.loop();
#endif

#if CALMNEST_ENABLE_POWER
    _power.update();
#endif

#if CALMNEST_ENABLE_BOARD_COMM
    _boardComm.update();
    if (_boardComm.hasLine()) {
        Serial.printf("[BoardComm] RX: %s\n", _boardComm.readLine().c_str());
    }
#endif

    if ((millis() - _lastHeartbeatMs) >= 5000) {
        _lastHeartbeatMs = millis();
        Serial.println("[MainController] Runtime active.");
    }

    delay(1);
}

bool MainController::isInitialized() const {
    return _initialized;
}

void MainController::printFeatureStatus() {
    Serial.printf("[Build] Storage: %s\n", CALMNEST_ENABLE_STORAGE ? "enabled" : "disabled");
    Serial.printf("[Build] Audio: %s\n", CALMNEST_ENABLE_AUDIO ? "enabled" : "disabled");
    Serial.printf("[Build] WiFi: %s\n", CALMNEST_ENABLE_WIFI ? "enabled" : "disabled");
    Serial.printf("[Build] OTA: %s\n", CALMNEST_ENABLE_OTA ? "enabled" : "disabled");
    Serial.printf("[Build] Input: %s\n", CALMNEST_ENABLE_INPUT ? "enabled" : "disabled");
    Serial.printf("[Build] Display: %s\n", CALMNEST_ENABLE_DISPLAY ? "enabled" : "disabled pending fitted display confirmation");
    Serial.printf("[Build] NFC: %s\n", CALMNEST_ENABLE_NFC ? "enabled" : "disabled");
    Serial.printf("[Build] Power monitor: %s\n", CALMNEST_ENABLE_POWER ? "enabled" : "disabled");
    Serial.printf("[Build] Board UART: %s\n", CALMNEST_ENABLE_BOARD_COMM ? "enabled" : "disabled");
}
