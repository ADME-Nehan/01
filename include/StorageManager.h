#pragma once

#include <Arduino.h>
#include <FS.h>
#include <SD_MMC.h>
#include <vector>

class StorageManager {
public:
    StorageManager();

    bool begin();
    bool isInitialized() const;
    bool cardPresent() const;
    bool exists(const String &path) const;
    File openFile(const String &path, const char *mode = FILE_READ);
    bool readAudio(File &file, uint8_t *buffer, size_t size, size_t &bytesRead);
    bool listFiles(const String &directoryPath, std::vector<String> &fileList);
    bool deleteFile(const String &path);
    uint64_t getFreeSpace() const;
    void end();

private:
    bool _initialized;
};
