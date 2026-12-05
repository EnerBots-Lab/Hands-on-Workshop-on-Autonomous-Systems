#include <Wire.h>

const int MPU_ADDR = 0x68;

// =================================================
// ACCELEROMETER CONFIGURATION
// =================================================
const float ACC_CONVERSION2G = 16384.0;

// =================================================
// GYROSCOPE CONFIGURATION
// =================================================
const float GYRO_CONVERSION2DEGPERSEC = 131;
void configureGyro() {
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x1B);  // GYRO_CONFIG register
    Wire.write(0x00);  // FS_SEL = 00
    Wire.endTransmission();
}

void setup() {
  Serial.begin(9600);
  // Initialize I2C
  Wire.begin();
  Wire.setClock(100000);
  Wire.setWireTimeout(3000, true);

  // Wake up and configure MPU-6050
  configureGyro();
}

void loop() {

  // Select starting accelerometer register
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);

  // Read 14 bytes
  Wire.requestFrom(MPU_ADDR, 14, true);

  int16_t ax = (Wire.read() << 8) | Wire.read();
  int16_t ay = (Wire.read() << 8) | Wire.read();
  int16_t az = (Wire.read() << 8) | Wire.read();

  Wire.read();
  Wire.read();  

  int16_t gx = (Wire.read() << 8) | Wire.read();
  int16_t gy = (Wire.read() << 8) | Wire.read();
  int16_t gz = (Wire.read() << 8) | Wire.read();

  // Convert accelerometer readings into g
  float ax_g = (ax / ACC_CONVERSION2G);
  float ay_g = (ay / ACC_CONVERSION2G);
  float az_g = (az / ACC_CONVERSION2G);

  // Convert gyroscope readings into deg/s
  float gx_ds = (gx / GYRO_CONVERSION2DEGPERSEC);
  float gy_ds = (gy / GYRO_CONVERSION2DEGPERSEC);
  float gz_ds = (gz / GYRO_CONVERSION2DEGPERSEC);

  // Calculate time
  float time_sec = millis() / 1000.0;

  // Print sensor readings
  Serial.print("time:");
  Serial.print(time_sec, 2);
  Serial.print(",");

  Serial.print("ax_g:");
  Serial.print(ax_g, 3);
  Serial.print(",");
  Serial.print("ay_g:");
  Serial.print(ay_g, 3);
  Serial.print(",");
  Serial.print("az_g:");
  Serial.print(az_g, 3);
  Serial.print(",");

  Serial.print("gx_ds:");
  Serial.print(gx_ds, 3);
  Serial.print(",");
  Serial.print("gy_ds:");
  Serial.print(gy_ds, 3);
  Serial.print(",");
  Serial.print("gz_ds:");
  Serial.println(gz_ds, 3);

  delay(500);
}
