#include <Arduino.h>
#include <Wire.h>
#include <MPU6500_WE.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const byte MPU_ADDRESS = 0x68;
const byte SCREEN_WIDTH = 128;
const byte SCREEN_HEIGHT = 64;
const byte OLED_RESET = -1;

unsigned long previousMillis;
const unsigned long interval = 2000;
byte screen = 0;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
MPU6500_WE mpu = MPU6500_WE(MPU_ADDRESS);

void setup() {
  Serial.begin(9600);
  Wire.begin();

  //Initializes both sensors and ends the program if they are not found
  if(!mpu.init()) {
    Serial.println(F("MPU NOT FOUND"));
    while (1);
  }

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED NOT FOUND"));
    while (1);
  }

  //Tells the user the keep it still and waits 1 second before auto offset
  Serial.println(F("Position MPU6500 flat and don't move it..."));
  delay(1000);
  mpu.autoOffsets();

  //Sets The ranges for the Accelorometer to +-4g and the Gyro to +-500 Degrees per second
  mpu.setAccRange(MPU6500_ACC_RANGE_4G);
  mpu.setGyrRange(MPU6500_GYRO_RANGE_500);

  //Enables Digital Low-Pass Filter to reduce High frequency variations
  mpu.enableAccDLPF(true);
  mpu.setAccDLPF(MPU6500_DLPF_4); // ~20 Hz bandwidth
  mpu.enableGyrDLPF();
  mpu.setGyrDLPF(MPU6500_DLPF_4); // ~20 Hz bandwidth

  //Prints that setup is ready on the OLED
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("MPU6500 Initialized!"));
  display.display();

  delay(1000);
}

void loop() {
  xyzFloat gValue = mpu.getGValues();
  xyzFloat gyr = mpu.getGyrValues();
  float temp = mpu.getTemperature();

  unsigned long currentMillis = millis();
  if(currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    screen = !screen;
  }

    display.clearDisplay();
    display.setCursor(0, 0);

    if (screen == 0) {
        display.println(F("ACCELEROMETER"));
        display.println(F("----------------"));

        // Multiply by 9.80665 to convert g's to m/s^2
        display.print(F("X: "));
        display.println(gValue.x * 9.80665, 2);

        display.print(F("Y: "));
        display.println(gValue.y * 9.80665, 2);

        display.print(F("Z: "));
        display.println(gValue.z * 9.80665, 2);

        display.println(F("Units: m/s^2"));
    }
    else {
        display.println(F("GYROSCOPE"));
        display.println(F("----------------"));

        // Multiply by 0.0174533 to convert deg/s to rad/s (or remove for deg/s)
        display.print(F("X: "));
        display.println(gyr.x * 0.0174533, 2);

        display.print(F("Y: "));
        display.println(gyr.y * 0.0174533, 2);

        display.print(F("Z: "));
        display.println(gyr.z * 0.0174533, 2);

        display.print(F("Temp: "));
        display.print(temp, 1);
        display.println(F(" C"));
    }

    display.display();
}