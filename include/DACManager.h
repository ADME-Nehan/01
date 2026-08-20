#ifndef DAC_MANAGER_H
#define DAC_MANAGER_H

#include <Arduino.h>
#include <driver/i2s.h>

class DACManager {
private:
    bool initialized;
    bool isRunning;
    uint8_t volumeLevel;

public:
    DACManager();

    void begin();                         // Initialize I2S/DAC
    void start();                         // Start DAC output
    void stop();                          // Stop DAC output
    void setVolume(uint8_t level);        // Adjust playback volume (0–100%)
    void writeAudio(const uint8_t* data, size_t size); // Send data
    bool isActive();                      // Return playback state
};

#endif
