#ifndef AUDIO_PROCESSOR_H
#define AUDIO_PROCESSOR_H

#include <Arduino.h>
#include <FS.h>
#include "StorageManager.h"

class AudioProcessor {
public:
    struct Format {
        uint32_t sampleRate;
        uint16_t bitsPerSample;
        uint16_t channels;
    };

    AudioProcessor();

    bool begin(StorageManager &storage);
    bool loadFile(const char *path);
    const uint8_t *getProcessedBuffer();
    size_t getBufferSize() const;
    void reset();
    bool isEndOfFile() const;
    const Format &format() const;

private:
    StorageManager *_storage;
    File _audioFile;
    uint8_t _buffer[1024];
    size_t _bufferSize;
    bool _fileLoaded;
    bool _endOfFile;
    uint32_t _dataBytesRemaining;
    Format _format;

    bool parseWavHeader();
    void processAudioChunk();
    static bool isWavPath(const char *path);
    static bool readExact(File &file, void *destination, size_t size);
    static uint16_t readLe16(const uint8_t *data);
    static uint32_t readLe32(const uint8_t *data);
};

#endif
