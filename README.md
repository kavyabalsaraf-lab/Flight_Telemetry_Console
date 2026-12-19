# Flight_Telemetry_Console

# ESP32 / Arduino Multi-Sensor Monitoring System

A real-time multi-sensor monitoring system using **ESP32 / Arduino Uno, MPU6050, HC-SR04 Ultrasonic Sensor, and DHT11**. The project measures motion, orientation, distance, temperature, and humidity.

## Features

- 3-axis accelerometer and gyroscope readings.
- Roll, pitch, and yaw estimation.
- MPU6050 internal temperature measurement.
- Gyroscope calibration and complementary filter.
- Ultrasonic distance measurement.
- DHT11 temperature and humidity monitoring.
- Real-time CSV output through Serial Monitor.
- Supports ESP32 and Arduino Uno.

## Hardware Requirements

| Component | Quantity |
|---|---:|
| ESP32 / Arduino Uno | 1 |
| MPU6050 | 1 |
| HC-SR04 Ultrasonic Sensor | 1 |
| DHT11 Sensor | 1 |
| Jumper Wires | As required |
| Breadboard | 1 |

## Pin Connections

### ESP32

| Sensor | Pin | ESP32 GPIO |
|---|---|---|
| MPU6050 | SDA | 21 |
| MPU6050 | SCL | 22 |
| HC-SR04 | TRIG | 25 |
| HC-SR04 | ECHO | 27 |
| DHT11 | DATA | 4 |

### Arduino Uno

| Sensor | Pin | Arduino Pin |
|---|---|---|
| MPU6050 | SDA | A4 |
| MPU6050 | SCL | A5 |
| HC-SR04 | TRIG | 9 |
| HC-SR04 | ECHO | 10 |
| DHT11 | DATA | 2 |

**Note:** ESP32 GPIO pins are 3.3V only. Use a voltage divider on the HC-SR04 ECHO pin.

## Software Requirements

- Arduino IDE
- ESP32 Board Package (if using ESP32)
- Adafruit DHT Sensor Library
- Wire.h (built-in library)

The MPU6050 is accessed directly using I2C registers without an external MPU6050 library.

## Sensor Measurements

| Sensor | Parameters |
|---|---|
| MPU6050 | Acceleration, Gyroscope, Roll, Pitch, Yaw |
| HC-SR04 | Distance (cm) |
| DHT11 | Temperature (°C), Humidity (%) |

## Working Principle

1. MPU6050 measures acceleration and angular velocity.
2. A complementary filter estimates roll and pitch.
3. Gyroscope integration estimates yaw.
4. HC-SR04 measures object distance using ultrasonic waves.
5. DHT11 measures ambient temperature and humidity.
6. ESP32/Arduino sends sensor readings in CSV format through Serial Monitor.

## Example Serial Output

```text
roll,pitch,yaw,ax,ay,az,gx,gy,gz,distance,temp,humidity
2.45,-1.23,0.50,0.02,0.01,1.00,0.12,-0.21,0.08,25.60,28.40,65.00
```

## Future Improvements

- Real-time Python dashboard.
- Live 3D orientation visualization.
- Wireless sensor monitoring using Wi-Fi.
- Data logging and analysis.
- Machine learning-based motion analysis.

## Applications

- Robotics and motion tracking.
- Drone orientation monitoring.
- IoT-based monitoring.
- Embedded systems projects.
- Smart environment monitoring.

## Author

**Kavya Balsaraf**
