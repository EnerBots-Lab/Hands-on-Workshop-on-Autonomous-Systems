#include "Telemetry.h"

// A send slower than this switches telemetry off so it can't stall balancing
constexpr uint32_t MAX_SEND_US = 30000;

Telemetry::Telemetry()
    : wifiSSID(nullptr),
      wifiPassword(nullptr),
      destinationPort(0),
      localPort(0),
      publishIntervalMs(50),
      lastPublishMs(0),
      maxSendUs(0),
      initialized(false),
      active(false) {}


// ==================================================
// Initialize (blocking, call before the watchdog starts)
// ==================================================

bool Telemetry::begin(
    const char* ssid,
    const char* password,
    IPAddress destinationIP,
    uint16_t destinationPort,
    uint16_t localPort,
    uint16_t publishRateHz
) {
    wifiSSID = ssid;
    wifiPassword = password;

    this->destinationIP = destinationIP;
    this->destinationPort = destinationPort;
    this->localPort = localPort;

    publishRateHz = constrain(publishRateHz, 1, 1000);
    publishIntervalMs = 1000UL / publishRateHz;
    lastPublishMs = millis();

    initialized = true;
    active = false;

    Serial.println("Initializing telemetry...");

    if (!connectWiFi()) {
        Serial.println("Telemetry disabled until reset.");
        return false;
    }

    if (!udp.begin(this->localPort)) {
        Serial.println("UDP start failed. Telemetry disabled until reset.");
        return false;
    }

    active = true;
    Serial.print("Telemetry streaming, local port: ");
    Serial.println(this->localPort);
    return true;
}


bool Telemetry::connectWiFi() {
    Serial.print("Connecting to WiFi: ");
    Serial.println(wifiSSID);

    WiFi.begin(wifiSSID, wifiPassword);

    uint32_t startTime = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - startTime < 15000) {
        delay(100);
    }

    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("WiFi connection timeout.");
        return false;
    }

    Serial.print("WiFi connected, IP: ");
    Serial.println(WiFi.localIP());
    return true;
}


// ==================================================
// Status
// ==================================================

bool Telemetry::isInitialized() const {
    return initialized;
}

bool Telemetry::isConnected() const {
    return initialized && WiFi.status() == WL_CONNECTED;
}

uint32_t Telemetry::takeMaxSendUs() {
    uint32_t v = maxSendUs;
    maxSendUs = 0;
    return v;
}


// ==================================================
// Publish (called every loop)
// ==================================================

void Telemetry::publish(const TelemetryData& data) {
    if (!active) return;

    uint32_t now = millis();
    if (now - lastPublishMs < publishIntervalMs) return;
    lastPublishMs = now;

    uint32_t t0 = micros();
    transmitPacket(data);
    uint32_t cost = micros() - t0;

    if (cost > maxSendUs) maxSendUs = cost;

    if (cost > MAX_SEND_US) {
        active = false;
        Serial.println("Telemetry disabled: send blocked the control loop.");
    }
}


void Telemetry::transmitPacket(const TelemetryData& data) {
    char packet[160];

    int length = snprintf(
        packet,
        sizeof(packet),
        "{"
        "\"timestamp\":%.3f,"
        "\"tilt_angle\":%.3f,"
        "\"ax_f\":%.3f,"
        "\"az_f\":%.3f,"
        "\"gy_f\":%.3f,"
        "\"control_input_pwm\":%.3f"
        "}",
        millis() / 1000.0f,
        data.tilt_angle,
        data.ax_f,
        data.az_f,
        data.gy_f,
        data.control_input_pwm
    );

    if (length <= 0 || length >= (int)sizeof(packet)) return;

    udp.beginPacket(destinationIP, destinationPort);
    udp.write(reinterpret_cast<const uint8_t*>(packet), length);
    udp.endPacket();
}