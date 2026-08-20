#ifndef CALMNEST_INPUT_MANAGER_H
#define CALMNEST_INPUT_MANAGER_H

#include <Arduino.h>

class InputManager {
public:
    InputManager();

    void begin(int encoderA,
               int encoderB,
               int buttonPin,
               int wirelessSwitchPin,
               bool wirelessSwitchActiveLow = true);
    void update();

    bool wasPressed();
    bool isPressed() const;
    int consumeEncoderDelta();

    bool wirelessEnabled() const;
    bool wirelessStateChanged();

private:
    int _encoderA;
    int _encoderB;
    int _buttonPin;
    int _wirelessSwitchPin;
    bool _wirelessSwitchActiveLow;
    bool _configured;

    uint8_t _lastEncoderState;
    int _encoderQuarterSteps;
    int _encoderDelta;

    bool _buttonStable;
    bool _buttonLastRaw;
    bool _pressEvent;
    unsigned long _buttonLastChangeMs;

    bool _wirelessStable;
    bool _wirelessLastRaw;
    bool _wirelessChanged;
    unsigned long _wirelessLastChangeMs;

    static constexpr unsigned long DEBOUNCE_MS = 25;
};

#endif
