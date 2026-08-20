#include "PowerManager.h"

PowerManager::PowerManager()
    : _sensePin(-1),
      _senseEnablePin(-1),
      _chargeStatusPin(-1),
      _standbyStatusPin(-1),
      _dividerRatio(1.0f),
      _batteryVoltage(0.0f),
      _available(false),
      _chargeState(ChargeState::Unknown),
      _lastSampleMs(0) {}

void PowerManager::begin(int sensePin,
                         int senseEnablePin,
                         int chargeStatusPin,
                         int standbyStatusPin,
                         float dividerRatio) {
    _sensePin = sensePin;
    _senseEnablePin = senseEnablePin;
    _chargeStatusPin = chargeStatusPin;
    _standbyStatusPin = standbyStatusPin;
    _dividerRatio = dividerRatio;

    _available = _sensePin >= 0 && _senseEnablePin >= 0 && _dividerRatio > 0.0f;
    if (!_available) return;

    pinMode(_sensePin, INPUT);
    pinMode(_senseEnablePin, OUTPUT);
    digitalWrite(_senseEnablePin, LOW);
    if (_chargeStatusPin >= 0) pinMode(_chargeStatusPin, INPUT_PULLUP);
    if (_standbyStatusPin >= 0) pinMode(_standbyStatusPin, INPUT_PULLUP);

    Serial.printf("[PowerManager] Battery monitor ready. Divider ratio %.3f.\n", _dividerRatio);
}

void PowerManager::update() {
    if (!_available || (millis() - _lastSampleMs) < 500UL) return;
    _lastSampleMs = millis();

    // V1.7 uses B_EN to energize the switched battery divider only while sampling.
    digitalWrite(_senseEnablePin, HIGH);
    delay(2);
    const uint32_t pinMillivolts = analogReadMilliVolts(_sensePin);
    digitalWrite(_senseEnablePin, LOW);
    _batteryVoltage = (static_cast<float>(pinMillivolts) / 1000.0f) * _dividerRatio;

    if (_chargeStatusPin >= 0 && _standbyStatusPin >= 0) {
        const bool chgActive = digitalRead(_chargeStatusPin) == LOW;
        const bool stbActive = digitalRead(_standbyStatusPin) == LOW;
        if (chgActive && !stbActive) {
            _chargeState = ChargeState::Charging;
        } else if (!chgActive && stbActive) {
            _chargeState = ChargeState::Complete;
        } else {
            _chargeState = ChargeState::IdleOrFault;
        }
    }
}

bool PowerManager::isAvailable() const {
    return _available;
}

float PowerManager::batteryVoltage() const {
    return _batteryVoltage;
}

bool PowerManager::isLowBattery(float threshold) const {
    return _available && _batteryVoltage > 0.0f && _batteryVoltage < threshold;
}

PowerManager::ChargeState PowerManager::chargeState() const {
    return _chargeState;
}
