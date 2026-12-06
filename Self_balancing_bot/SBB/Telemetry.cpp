
#include "Telemetry.h"

// ==================================================
// Constructor
// ==================================================

Telemetry::Telemetry() {

    wifiSSID = nullptr;
    wifiPassword = nullptr;

    destinationPort = 0;
    localPort = 0;

    publishIntervalMs = 50;

    lastPublishMs = 0;
    lastReconnectMs = 0;

    initialized = false;
    udpStarted = false;
}


// ==================================================
// Initialize telemetry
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

    if (publishRateHz == 0) {
        publishRateHz = 1;
    }

    if (publishRateHz > 1000) {
        publishRateHz = 1000;
    }

    publishIntervalMs = 1000UL / publishRateHz;

    lastPublishMs = millis();
    lastReconnectMs = millis();

    initialized = true;
    udpStarted = false;

    Serial.println("Initializing telemetry...");

    if (!connectWiFi()) {

        Serial.println("Initial WiFi connection failed.");
        Serial.println("Automatic reconnection enabled.");

        return false;
    }

    startUDP();

    Serial.println("Telemetry initialized.");

    return true;
}


// ==================================================
// Connect to WiFi
// ==================================================

bool Telemetry::connectWiFi() {

    Serial.print("Connecting to WiFi: ");
    Serial.println(wifiSSID);

    WiFi.begin(wifiSSID, wifiPassword);

    uint32_t startTime = millis();

    while (
        WiFi.status() != WL_CONNECTED &&
        millis() - startTime < 15000
    ) {

        delay(100);
    }

    if (WiFi.status() != WL_CONNECTED) {

        Serial.println("WiFi connection timeout.");

        return false;
    }

    Serial.println("WiFi connected!");

    Serial.print("Arduino IP: ");
    Serial.println(WiFi.localIP());

    return true;
}


// ==================================================
// Initialize UDP
// ==================================================

void Telemetry::startUDP() {

    if (udpStarted) {
        return;
    }

    if (udp.begin(localPort)) {

        udpStarted = true;

        Serial.print("UDP initialized on port: ");
        Serial.println(localPort);
    }
}


// ==================================================
// Connection status
// ==================================================

bool Telemetry::isConnected() const {

    return initialized &&
           WiFi.status() == WL_CONNECTED;
}


bool Telemetry::isInitialized() const {

    return initialized;
}


// ==================================================
// WiFi reconnection
// ==================================================

void Telemetry::reconnectWiFi() {

    uint32_t now = millis();

    if (now - lastReconnectMs < 5000) {
        return;
    }

    lastReconnectMs = now;

    Serial.println("Attempting WiFi reconnection...");

    WiFi.begin(wifiSSID, wifiPassword);
}


// ==================================================
// Publish telemetry
// ==================================================

void Telemetry::publish(const TelemetryData& data) {

    if (!initialized) {
        return;
    }

    uint32_t now = millis();

    // Check WiFi connection
    if (WiFi.status() != WL_CONNECTED) {

        // Close old UDP socket only once
        if (udpStarted) {

            udp.stop();

            udpStarted = false;
        }

        reconnectWiFi();

        return;
    }

    // Restart UDP after reconnection
    if (!udpStarted) {

        startUDP();
    }

    if (!udpStarted) {
        return;
    }

    // Rate limiting
    if (now - lastPublishMs < publishIntervalMs) {
        return;
    }

    lastPublishMs = now;

    transmitPacket(data);
}


// ==================================================
// Construct and transmit JSON packet
// ==================================================

void Telemetry::transmitPacket(const TelemetryData& data) {

    char packet[256];

    float timestamp = millis() / 1000.0f;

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

        timestamp,

        data.tilt_angle,
        data.ax_f,
        data.az_f,
        data.gy_f,
        data.control_input_pwm
    );

    if (length <= 0 || length >= (int)sizeof(packet)) {
        return;
    }

    udp.beginPacket(destinationIP, destinationPort);

    udp.write(
        reinterpret_cast<const uint8_t*>(packet),
        length
    );

    udp.endPacket();
}
