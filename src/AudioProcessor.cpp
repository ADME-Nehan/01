#include "AudioProcessor.h"
#include <cstring>
#include "BoardConfig.h"

AudioProcessor::AudioProcessor()
    : _storage(nullptr),
      _bufferSize(0),
      _fileLoaded(false),
      _endOfFile(false),
      _dataBytesRemaining(0),
      _format{CalmNestBoard::AUDIO_SAMPLE_RATE,
              CalmNestBoard::AUDIO_BITS_PER_SAMPLE,
              CalmNestBoard::AUDIO_CHANNELS} {}

bool AudioProcessor::begin(StorageManager &storage) {
    _storage = &storage;
    _bufferSize = 0;
    _fileLoaded = false;
    _endOfFile = false;
    _dataBytesRemaining = 0;
    Serial.println("[AudioProcessor] Ready for PCM/WAV playback.");
    return _storage->isInitialized();
}

bool AudioProcessor::loadFile(const char *path) {
    reset();
    if (_storage == nullptr || !_storage->isInitialized() || path == nullptr) {
        Serial.println("[AudioProcessor] Storage is not ready.");
        return false;
    }

    _audioFile = _storage->openFile(String(path));
    if (!_audioFile) return false;

    _format = {CalmNestBoard::AUDIO_SAMPLE_RATE,
               CalmNestBoard::AUDIO_BITS_PER_SAMPLE,
               CalmNestBoard::AUDIO_CHANNELS};

    if (isWavPath(path)) {
        if (!parseWavHeader()) {
            Serial.println("[AudioProcessor] WAV file is unsupported or malformed.");
            _audioFile.close();
            return false;
        }
    } else {
        // Raw files are interpreted as 44.1 kHz, stereo, signed 16 bit PCM.
        _dataBytesRemaining = 0xFFFFFFFFUL;
    }

    if (_format.sampleRate != CalmNestBoard::AUDIO_SAMPLE_RATE ||
        _format.bitsPerSample != CalmNestBoard::AUDIO_BITS_PER_SAMPLE ||
        _format.channels != CalmNestBoard::AUDIO_CHANNELS) {
        Serial.printf("[AudioProcessor] Unsupported audio format: %lu Hz, %u bit, %u channel.\n",
                      static_cast<unsigned long>(_format.sampleRate),
                      _format.bitsPerSample,
                      _format.channels);
        _audioFile.close();
        return false;
    }

    _fileLoaded = true;
    _endOfFile = false;
    Serial.printf("[AudioProcessor] Loaded %s as %lu Hz, %u bit, stereo PCM.\n",
                  path,
                  static_cast<unsigned long>(_format.sampleRate),
                  _format.bitsPerSample);
    return true;
}

void AudioProcessor::processAudioChunk() {
    _bufferSize = 0;
    if (!_fileLoaded || !_audioFile) {
        _endOfFile = true;
        return;
    }

    if (_dataBytesRemaining == 0 || !_audioFile.available()) {
        _endOfFile = true;
        return;
    }

    size_t requested = sizeof(_buffer);
    if (_dataBytesRemaining != 0xFFFFFFFFUL && _dataBytesRemaining < requested) {
        requested = static_cast<size_t>(_dataBytesRemaining);
    }

    _bufferSize = _audioFile.read(_buffer, requested);
    if (_bufferSize == 0) {
        _endOfFile = true;
        return;
    }

    if (_dataBytesRemaining != 0xFFFFFFFFUL) {
        _dataBytesRemaining -= static_cast<uint32_t>(_bufferSize);
        if (_dataBytesRemaining == 0) _endOfFile = true;
    }

    // This handover release deliberately keeps the DSP stage transparent.
    // The buffer contains interleaved signed 16 bit stereo PCM.
}

const uint8_t *AudioProcessor::getProcessedBuffer() {
    processAudioChunk();
    return _buffer;
}

size_t AudioProcessor::getBufferSize() const {
    return _bufferSize;
}

void AudioProcessor::reset() {
    if (_audioFile) _audioFile.close();
    _bufferSize = 0;
    _fileLoaded = false;
    _endOfFile = false;
    _dataBytesRemaining = 0;
}

bool AudioProcessor::isEndOfFile() const {
    return _endOfFile;
}

const AudioProcessor::Format &AudioProcessor::format() const {
    return _format;
}

bool AudioProcessor::parseWavHeader() {
    uint8_t header[12];
    if (!readExact(_audioFile, header, sizeof(header))) return false;
    if (std::memcmp(header, "RIFF", 4) != 0 || std::memcmp(header + 8, "WAVE", 4) != 0) return false;

    bool foundFmt = false;
    bool foundData = false;
    uint16_t audioFormat = 0;

    while (_audioFile.available()) {
        uint8_t chunkHeader[8];
        if (!readExact(_audioFile, chunkHeader, sizeof(chunkHeader))) break;
        const uint32_t chunkSize = readLe32(chunkHeader + 4);

        if (std::memcmp(chunkHeader, "fmt ", 4) == 0) {
            if (chunkSize < 16) return false;
            uint8_t fmt[16];
            if (!readExact(_audioFile, fmt, sizeof(fmt))) return false;
            audioFormat = readLe16(fmt);
            _format.channels = readLe16(fmt + 2);
            _format.sampleRate = readLe32(fmt + 4);
            _format.bitsPerSample = readLe16(fmt + 14);
            foundFmt = true;

            const uint32_t extra = chunkSize - 16U;
            if (extra > 0 && !_audioFile.seek(_audioFile.position() + extra)) return false;
        } else if (std::memcmp(chunkHeader, "data", 4) == 0) {
            _dataBytesRemaining = chunkSize;
            foundData = true;
            break;
        } else {
            const uint32_t padded = chunkSize + (chunkSize & 1U);
            if (!_audioFile.seek(_audioFile.position() + padded)) return false;
        }
    }

    return foundFmt && foundData && audioFormat == 1U;
}

bool AudioProcessor::isWavPath(const char *path) {
    if (path == nullptr) return false;
    const size_t length = std::strlen(path);
    if (length < 4) return false;
    const char *ext = path + length - 4;
    return (ext[0] == '.') &&
           (ext[1] == 'w' || ext[1] == 'W') &&
           (ext[2] == 'a' || ext[2] == 'A') &&
           (ext[3] == 'v' || ext[3] == 'V');
}

bool AudioProcessor::readExact(File &file, void *destination, size_t size) {
    return file.read(static_cast<uint8_t *>(destination), size) == size;
}

uint16_t AudioProcessor::readLe16(const uint8_t *data) {
    return static_cast<uint16_t>(data[0]) |
           static_cast<uint16_t>(static_cast<uint16_t>(data[1]) << 8U);
}

uint32_t AudioProcessor::readLe32(const uint8_t *data) {
    return static_cast<uint32_t>(data[0]) |
           (static_cast<uint32_t>(data[1]) << 8U) |
           (static_cast<uint32_t>(data[2]) << 16U) |
           (static_cast<uint32_t>(data[3]) << 24U);
}
