#include "StorageManager.h"
#include "BoardConfig.h"

StorageManager::StorageManager() : _initialized(false) {}

bool StorageManager::begin() {
    if (_initialized) return true;

    if (!cardPresent()) {
        Serial.println("[StorageManager] No SD card detected.");
        return false;
    }

    if (!SD_MMC.setPins(CalmNestBoard::SDMMC_CLK,
                        CalmNestBoard::SDMMC_CMD,
                        CalmNestBoard::SDMMC_D0)) {
        Serial.println("[StorageManager] SDMMC pin assignment failed.");
        return false;
    }

    // V1.7 routes CLK, CMD and DAT0 only, so the interface must use 1 bit mode.
    if (!SD_MMC.begin("/sdcard", true, false)) {
        Serial.println("[StorageManager] SDMMC card mount failed.");
        return false;
    }

    if (SD_MMC.cardType() == CARD_NONE) {
        Serial.println("[StorageManager] SDMMC reports no card.");
        SD_MMC.end();
        return false;
    }

    const uint64_t cardSizeMb = SD_MMC.cardSize() / (1024ULL * 1024ULL);
    Serial.printf("[StorageManager] SDMMC ready in 1 bit mode (%llu MB).\n", cardSizeMb);
    _initialized = true;
    return true;
}

bool StorageManager::isInitialized() const {
    return _initialized;
}

bool StorageManager::cardPresent() const {
    const bool raw = digitalRead(CalmNestBoard::SD_CARD_DETECT);
    return CalmNestBoard::SD_CARD_DETECT_ACTIVE_LOW ? !raw : raw;
}

bool StorageManager::exists(const String &path) const {
    return _initialized && SD_MMC.exists(path);
}

File StorageManager::openFile(const String &path, const char *mode) {
    if (!_initialized) {
        Serial.println("[StorageManager] File access requested before SDMMC initialization.");
        return File();
    }

    File file = SD_MMC.open(path, mode);
    if (!file) {
        Serial.printf("[StorageManager] Failed to open: %s\n", path.c_str());
    }
    return file;
}

bool StorageManager::readAudio(File &file, uint8_t *buffer, size_t size, size_t &bytesRead) {
    bytesRead = 0;
    if (!_initialized || !file || buffer == nullptr || size == 0) return false;
    bytesRead = file.read(buffer, size);
    return bytesRead > 0;
}

bool StorageManager::listFiles(const String &directoryPath, std::vector<String> &fileList) {
    if (!_initialized) return false;

    File dir = SD_MMC.open(directoryPath);
    if (!dir || !dir.isDirectory()) {
        Serial.printf("[StorageManager] Invalid directory: %s\n", directoryPath.c_str());
        return false;
    }

    for (File file = dir.openNextFile(); file; file = dir.openNextFile()) {
        if (!file.isDirectory()) fileList.push_back(String(file.name()));
        file.close();
    }
    dir.close();

    Serial.printf("[StorageManager] %u files found in %s.\n",
                  static_cast<unsigned>(fileList.size()),
                  directoryPath.c_str());
    return true;
}

bool StorageManager::deleteFile(const String &path) {
    return _initialized && SD_MMC.exists(path) && SD_MMC.remove(path);
}

uint64_t StorageManager::getFreeSpace() const {
    if (!_initialized) return 0;
    return SD_MMC.totalBytes() - SD_MMC.usedBytes();
}

void StorageManager::end() {
    if (!_initialized) return;
    SD_MMC.end();
    _initialized = false;
    Serial.println("[StorageManager] SDMMC interface closed.");
}
