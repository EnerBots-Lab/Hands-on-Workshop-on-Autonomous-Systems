#include <Wire.h>
#include <EEPROM.h>
#include <WDT.h>
#include "Telemetry.h"

#define DEBUG 0
#define CALIBRATION_MODE 0   // 1 = calibrate and save to EEPROM, 0 = run

// ---------- EEPROM ----------
constexpr int      EEPROM_ADDR  = 0;
constexpr uint16_t EEPROM_MAGIC = 0xABCD;

// ------------ WiFi & UDP Config ---------
const char* WIFI_SSID = "";
const char* WIFI_PASSWORD = "";

IPAddress LAPTOP_IP(172, 20, 10, 3);
const uint16_t LAPTOP_PORT = 9870;
const uint16_t LOCAL_PORT = 8888;
const uint16_t TELEMETRY_RATE = 20;

Telemetry telemetry;

struct Calibration {
  uint16_t magic;
  float gyroBiasY;
};

// ---------- Pins ----------
constexpr int ENA = 5,  IN1 = 11, IN2 = 10;
constexpr int ENB = 6,  IN3 = 9,  IN4 = 8;
constexpr int SDA_PIN = A4, SCL_PIN = A5;

// ---------- Motor ----------
constexpr float MOTOR_A_CF = 1.0;    // speed correction, range [0,1]
constexpr float MOTOR_B_CF = 0.97;
constexpr int   MIN_PWM    = 40;
constexpr int   MOTOR_DIR  = 1;      // flip if the wheels drive away from the lean

// ---------- Control ----------
// Convention: positive tilt = rotation about +Y (right-hand rule),
// i.e. the sensor's +X axis tips down. Gyro Y is positive in the same direction.
constexpr float Kp = 33.0, Ki = 10.0, Kd = 1.5;
constexpr float REF_ANGLE  = 0.0;
constexpr float FALL_ANGLE = 40.0;
constexpr float LP_ALPHA   = 0.2;    // low-pass weight on previous sample
constexpr float TAU_COMP   = 0.25;   // complementary filter time constant
constexpr float MAX_DT     = 0.02;   // dt clamp after a glitch (s)

// ---------- IMU ----------
constexpr uint8_t MPU_ADDR = 0x68;
constexpr float ACC_LSB  = 16384.0;
constexpr float GYRO_LSB = 131.0;

// ---------- Fault handling ----------
constexpr unsigned long HOLD_MS = 20;   // keep last motor command during short glitches
constexpr uint16_t WDT_MS = 500;

float gyroBiasY = 0;
float axF = 0, azF = 0, gyF = 0;
bool  filterReady = false;

float integral = 0;
float tiltAngle = 0;
uint8_t pwmOut = 0;
unsigned long lastTime;
unsigned long lastGoodRead;
uint32_t readFails = 0;

// =====================================================
// Helpers
// =====================================================
void blink(int onMs, int offMs, int count) {
  for (int i = 0; i < count; i++) {
    digitalWrite(LED_BUILTIN, HIGH);
    delay(onMs);
    digitalWrite(LED_BUILTIN, LOW);
    delay(offMs);
  }
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  pwmOut = 0;
}

[[noreturn]] void halt(int onMs, int offMs) {
  stopMotors();
  while (true) blink(onMs, offMs, 1);
}

void setMotors(int speed) {
  if (abs(speed) < 3) {
    stopMotors();
    return;
  }
  bool fwd = speed > 0;
  pwmOut = constrain(abs(speed) + MIN_PWM, 0, 255);

  digitalWrite(IN1, fwd);
  digitalWrite(IN2, !fwd);
  digitalWrite(IN3, fwd);
  digitalWrite(IN4, !fwd);

  analogWrite(ENA, (int)(pwmOut * MOTOR_A_CF));
  analogWrite(ENB, (int)(pwmOut * MOTOR_B_CF));
}

