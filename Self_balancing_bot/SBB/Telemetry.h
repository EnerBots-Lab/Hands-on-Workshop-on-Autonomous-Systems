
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

    bool begin(
        const char* ssid,
        const char* password,
        IPAddress destinationIP,
        uint16_t destinationPort,
        uint16_t localPort = 8888,
        uint16_t publishRateHz = 20
    );

    void publish(const TelemetryData& data);

    bool isConnected() const;

    bool isInitialized() const;

private:

    WiFiUDP udp;

    const char* wifiSSID;
    const char* wifiPassword;

    IPAddress destinationIP;

    uint16_t destinationPort;
    uint16_t localPort;

    uint32_t publishIntervalMs;
    uint32_t lastPublishMs;
    uint32_t lastReconnectMs;

    bool initialized;
    bool udpStarted;

    bool connectWiFi();

    void reconnectWiFi();

    void startUDP();

    void transmitPacket(const TelemetryData& data);
};

#endif
