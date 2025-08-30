// Use 5V for BMP280 and MPU6050
// Libraries
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

#include <Adafruit_BMP280.h>

#include <SD.h>

#include <SPI.h>
#include <Wire.h>

// Declare Sensors
Adafruit_MPU6050 mpu;
Adafruit_BMP280 bmp;
File myFile;

void setup(void) {
  // Establish Baud Rate
  Serial.begin(9600);
  SD.remove("SENSOR.txt"); // Remove old data

  while (!Serial); // Pause till Serial Monitor is open

  Serial.println("Serial Connected"); // Confirm Serial Connection
  Serial.println();

  bool status = false; // Variable to check sensor status

  if (!mpu.begin()) { // Check if MPU6050 is found
    Serial.println("MPU6050 not found");
    status = true;
  }

  if (!bmp.begin(0x76)) { // Check if BMP280 is found
    Serial.println("BMP280 not found");
    status = true;
  }

  pinMode(2, OUTPUT);
  pinMode(A0, INPUT);

  if (!SD.begin(10)) {
    Serial.println("SD Card not found");
    status = true;
  }

  while (status) {
    digitalWrite(2, HIGH);
  } // If sensor not found loop infinitely

  // Confirm sensor is found
  Serial.println("MPU6050 Found");
  Serial.println("BMP280 Found");
  Serial.println("SD Card Found");
  Serial.println("MQ135 Found");
  Serial.println();

  // Set Accelerometer/Gyro/Filter Bandwidth Range
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  // Set sampling conditions
  bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,     /* Operating Mode. */
                  Adafruit_BMP280::SAMPLING_X2,     /* Temp. oversampling */
                  Adafruit_BMP280::SAMPLING_X16,    /* Pressure oversampling */
                  Adafruit_BMP280::FILTER_X16,      /* Filtering. */
                  Adafruit_BMP280::STANDBY_MS_500); /* Standby time. */
}

void loop() {
  myFile = SD.open("Sensor.txt", FILE_WRITE);

  if (!myFile) {
    Serial.println("Failed to open SensorReadings.txt for writing");
    while (true); // Halt or retry
  }

  if (myFile) {
    for (int i = 0; i < 2700; i++) {
      // Set variable to hold sensor readings
      sensors_event_t accel, gyro, temp;

      // Get sensor readings
      mpu.getEvent(&accel, &gyro, &temp);

      // MPU6050 Readings:
      myFile.print("=== Iteration ");
      myFile.print(i + 1);
      myFile.println(" ===");
      
      myFile.println("MPU6050 Readings:");
      myFile.print("Acceleration X: ");
      myFile.print(accel.acceleration.x);
      myFile.print(", Y: ");
      myFile.print(accel.acceleration.y);
      myFile.print(", Z: ");
      myFile.print(accel.acceleration.z);
      myFile.println(" m/s^2");

      myFile.print("Rotation X: ");
      myFile.print(gyro.gyro.x);
      myFile.print(", Y: ");
      myFile.print(gyro.gyro.y);
      myFile.print(", Z: ");
      myFile.print(gyro.gyro.z);
      myFile.println(" rad/s");

      myFile.print("Temperature: ");
      myFile.print(temp.temperature);
      myFile.println(" degC");

      myFile.println();

      // BMP280 Readings:
      myFile.println("BMP280 Readings:");
      myFile.print(F("Temperature = "));
      myFile.print(bmp.readTemperature());
      myFile.println(" *C");

      myFile.print(F("Pressure = "));
      myFile.print(bmp.readPressure());
      myFile.println(" Pa");

      myFile.print(F("Approx altitude = "));
      myFile.print(bmp.readAltitude(1013.25)); /* Adjusted to local forecast! */
      myFile.println(" m");

      myFile.println();

      myFile.println("MQ135 Reading:");
      myFile.println(analogRead(A0));

      myFile.println();

      myFile.flush();
      Serial.println(i);
      delay(1000); // Delay between each print
    }
    
    myFile.close();
    Serial.println("Data Read");
  }

  while (true) {
    digitalWrite(2, HIGH);
    delay(1000);
    digitalWrite(2, LOW);
    delay(1000);
  }
}
