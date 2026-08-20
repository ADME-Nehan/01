#include "BoardComm.h"

namespace {
constexpr uint8_t SYNC0 = 0xCA;
constexpr uint8_t SYNC1 = 0x4D;
constexpr uint8_t PROTOCOL_VERSION = 0x01;
constexpr size_t HEADER_SIZE = 8;
}

BoardComm::BoardComm(HardwareSerial &serialPort)
    : _serial(serialPort),
      _ready(false),
      _sequence(0),
      _rxBuffer(""),
      _pendingLine(""),
      _packetsSent(0),
      _bytesSent(0),
      _sendFailures(0) {}

bool BoardComm::begin(unsigned long baud, int rxPin, int txPin) {
    if (rxPin < 0 || txPin < 0 || baud == 0) {
        _ready = false;
        return false;
    }

    _serial.begin(baud, SERIAL_8N1, rxPin, txPin);
    _ready = true;
    Serial.printf("[BoardComm] UART link ready at %lu baud.\n", baud);
    return true;
}

void BoardComm::update() {
    if (!_ready) return;

    // PICO to S3 traffic is intentionally line oriented status text. S3 to PICO
    // traffic uses the framed binary protocol below. The physical link is full duplex.
    while (_serial.available() > 0) {
        const char c = static_cast<char>(_serial.read());
        if (c == '\n') {
            if (!_rxBuffer.isEmpty()) {
                _pendingLine = _rxBuffer;
                _rxBuffer = "";
            }
        } else if (c != '\r' && c >= 0x20 && c <= 0x7E) {
            if (_rxBuffer.length() < 192) _rxBuffer += c;
        }
    }
}

bool BoardComm::isReady() const {
    return _ready;
}

bool BoardComm::sendAudio(const uint8_t *data, size_t size) {
    if (!_ready || data == nullptr || size == 0) return false;

    size_t offset = 0;
    while (offset < size) {
        const size_t remaining = size - offset;
        const uint16_t chunk = static_cast<uint16_t>(remaining > MAX_AUDIO_PAYLOAD
                                                         ? MAX_AUDIO_PAYLOAD
                                                         : remaining);
        if (!sendPacket(PacketType::AudioPcm, data + offset, chunk)) return false;
        offset += chunk;
    }
    return true;
}

bool BoardComm::sendStreamStart(uint32_t sampleRate, uint16_t bitsPerSample, uint16_t channels) {
    uint8_t payload[8] = {
        static_cast<uint8_t>(sampleRate & 0xFFU),
        static_cast<uint8_t>((sampleRate >> 8U) & 0xFFU),
        static_cast<uint8_t>((sampleRate >> 16U) & 0xFFU),
        static_cast<uint8_t>((sampleRate >> 24U) & 0xFFU),
        static_cast<uint8_t>(bitsPerSample & 0xFFU),
        static_cast<uint8_t>((bitsPerSample >> 8U) & 0xFFU),
        static_cast<uint8_t>(channels & 0xFFU),
        static_cast<uint8_t>((channels >> 8U) & 0xFFU)
    };
    return sendPacket(PacketType::StreamStart, payload, sizeof(payload));
}

bool BoardComm::sendStreamStop() {
    return sendPacket(PacketType::StreamStop, nullptr, 0);
}

bool BoardComm::sendVolume(uint8_t percent) {
    const uint8_t value = percent > 100U ? 100U : percent;
    return sendPacket(PacketType::Volume, &value, 1);
}

bool BoardComm::sendPing() {
    return sendPacket(PacketType::Ping, nullptr, 0);
}

bool BoardComm::hasLine() const {
    return !_pendingLine.isEmpty();
}

String BoardComm::readLine() {
    const String line = _pendingLine;
    _pendingLine = "";
    return line;
}

uint32_t BoardComm::packetsSent() const {
    return _packetsSent;
}

uint32_t BoardComm::bytesSent() const {
    return _bytesSent;
}

uint32_t BoardComm::sendFailures() const {
    return _sendFailures;
}

bool BoardComm::sendPacket(PacketType type, const uint8_t *payload, uint16_t length) {
    if (!_ready || length > MAX_AUDIO_PAYLOAD) {
        ++_sendFailures;
        return false;
    }

    const uint16_t sequence = _sequence++;
    uint8_t header[HEADER_SIZE] = {
        SYNC0,
        SYNC1,
        PROTOCOL_VERSION,
        static_cast<uint8_t>(type),
        static_cast<uint8_t>(sequence & 0xFFU),
        static_cast<uint8_t>((sequence >> 8U) & 0xFFU),
        static_cast<uint8_t>(length & 0xFFU),
        static_cast<uint8_t>((length >> 8U) & 0xFFU)
    };

    uint16_t crc = crc16Ccitt(header + 2, HEADER_SIZE - 2);
    if (payload != nullptr && length > 0) crc = crc16Ccitt(payload, length, crc);
    const uint8_t crcBytes[2] = {
        static_cast<uint8_t>(crc & 0xFFU),
        static_cast<uint8_t>((crc >> 8U) & 0xFFU)
    };

    const size_t expected = HEADER_SIZE + length + sizeof(crcBytes);
    size_t written = _serial.write(header, HEADER_SIZE);
    if (payload != nullptr && length > 0) written += _serial.write(payload, length);
    written += _serial.write(crcBytes, sizeof(crcBytes));

    if (written != expected) {
        ++_sendFailures;
        return false;
    }

    ++_packetsSent;
    _bytesSent += static_cast<uint32_t>(written);
    return true;
}

uint16_t BoardComm::crc16Ccitt(const uint8_t *data, size_t length, uint16_t seed) {
    uint16_t crc = seed;
    for (size_t i = 0; i < length; ++i) {
        crc ^= static_cast<uint16_t>(data[i]) << 8U;
        for (uint8_t bit = 0; bit < 8; ++bit) {
            crc = (crc & 0x8000U) ? static_cast<uint16_t>((crc << 1U) ^ 0x1021U)
                                  : static_cast<uint16_t>(crc << 1U);
        }
    }
    return crc;
}
