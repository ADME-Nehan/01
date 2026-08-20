#include "DACManager.h"
#include "BoardConfig.h"

#define I2S_SAMPLE_RATE 44100

DACManager::DACManager()
    : initialized(false), isRunning(false), volumeLevel(80) {}

void DACManager::begin() {
    if (initialized) return;

    Serial.println("[DACManager] Initializing I2S DAC...");

    i2s_config_t i2sConfig = {};
    i2sConfig.mode = static_cast<i2s_mode_t>(I2S_MODE_MASTER | I2S_MODE_TX);
    i2sConfig.sample_rate = I2S_SAMPLE_RATE;
    i2sConfig.bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT;
    i2sConfig.channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT;
    i2sConfig.communication_format = static_cast<i2s_comm_format_t>(I2S_COMM_FORMAT_I2S | I2S_COMM_FORMAT_I2S_MSB);
    i2sConfig.intr_alloc_flags = ESP_INTR_FLAG_LEVEL1;
    i2sConfig.dma_buf_count = 4;
    i2sConfig.dma_buf_len = 256;
    i2sConfig.use_apll = false;
    i2sConfig.tx_desc_auto_clear = true;
    i2sConfig.fixed_mclk = 0;

    i2s_pin_config_t pinConfig = {};
    pinConfig.bck_io_num = CalmNestBoard::I2S_BCLK;
    pinConfig.ws_io_num = CalmNestBoard::I2S_LRCLK;
    pinConfig.data_out_num = CalmNestBoard::I2S_DATA_OUT;
    pinConfig.data_in_num = I2S_PIN_NO_CHANGE;

    esp_err_t result = i2s_driver_install(I2S_NUM_0, &i2sConfig, 0, nullptr);
    if (result != ESP_OK) {
        Serial.printf("[DACManager] I2S driver install failed: %d\n", static_cast<int>(result));
        return;
    }

    result = i2s_set_pin(I2S_NUM_0, &pinConfig);
    if (result != ESP_OK) {
        Serial.printf("[DACManager] I2S pin setup failed: %d\n", static_cast<int>(result));
        i2s_driver_uninstall(I2S_NUM_0);
        return;
    }

    result = i2s_set_sample_rates(I2S_NUM_0, I2S_SAMPLE_RATE);
    if (result != ESP_OK) {
        Serial.printf("[DACManager] I2S sample rate setup failed: %d\n", static_cast<int>(result));
        i2s_driver_uninstall(I2S_NUM_0);
        return;
    }

    initialized = true;
    Serial.println("[DACManager] I2S DAC ready.");
}

void DACManager::start() {
    if (!initialized) {
        Serial.println("[DACManager] Error: DAC not initialized.");
        return;
    }

    if (i2s_start(I2S_NUM_0) == ESP_OK) {
        isRunning = true;
        Serial.println("[DACManager] DAC output started.");
    }
}

void DACManager::stop() {
    if (!initialized || !isRunning) return;
    i2s_stop(I2S_NUM_0);
    isRunning = false;
    Serial.println("[DACManager] DAC output stopped.");
}

void DACManager::setVolume(uint8_t level) {
    volumeLevel = (level > 100U) ? 100U : level;
}

void DACManager::writeAudio(const uint8_t* data, size_t size) {
    if (!isRunning || data == nullptr || size < 2) return;

    constexpr size_t MAX_CHUNK = 1024;
    uint8_t scaled[MAX_CHUNK];
    size_t bytesToProcess = size > MAX_CHUNK ? MAX_CHUNK : size;
    bytesToProcess &= ~static_cast<size_t>(1);

    for (size_t i = 0; i < bytesToProcess; i += 2) {
        int16_t sample = static_cast<int16_t>((static_cast<uint16_t>(data[i + 1]) << 8) | data[i]);
        sample = static_cast<int16_t>((static_cast<int32_t>(sample) * volumeLevel) / 100);
        scaled[i] = static_cast<uint8_t>(sample & 0xFF);
        scaled[i + 1] = static_cast<uint8_t>((sample >> 8) & 0xFF);
    }

    size_t bytesWritten = 0;
    const esp_err_t result = i2s_write(I2S_NUM_0, scaled, bytesToProcess, &bytesWritten, portMAX_DELAY);
    if (result != ESP_OK || bytesWritten != bytesToProcess) {
        Serial.printf("[DACManager] I2S write incomplete. result=%d written=%u expected=%u\n",
                      static_cast<int>(result),
                      static_cast<unsigned>(bytesWritten),
                      static_cast<unsigned>(bytesToProcess));
    }
}

bool DACManager::isActive() {
    return isRunning;
}
