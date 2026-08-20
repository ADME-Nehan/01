#include "InputManager.h"

InputManager::InputManager()
    : _encoderA(-1),
      _encoderB(-1),
      _buttonPin(-1),
      _wirelessSwitchPin(-1),
      _wirelessSwitchActiveLow(true),
      _configured(false),
      _lastEncoderState(0),
      _encoderQuarterSteps(0),
      _encoderDelta(0),
      _buttonStable(false),
      _buttonLastRaw(true),
      _pressEvent(false),
      _buttonLastChangeMs(0),
      _wirelessStable(false),
      _wirelessLastRaw(true),
      _wirelessChanged(false),
      _wirelessLastChangeMs(0) {}

void InputManager::begin(int encoderA,
                         int encoderB,
                         int buttonPin,
                         int wirelessSwitchPin,
                         bool wirelessSwitchActiveLow) {
    _encoderA = encoderA;
    _encoderB = encoderB;
    _buttonPin = buttonPin;
    _wirelessSwitchPin = wirelessSwitchPin;
    _wirelessSwitchActiveLow = wirelessSwitchActiveLow;

    if (_encoderA >= 0) pinMode(_encoderA, INPUT_PULLUP);
    if (_encoderB >= 0) pinMode(_encoderB, INPUT_PULLUP);
    if (_buttonPin >= 0) pinMode(_buttonPin, INPUT_PULLUP);
    if (_wirelessSwitchPin >= 0) pinMode(_wirelessSwitchPin, INPUT_PULLUP);

    const bool a = (_encoderA >= 0) ? digitalRead(_encoderA) : false;
    const bool b = (_encoderB >= 0) ? digitalRead(_encoderB) : false;
    _lastEncoderState = static_cast<uint8_t>((a ? 2U : 0U) | (b ? 1U : 0U));

    _buttonLastRaw = (_buttonPin >= 0) ? digitalRead(_buttonPin) : true;
    _buttonStable = !_buttonLastRaw;
    _buttonLastChangeMs = millis();

    _wirelessLastRaw = (_wirelessSwitchPin >= 0) ? digitalRead(_wirelessSwitchPin) : true;
    _wirelessStable = _wirelessSwitchActiveLow ? !_wirelessLastRaw : _wirelessLastRaw;
    _wirelessLastChangeMs = millis();

    _pressEvent = false;
    _wirelessChanged = false;
    _encoderQuarterSteps = 0;
    _encoderDelta = 0;
    _configured = true;
}

void InputManager::update() {
    if (!_configured) return;

    // Quadrature rotary decoder. Four valid transitions produce one detent.
    if (_encoderA >= 0 && _encoderB >= 0) {
        static constexpr int8_t transitionTable[16] = {
             0, -1,  1,  0,
             1,  0,  0, -1,
            -1,  0,  0,  1,
             0,  1, -1,  0
        };

        const uint8_t current = static_cast<uint8_t>((digitalRead(_encoderA) ? 2U : 0U) |
                                                      (digitalRead(_encoderB) ? 1U : 0U));
        const uint8_t index = static_cast<uint8_t>((_lastEncoderState << 2U) | current);
        _encoderQuarterSteps += transitionTable[index & 0x0FU];
        _lastEncoderState = current;

        if (_encoderQuarterSteps >= 4) {
            ++_encoderDelta;
            _encoderQuarterSteps = 0;
        } else if (_encoderQuarterSteps <= -4) {
            --_encoderDelta;
            _encoderQuarterSteps = 0;
        }
    }

    if (_buttonPin >= 0) {
        const bool raw = digitalRead(_buttonPin);
        if (raw != _buttonLastRaw) {
            _buttonLastRaw = raw;
            _buttonLastChangeMs = millis();
        }
        if ((millis() - _buttonLastChangeMs) >= DEBOUNCE_MS) {
            const bool pressed = !raw;
            if (pressed != _buttonStable) {
                _buttonStable = pressed;
                if (pressed) _pressEvent = true;
            }
        }
    }

    if (_wirelessSwitchPin >= 0) {
        const bool raw = digitalRead(_wirelessSwitchPin);
        if (raw != _wirelessLastRaw) {
            _wirelessLastRaw = raw;
            _wirelessLastChangeMs = millis();
        }
        if ((millis() - _wirelessLastChangeMs) >= DEBOUNCE_MS) {
            const bool active = _wirelessSwitchActiveLow ? !raw : raw;
            if (active != _wirelessStable) {
                _wirelessStable = active;
                _wirelessChanged = true;
            }
        }
    }
}

bool InputManager::wasPressed() {
    const bool event = _pressEvent;
    _pressEvent = false;
    return event;
}

bool InputManager::isPressed() const {
    return _buttonStable;
}

int InputManager::consumeEncoderDelta() {
    const int delta = _encoderDelta;
    _encoderDelta = 0;
    return delta;
}

bool InputManager::wirelessEnabled() const {
    return _wirelessStable;
}

bool InputManager::wirelessStateChanged() {
    const bool changed = _wirelessChanged;
    _wirelessChanged = false;
    return changed;
}
