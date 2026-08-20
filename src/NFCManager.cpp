#include "NFCManager.h"
#include "BoardConfig.h"

NFCManager::NFCManager()
    : _nfc(nullptr),
      _initialized(false),
      _tagAvailable(false),
      _lastUID("") {}

NFCManager::~NFCManager() {
    delete _nfc;
    _nfc = nullptr;
}

bool NFCManager::begin() {
    if (_initialized) return true;

    // Adafruit PN532 I2C mode requires valid IRQ and reset pin arguments.
    // The released V1.7 pin map must be confirmed before this feature is enabled.
    if (CalmNestBoard::NFC_SDA < 0 || CalmNestBoard::NFC_SCL < 0 ||
        CalmNestBoard::NFC_IRQ < 0 || CalmNestBoard::NFC_RESET < 0) {
        Serial.println("[NFCManager] NFC pin map is not validated. NFC remains disabled.");
        return false;
    }

    Wire.begin(CalmNestBoard::NFC_SDA, CalmNestBoard::NFC_SCL);

    delete _nfc;
    _nfc = new Adafruit_PN532(
        static_cast<uint8_t>(CalmNestBoard::NFC_IRQ),
        static_cast<uint8_t>(CalmNestBoard::NFC_RESET),
        &Wire);

    if (_nfc == nullptr || !_nfc->begin()) {
        Serial.println("[NFCManager] PN532 interface initialization failed.");
        delete _nfc;
        _nfc = nullptr;
        return false;
    }

    const uint32_t versionData = _nfc->getFirmwareVersion();
    if (!versionData) {
        Serial.println("[NFCManager] PN532 not found. Check wiring and interface mode.");
        delete _nfc;
        _nfc = nullptr;
        return false;
    }

    Serial.printf("[NFCManager] PN532 detected (Firmware v%u.%u)\n",
                  static_cast<unsigned>((versionData >> 16) & 0xFF),
                  static_cast<unsigned>((versionData >> 8) & 0xFF));

    if (!_nfc->SAMConfig()) {
        Serial.println("[NFCManager] PN532 SAM configuration failed.");
        delete _nfc;
        _nfc = nullptr;
        return false;
    }

    _initialized = true;
    Serial.println("[NFCManager] NFC module initialized.");
    return true;
}

bool NFCManager::detectTag(uint16_t timeoutMs) {
    if (!_initialized || _nfc == nullptr) return false;

    uint8_t uid[7] = {0};
    uint8_t uidLength = 0;

    const bool success = _nfc->readPassiveTargetID(
        PN532_MIFARE_ISO14443A, uid, &uidLength, timeoutMs);

    if (!success) {
        _tagAvailable = false;
        return false;
    }

    _lastUID = "";
    for (uint8_t i = 0; i < uidLength; ++i) {
        if (uid[i] < 0x10) _lastUID += "0";
        _lastUID += String(uid[i], HEX);
    }
    _lastUID.toUpperCase();
    _tagAvailable = true;
    Serial.printf("[NFCManager] Tag detected: %s\n", _lastUID.c_str());
    return true;
}

String NFCManager::readTagUID() {
    if (!_tagAvailable) detectTag();
    return _lastUID;
}

void NFCManager::loop() {
    detectTag();
}

String NFCManager::getLastDetectedUID() const {
    return _lastUID;
}

bool NFCManager::isTagAvailable() const {
    return _tagAvailable;
}

bool NFCManager::isInitialized() const {
    return _initialized;
}
