#include "AudioController.h"

AudioController::AudioController(DACManager *dac, AudioProcessor *processor)
    : _dacManager(dac),
      _audioProcessor(processor),
      _boardComm(nullptr),
      _isPlaying(false),
      _wirelessEnabled(false),
      _volumeLevel(80) {}

bool AudioController::begin(StorageManager &storage, BoardComm *boardComm) {
    _boardComm = boardComm;
    if (_dacManager != nullptr) _dacManager->begin();
    if (_audioProcessor == nullptr || !_audioProcessor->begin(storage)) {
        Serial.println("[AudioController] Audio processor could not attach to storage.");
        return false;
    }
    setVolume(_volumeLevel);
    Serial.println("[AudioController] Ready.");
    return true;
}

bool AudioController::playAudio(const char *path) {
    if (_audioProcessor == nullptr || path == nullptr) return false;
    if (_isPlaying) stopAudio();

    if (!_audioProcessor->loadFile(path)) {
        Serial.println("[AudioController] Track could not be opened or is not supported.");
        return false;
    }

    if (!startCurrentRoute()) {
        _audioProcessor->reset();
        return false;
    }

    _isPlaying = true;
    Serial.printf("[AudioController] Playback started: %s (%s).\n",
                  path,
                  _wirelessEnabled ? "wireless UART bridge" : "wired I2S");
    return true;
}

void AudioController::stopAudio() {
    if (!_isPlaying) return;
    stopCurrentRoute();
    if (_audioProcessor != nullptr) _audioProcessor->reset();
    _isPlaying = false;
    Serial.println("[AudioController] Playback stopped.");
}

void AudioController::setVolume(uint8_t level) {
    _volumeLevel = level > 100U ? 100U : level;
    if (_dacManager != nullptr) _dacManager->setVolume(_volumeLevel);
    if (_boardComm != nullptr && _boardComm->isReady()) {
        _boardComm->sendVolume(_volumeLevel);
    }
    Serial.printf("[AudioController] Volume %u%%.\n", _volumeLevel);
}

void AudioController::setWirelessEnabled(bool enabled) {
    if (enabled == _wirelessEnabled) return;

    const bool wasPlaying = _isPlaying;
    if (wasPlaying) stopCurrentRoute();
    _wirelessEnabled = enabled;

    Serial.printf("[AudioController] Output route: %s.\n",
                  _wirelessEnabled ? "wireless" : "wired");

    if (wasPlaying && !startCurrentRoute()) {
        Serial.println("[AudioController] Route change failed. Playback stopped.");
        if (_audioProcessor != nullptr) _audioProcessor->reset();
        _isPlaying = false;
    }
}

bool AudioController::wirelessEnabled() const {
    return _wirelessEnabled;
}

void AudioController::update() {
    if (!_isPlaying || _audioProcessor == nullptr) return;

    const uint8_t *buffer = _audioProcessor->getProcessedBuffer();
    const size_t size = _audioProcessor->getBufferSize();

    if (buffer != nullptr && size > 0) {
        if (_wirelessEnabled) {
            if (_boardComm == nullptr || !_boardComm->sendAudio(buffer, size)) {
                Serial.println("[AudioController] Wireless audio transport failed.");
                stopAudio();
            }
        } else if (_dacManager != nullptr) {
            _dacManager->writeAudio(buffer, size);
        }
    } else if (_audioProcessor->isEndOfFile()) {
        Serial.println("[AudioController] End of track reached.");
        stopAudio();
    }
}

bool AudioController::isAudioPlaying() const {
    return _isPlaying;
}

bool AudioController::startCurrentRoute() {
    if (_audioProcessor == nullptr) return false;

    if (_wirelessEnabled) {
        if (_boardComm == nullptr || !_boardComm->isReady()) {
            Serial.println("[AudioController] Wireless route requested but board UART is unavailable.");
            return false;
        }
        const AudioProcessor::Format &fmt = _audioProcessor->format();
        if (!_boardComm->sendStreamStart(fmt.sampleRate, fmt.bitsPerSample, fmt.channels)) return false;
        return _boardComm->sendVolume(_volumeLevel);
    }

    if (_dacManager == nullptr) return false;
    _dacManager->start();
    return _dacManager->isActive();
}

void AudioController::stopCurrentRoute() {
    if (_wirelessEnabled) {
        if (_boardComm != nullptr && _boardComm->isReady()) _boardComm->sendStreamStop();
    } else if (_dacManager != nullptr) {
        _dacManager->stop();
    }
}
