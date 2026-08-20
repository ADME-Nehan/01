#ifndef AUDIO_CONTROLLER_H
#define AUDIO_CONTROLLER_H

#include <Arduino.h>
#include "AudioProcessor.h"
#include "BoardComm.h"
#include "DACManager.h"
#include "StorageManager.h"

class AudioController {
public:
    AudioController(DACManager *dac, AudioProcessor *processor);

    bool begin(StorageManager &storage, BoardComm *boardComm = nullptr);
    bool playAudio(const char *path);
    void stopAudio();
    void setVolume(uint8_t level);
    void setWirelessEnabled(bool enabled);
    bool wirelessEnabled() const;
    void update();
    bool isAudioPlaying() const;

private:
    DACManager *_dacManager;
    AudioProcessor *_audioProcessor;
    BoardComm *_boardComm;
    bool _isPlaying;
    bool _wirelessEnabled;
    uint8_t _volumeLevel;

    bool startCurrentRoute();
    void stopCurrentRoute();
};

#endif
