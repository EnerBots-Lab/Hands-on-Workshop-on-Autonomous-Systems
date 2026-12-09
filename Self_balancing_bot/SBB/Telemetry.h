#ifndef TELEMETRY_H
#define TELEMETRY_H

#include <Arduino.h>
#include <WiFiS3.h>
#include <WiFiUdp.h>

struct TelemetryData {
    float tilt_angle;
    float ax_f;
    float az_f;
    float gy_f;
    float control_input_pwm;
};

class Telemetry {
public:
    Telemetry();

    // Blocking (up to 15 s). Call once in setup(), before the watchdog starts.
    bool begin(
        const char* ssid,
        const char* password,
        IPAddress destinationIP,
        uint16_t destinationPort,
        uint16_t localPort = 8888,
        uint16_t publishRateHz = 20
    );

    // Safe to call every loop: rate-limited, no WiFi status queries, no reconnects.
    // Switches itself off if a send blocks too long.
    void publish(const TelemetryData& data);

    // Slowest send since the last call, in microseconds (resets the value).
    uint32_t takeMaxSendUs();

    bool isInitialized() const;

    // Queries the WiFi module. Do not call from the control loop.
    bool isConnected() const;

private:
    WiFiUDP udp;

    const char* wifiSSID;
    const char* wifiPassword;

    IPAddress destinationIP;

    uint16_t destinationPort;
    uint16_t localPort;

    uint32_t publishIntervalMs;
    uint32_t lastPublishMs;
    uint32_t maxSendUs;

    bool initialized;
    bool active;

    bool connectWiFi();
    void transmitPacket(const TelemetryData& data);
};

#endif