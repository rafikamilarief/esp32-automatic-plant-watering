/*
 * Rafi Kamil Arief
 * Student ID removed for public repository
 * Sistem Benam 2
 * Automatic Plant Watering System 
 */

// Blynk Credentials
#define BLYNK_TEMPLATE_ID           "YOUR_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME         "Quickstart Template"
#define BLYNK_AUTH_TOKEN            "YOUR_BLYNK_AUTH_TOKEN"

// Pin Definitions
#define IN1   18
#define IN2   19
#define ENA   21
#define soilMoisture 36

// Libraries and Dependencies
#include <WiFi.h>
#include "time.h"
#include <BlynkSimpleEsp32.h>

// WiFi Credentials
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// NTP (Network Time Protocol) Configuration
const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = 25200;  // UTC +7.00
const int   daylightOffset_sec = 0;

// PWM Configuration
const int freq = 30000;
const int pwmChannel = 0;
const int resolution = 10;

WiFiClient espClient;

void setup() {
  Serial.begin(115200);
  Serial.println("Setup started");

  // Initialize Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password);

  // Connect to WiFi
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected.");

  // Set pins to OUTPUT mode
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);
  Serial.println("Pins set to OUTPUT");

  // Configure PWM settings
  ledcSetup(pwmChannel, freq, resolution);
  ledcAttachPin(ENA, pwmChannel);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  Serial.println("PWM setup done");

  // Configure NTP time synchronization
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  printLocalTime();
}

void loop() {
  Blynk.run();  // Handle incoming Blynk commands
  Serial.println("Loop started");
  printLocalTime();

  // Obtain local time
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
      Serial.println("Failed to obtain time");
      return;
  }

  // Read soil moisture sensor
  int rawValue = analogRead(soilMoisture) / 5;
  int moistureValue = map(rawValue, 200,530, 100, 0);
  moistureValue = constrain(moistureValue, 0, 100);
  int dutyCycle = map(moistureValue,0, 100, 400, 0);
  dutyCycle = constrain(dutyCycle, 0, 400);

  Serial.printf("Moisture Percentage: %d\n", moistureValue);
  Serial.printf("PWM Value:    %d\n", dutyCycle);

  // Send moistureValue to Blynk on virtual pin V0
  Blynk.virtualWrite(V0, moistureValue);

  // Control PWM based on moisture level
  if (moistureValue >= 0 && moistureValue <= 60) {
    ledcWrite(pwmChannel, dutyCycle);
    Serial.println("PWM value written");
  } else {
    ledcWrite(pwmChannel, 0);
    Serial.println("Motor turned off due to out-of-range moisture value");
  }

  // Check time ranges and control pump
  if ((timeinfo.tm_hour >= 6 && timeinfo.tm_hour < 8) || (timeinfo.tm_hour >= 16 && timeinfo.tm_hour < 17)) {
    if (moistureValue >= 0 && moistureValue <= 60) {
      ledcWrite(pwmChannel, dutyCycle);
      Serial.println("PWM value written");
      float voltage = 0.011075 * dutyCycle;
      Serial.printf("Voltage:%.2f V\n", voltage);
      Blynk.virtualWrite(V1, voltage);
    } else {
      Serial.println("Motor turned off due to out-of-range moisture value");
      float voltage = 0;
      Serial.printf("Voltage:%.2f V\n", voltage);
      Blynk.virtualWrite(V1, voltage);
    }
  } else {
    ledcWrite(pwmChannel, 0);
    Serial.println("Pump off due to time restriction");
    float voltage = 0;
    Serial.printf("Voltage:%.2f V\n", voltage);
    Blynk.virtualWrite(V1, voltage);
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
