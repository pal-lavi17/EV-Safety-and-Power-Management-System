#include <Wire.h>
#include "Adafruit_MPU6050.h"
#include "Adafruit_Sensor.h"

Adafruit_MPU6050 mpu;

// Pin Definitions
#define RELAY_PIN 25
#define VOLTAGE_SENSOR_PIN 34

// Thresholds for accident detection
#define ACCEL_THRESHOLD 13.0  // Change based on your project's needs
#define GYRO_THRESHOLD 5.0 // Change based on your project's needs
#define TEMP_THRESHOLD 80.0  // High temperature for safety (in Celsius)

void setup() {
  Serial.begin(115200);

  // Initialize MPU6050
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) delay(10);
  }
  Serial.println("MPU6050 Found!");

  // Relay pin setup
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // Ensure relay is off initially

  // Voltage sensor setup
  pinMode(VOLTAGE_SENSOR_PIN, INPUT);
}

void loop() {
  // Get data from MPU6050
  sensors_event_t accel, gyro, temp;
  mpu.getEvent(&accel, &gyro, &temp);

  // Read voltage sensor (optional for further logic)
  int voltage = analogRead(VOLTAGE_SENSOR_PIN);
  float voltageValue = (voltage / 4095.0) * 3.3 * 3.5; // Assuming a voltage divider

  // Log data
  Serial.print("Acceleration (m/s^2): ");
  Serial.print(accel.acceleration.x);
  Serial.print(", ");
  Serial.print(accel.acceleration.y);
  Serial.print(", ");
  Serial.println(accel.acceleration.z);

  Serial.print("Gyration (deg/s): ");
  Serial.print(gyro.gyro.x);
  Serial.print(", ");
  Serial.print(gyro.gyro.y);
  Serial.print(", ");
  Serial.println(gyro.gyro.z);

  Serial.print("Temperature (C): ");
  Serial.println(temp.temperature);

  Serial.print("Voltage (V): ");
  Serial.println(voltageValue);

  // Accident detection logic
  if (abs(accel.acceleration.x) > ACCEL_THRESHOLD || 
      abs(accel.acceleration.y) > ACCEL_THRESHOLD || 
      abs(accel.acceleration.z) > ACCEL_THRESHOLD || 
      abs(gyro.gyro.x) > GYRO_THRESHOLD || 
      abs(gyro.gyro.y) > GYRO_THRESHOLD || 
      abs(gyro.gyro.z) > GYRO_THRESHOLD || 
      temp.temperature > TEMP_THRESHOLD) {
        
    Serial.println("Accident detected! Cutting off power...");
    digitalWrite(RELAY_PIN, HIGH); // Turn relay ON (cut power)
    delay(10000); // Keep the relay ON for 5 seconds (or as needed)
    digitalWrite(RELAY_PIN, LOW);  // Reset relay
  }

  delay(1000); // Adjust sampling rate
}
