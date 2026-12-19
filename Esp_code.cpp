// MPU6050: accelerometer, gyro, temperature, roll and pitch
// No external library needed (only Wire)
//
// Wiring      ESP32      Arduino Uno
//   VCC   ->  3V3        5V (breakout boards with a regulator)
//   GND   ->  GND        GND
//   SDA   ->  GPIO21     A4
//   SCL   ->  GPIO22     A5
//   AD0   ->  GND or unconnected (address 0x68)

#include <Wire.h>
#include <math.h>
#include <DHT.h>

#ifdef ESP32
  const int TRIG_PIN = 25, ECHO_PIN = 27, DHT_PIN = 4;
#else
  const int TRIG_PIN = 9, ECHO_PIN = 10, DHT_PIN = 2;
#endif
DHT dht(DHT_PIN, DHT11);
float dist = NAN, temp = NAN, hum = NAN;
unsigned long lastDist = 0, lastDht = 0;

const uint8_t MPU_ADDR = 0x68;
const float ACCEL_SCALE = 16384.0;  // LSB per g at +/-2g
const float GYRO_SCALE = 131.0;     // LSB per deg/s at +/-250 deg/s
const float ALPHA = 0.98;           // complementary filter weight

float gxOff = 0, gyOff = 0, gzOff = 0;
float roll = 0, pitch = 0, yaw = 0;
unsigned long lastMicros = 0, lastPrint = 0;

struct ImuData {
  float ax, ay, az;  // g
  float temp;        // deg C
  float gx, gy, gz;  // deg/s
};

bool writeReg(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

int16_t read16() {
  uint8_t high = Wire.read();
  uint8_t low = Wire.read();
  return (int16_t)((high << 8) | low);
}

bool readImu(ImuData &d) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);  // first data register
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(MPU_ADDR, (uint8_t)14) != 14) return false;

  d.ax = read16() / ACCEL_SCALE;
  d.ay = read16() / ACCEL_SCALE;
  d.az = read16() / ACCEL_SCALE;
  d.temp = read16() / 340.0 + 36.53;
  d.gx = read16() / GYRO_SCALE;
  d.gy = read16() / GYRO_SCALE;
  d.gz = read16() / GYRO_SCALE;
  return true;
}

float accelRoll(const ImuData &d) {
  return atan2(d.ay, d.az) * 180.0 / PI;
}

float accelPitch(const ImuData &d) {
  return atan2(-d.ax, sqrt(d.ay * d.ay + d.az * d.az)) * 180.0 / PI;
}

// keeps an angle difference within -180..180
float wrap180(float a) {
  while (a > 180) a -= 360;
  while (a < -180) a += 360;
  return a;
}

void calibrateGyro() {
  Serial.println("Calibrating gyro, keep the sensor still...");
  ImuData d;
  float sx = 0, sy = 0, sz = 0;
  int count = 0;
  for (int i = 0; i < 500; i++) {
    if (readImu(d)) {
      sx += d.gx;
      sy += d.gy;
      sz += d.gz;
      count++;
    }
    delay(3);
  }
  if (count > 0) {
    gxOff = sx / count;
    gyOff = sy / count;
    gzOff = sz / count;
  }
  Serial.println("Done.");
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  dht.begin();
  Wire.begin();
  Wire.setClock(400000);
  delay(100);

  // wake the sensor, use gyro X as clock source
  while (!writeReg(0x6B, 0x01)) {
    Serial.println("MPU6050 not found. Check wiring.");
    delay(1000);
  }
  writeReg(0x1A, 0x03);  // low-pass filter, about 44 Hz
  writeReg(0x1B, 0x00);  // gyro +/-250 deg/s
  writeReg(0x1C, 0x00);  // accel +/-2g
  delay(100);

  calibrateGyro();

  ImuData d;
  if (readImu(d)) {
    roll = accelRoll(d);
    pitch = accelPitch(d);
  }
  lastMicros = micros();
}

void loop() {
  ImuData d;
  if (!readImu(d)) {
    Serial.println("Read failed");
    delay(200);
    return;
  }

  unsigned long now = micros();
  float dt = (now - lastMicros) / 1000000.0;
  lastMicros = now;

  float ar = accelRoll(d);
  float ap = accelPitch(d);
  roll = wrap180(ar + ALPHA * wrap180(roll + (d.gx - gxOff) * dt - ar));
  pitch = ALPHA * (pitch + (d.gy - gyOff) * dt) + (1 - ALPHA) * ap;

  float yawRate = d.gz - gzOff;
  if (fabs(yawRate) > 0.5) yaw = wrap180(yaw + yawRate * dt);  // ignore tiny drift

  if (millis() - lastDist >= 100) {
    lastDist = millis();
    digitalWrite(TRIG_PIN, LOW);  delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);
    unsigned long us = pulseIn(ECHO_PIN, HIGH, 30000);
    dist = us ? us * 0.0343 / 2 : NAN;
  }
  if (millis() - lastDht >= 2000) {
    lastDht = millis();
    hum = dht.readHumidity();
    temp = dht.readTemperature();
  }

  if (millis() - lastPrint >= 50) {
    lastPrint = millis();
    // roll,pitch,yaw,ax,ay,az,gx,gy,gz,distance,temperature,humidity
    float out[12] = {roll, pitch, yaw, d.ax, d.ay, d.az,
                     d.gx - gxOff, d.gy - gyOff, d.gz - gzOff, dist, temp, hum};
    for (int i = 0; i < 12; i++) {
      Serial.print(out[i]);
      Serial.print(i < 11 ? ',' : '\n');
    }
  }
  delay(5);
}
