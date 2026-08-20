#ifndef CALMNEST_POWER_MANAGER_H
#define CALMNEST_POWER_MANAGER_H

#include <Arduino.h>

class PowerManager {
public:
    enum class ChargeState {
        Unknown,
        Charging,
        Complete,
        IdleOrFault
    };

    PowerManager();

    void begin(int sensePin,
               int senseEnablePin,
               int chargeStatusPin,
               int standbyStatusPin,
               float dividerRatio);
    void update();

    bool isAvailable() const;
    float batteryVoltage() const;
    bool isLowBattery(float threshold = 3.3f) const;
    ChargeState chargeState() const;

private:
    int _sensePin;
    int _senseEnablePin;
    int _chargeStatusPin;
    int _standbyStatusPin;
    float _dividerRatio;
    float _batteryVoltage;
    bool _available;
    ChargeState _chargeState;
    unsigned long _lastSampleMs;
};

#endif