// =====================================================
// I2C / MPU6050
// =====================================================
// Frees the bus if the MPU is holding SDA low
void clearI2CBus() {
  pinMode(SDA_PIN, INPUT_PULLUP);
  pinMode(SCL_PIN, OUTPUT);
  for (int i = 0; i < 9; i++) {
    digitalWrite(SCL_PIN, LOW);  delayMicroseconds(10);
    digitalWrite(SCL_PIN, HIGH); delayMicroseconds(10);
  }
  pinMode(SDA_PIN, OUTPUT);              // STOP condition
  digitalWrite(SDA_PIN, LOW);  delayMicroseconds(10);
  digitalWrite(SCL_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(SDA_PIN, HIGH); delayMicroseconds(10);
}

void startI2C() {
  Wire.begin();
  Wire.setClock(400000);
}

uint8_t wakeMPU() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);                      // PWR_MGMT_1
  Wire.write(0);
  return Wire.endTransmission(true);
}

bool initMPU() {
  for (int i = 1; i <= 10; i++) {
    uint8_t err = wakeMPU();
    if (err == 0) return true;
    Serial.print("MPU init attempt ");
    Serial.print(i);
    Serial.print(" failed, I2C error: ");
    Serial.println(err);
    delay(100);
  }
  return false;
}

bool recoverIMU() {
  Wire.end();
  clearI2CBus();
  startI2C();
  return wakeMPU() == 0;
}

bool readMPU(int16_t &ax, int16_t &az, int16_t &gy) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(MPU_ADDR, (size_t)14) != 14) return false;

  auto rd = []() -> int16_t {
    int16_t hi = Wire.read();
    return (hi << 8) | Wire.read();
  };

  ax = rd();
  rd();          // ay
  az = rd();
  rd();          // temperature
  rd();          // gx
  gy = rd();
  rd();          // gz
  return true;
}

float lowPass(float current, float previous) {
  return LP_ALPHA * previous + (1.0 - LP_ALPHA) * current;
}

// =====================================================
// Calibration
// =====================================================
bool calibrateGyro() {
  constexpr int samples = 5000;
  long sum = 0;
  int n = 0;

  Serial.println("Collecting gyro samples...");

  for (int i = 0; i < samples; i++) {
    int16_t ax, az, gy;
    if (readMPU(ax, az, gy)) {
      sum += gy;
      n++;
      digitalWrite(LED_BUILTIN, n % 20 == 0);
    }
    delay(3);
  }

  if (n == 0) return false;

  gyroBiasY = (sum / (float)n) / GYRO_LSB;
  Serial.print("GYRO_BIAS_Y = ");
  Serial.println(gyroBiasY, 6);
  Serial.print("Valid samples: ");
  Serial.print(n);
  Serial.print(" / ");
  Serial.println(samples);
  return true;
}

void saveCalibration() {
  Calibration c = {EEPROM_MAGIC, gyroBiasY};
  EEPROM.put(EEPROM_ADDR, c);
}

bool loadCalibration() {
  Calibration c;
  EEPROM.get(EEPROM_ADDR, c);
  if (c.magic != EEPROM_MAGIC || !isfinite(c.gyroBiasY) || fabsf(c.gyroBiasY) > 50) {
    return false;
  }
  gyroBiasY = c.gyroBiasY;
  return true;
}

// =====================================================
// Setup
// =====================================================
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);

  const int outPins[] = {ENA, ENB, IN1, IN2, IN3, IN4};
  for (int p : outPins) pinMode(p, OUTPUT);
  stopMotors();

  delay(500);                // let the MPU power up
  clearI2CBus();
  startI2C();

  if (!initMPU()) {
    Serial.println("MPU6050 initialization failed!");
    halt(200, 200);
  }
  delay(100);

#if CALIBRATION_MODE == 1
  Serial.println("Keep the robot completely still. Starting in 3 s...");
  delay(3000);

  if (calibrateGyro()) {
    saveCalibration();
    Serial.println("Calibration saved to EEPROM.");
    blink(500, 500, 2);
  } else {
    Serial.println("Calibration failed. EEPROM unchanged.");
    blink(500, 1500, 3);
    digitalWrite(LED_BUILTIN, HIGH);
  }

  while (true) stopMotors();

