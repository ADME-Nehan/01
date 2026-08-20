#ifndef CALMNEST_BOARD_COMM_H
#define CALMNEST_BOARD_COMM_H

#include <Arduino.h>

class BoardComm {
public:
    enum class PacketType : uint8_t {
        AudioPcm = 0x01,
        StreamStart = 0x02,
        StreamStop = 0x03,
        Volume = 0x04,
        Ping = 0x05
    };

    explicit BoardComm(HardwareSerial &serialPort = Serial2);

    bool begin(unsigned long baud, int rxPin, int txPin);
    void update();
    bool isReady() const;

    bool sendAudio(const uint8_t *data, size_t size);
    bool sendStreamStart(uint32_t sampleRate, uint16_t bitsPerSample, uint16_t channels);
    bool sendStreamStop();
    bool sendVolume(uint8_t percent);
    bool sendPing();

    bool hasLine() const;
    String readLine();

    uint32_t packetsSent() const;
    uint32_t bytesSent() const;
    uint32_t sendFailures() const;

    static constexpr uint16_t MAX_AUDIO_PAYLOAD = 512;

private:
    HardwareSerial &_serial;
    bool _ready;
    uint16_t _sequence;
    String _rxBuffer;
    String _pendingLine;
    uint32_t _packetsSent;
    uint32_t _bytesSent;
    uint32_t _sendFailures;

    bool sendPacket(PacketType type, const uint8_t *payload, uint16_t length);
    static uint16_t crc16Ccitt(const uint8_t *data, size_t length, uint16_t seed = 0xFFFFU);
};

#endif
