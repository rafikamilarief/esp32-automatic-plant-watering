/*
 * Rafi Kamil Arief
 * Student ID removed for public repository
 * Sistem Benam 2
 * Automatic Plant Watering System 
 * 
 */


#include <WiFi.h>
#include "time.h"
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = 25200;  // UTC +7.00
const int   daylightOffset_sec = 0;

#define IN1   18
#define IN2   19
#define ENA   21
#define soilMoisture 36

const int freq = 30000;
const int pwmChannel = 0;
const int resolution = 10;

WiFiClient espClient;

void setup() {
  Serial.begin(115200);
  Serial.println("Setup started");

  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected.");

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);
  Serial.println("Pins set to OUTPUT");

  ledcSetup(pwmChannel, freq, resolution);
  ledcAttachPin(ENA, pwmChannel);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  Serial.println("PWM setup done");

  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  printLocalTime();
}

void loop() {
  Serial.println("Loop started");
  delay(10);
  printLocalTime();

  int rawValue = analogRead(soilMoisture) / 5;  // divided by its voltage input
  int moistureValue = map(rawValue, 200,530, 100, 0); //Moisture 100 percent to 0 percent
  moistureValue = constrain(moistureValue, 0, 400);
  int dutyCycle = map(moistureValue,0, 100, 400, 0);   // Map the moisture value to PWM range
  dutyCycle = constrain(dutyCycle, 0, 400);

  Serial.printf("Moisture Percentage: %d\n", moistureValue);
  Serial.printf("PWM Value:    %d\n", dutyCycle);

  // Hanya menulis nilai PWM jika moisture berada di rentang 0-60%
  if (moistureValue >= 0 && moistureValue <= 60) {
    ledcWrite(pwmChannel, dutyCycle);
    Serial.println("PWM value written");
  } else {
    // Matikan motor jika moisture berada di luar rentang yang diinginkan
    ledcWrite(pwmChannel, 0);
    Serial.println("Motor turned off due to out-of-range moisture value");
  }

  delay(1000);
}

void printLocalTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    Serial.println("Failed to obtain time");
    return;
  }
  Serial.println(&timeinfo, "%A, %B %d %Y %H:%M:%S");
}