#else
  if (!loadCalibration()) {
    Serial.println("No valid calibration in EEPROM!");
    halt(500, 1000);
  }
  Serial.print("Gyro bias Y: ");
  Serial.println(gyroBiasY, 6);

  int16_t ax, az, gy;
  if (!readMPU(ax, az, gy)) {
    Serial.println("MPU6050 reading failed!");
    halt(1000, 500);
  }

  tiltAngle = atan2(-(float)ax, (float)az) * 180.0 / PI;

#if DEBUG
  Serial.println("Time(s),ax_f(g),az_f(g),gy_f(deg/s),tilt_acc(deg),tilt(deg),pwm,read_fails");
#endif

  telemetry.begin(
    WIFI_SSID,
    WIFI_PASSWORD,
    LAPTOP_IP,
    LAPTOP_PORT,
    LOCAL_PORT,
    TELEMETRY_RATE
  );

  lastTime = micros();
  lastGoodRead = millis();
  WDT.begin(WDT_MS);   // cannot be stopped once started
#endif
}

// =====================================================
// Loop
// =====================================================
void loop() {
  int16_t ax, az, gy;

  if (!readMPU(ax, az, gy)) {
    readFails++;
    if (millis() - lastGoodRead > HOLD_MS) {
      stopMotors();
      integral = 0;
      if (recoverIMU()) lastTime = micros();
    }
    return;   // short glitches keep the last motor command
  }
  lastGoodRead = millis();
  WDT.refresh();

  unsigned long now = micros();
  float dt = (now - lastTime) / 1e6;
  lastTime = now;

  if (dt <= 0) {
    stopMotors();
    integral = 0;
    return;
  }

  static float maxLoopDt = 0;
  if (dt > maxLoopDt) maxLoopDt = dt;
  if (dt > MAX_DT) dt = MAX_DT;

  float axG = ax / ACC_LSB;
  float azG = az / ACC_LSB;
  float gyDs = gy / GYRO_LSB - gyroBiasY;

  if (!filterReady) {
    axF = axG;
    azF = azG;
    gyF = gyDs;
    filterReady = true;
  }

  axF = lowPass(axG, axF);
  azF = lowPass(azG, azF);
  gyF = lowPass(gyDs, gyF);

  float tiltAcc = atan2(-axF, azF) * 180.0 / PI;

  // Complementary filter
  float alpha = TAU_COMP / (TAU_COMP + dt);
  tiltAngle = alpha * (tiltAngle + gyF * dt) + (1.0 - alpha) * tiltAcc;

  // PID
  float error = tiltAngle - REF_ANGLE;

  if (fabsf(error) > FALL_ANGLE) {
    stopMotors();
    integral = 0;
  } else {
    if (pwmOut != 255) integral += error * dt;   // anti-windup
    float out = Kp * error + Ki * integral + Kd * gyF;
    setMotors((int)(out * MOTOR_DIR));
  }

  TelemetryData data = {
    tiltAngle,
    axF,
    azF,
    gyF,
    (float)pwmOut,
  };

  telemetry.publish(data);

#if DEBUG
  static unsigned long nextPrint = 0;
  if (millis() >= nextPrint) {
    nextPrint = millis() + 200;
    Serial.print(millis() / 1000.0, 1);  Serial.print(',');
    Serial.print(axF, 3);                Serial.print(',');
    Serial.print(azF, 3);                Serial.print(',');
    Serial.print(gyF, 4);                Serial.print(',');
    Serial.print(tiltAcc);               Serial.print(',');
    Serial.print(tiltAngle);             Serial.print(',');
    Serial.print(pwmOut);                Serial.print(',');
    Serial.print(readFails);                  Serial.print(',');
    Serial.print(maxLoopDt * 1000.0f, 1);     Serial.print(',');
    Serial.println(telemetry.takeMaxSendUs());
    maxLoopDt = 0;
  }
#endif
}