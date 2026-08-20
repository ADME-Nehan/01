#ifndef MAIN_CONTROLLER_H
#define MAIN_CONTROLLER_H

#include <Arduino.h>
#include "AudioController.h"
#include "AudioProcessor.h"
#include "BoardComm.h"
#include "DACManager.h"
#include "DisplayControllerDriver.h"
#include "InputManager.h"
#include "NFCManager.h"
#include "OTAUpdateManager.h"
#include "PowerManager.h"
#include "StorageManager.h"
#include "WiFiManager.h"

class MainController {
public:
    MainController();
    void coordinateSystem();
    void manageRuntime();
    bool isInitialized() const;

private:
    StorageManager _storage;
    DACManager _dac;
    AudioProcessor _audioProcessor;
    AudioController _audio;
    WiFiManager _wifi;
    OTAUpdateManager _ota;
    DisplayDriver _display;
    NFCManager _nfc;
    InputManager _input;
    PowerManager _power;
    BoardComm _boardComm;

    bool _initialized;
    unsigned long _lastHeartbeatMs;

    void printFeatureStatus();
};

#endif
