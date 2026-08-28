/*
 * Rafi Kamil Arief
 * Student ID removed for public repository
 * Sistem Benam 2
 * Automatic Plant Watering System 
 * 
 */

// Blynk Credentials
#define BLYNK_TEMPLATE_ID           "YOUR_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME         "Quickstart Template"
#define BLYNK_AUTH_TOKEN            "YOUR_BLYNK_AUTH_TOKEN"

#define IN1   18
#define IN2   19
#define ENA   21
#define soilMoisture 36

#include <WiFi.h>
#include "time.h"
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <BlynkSimpleEsp32.h> // Include the Blynk library

int manual_override;

BLYNK_READ(V2) 
{
  manual_override = request.asInt();
}

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = 25200;  // UTC +7.00
const int   daylightOffset_sec = 0;

const int freq = 30000;
const int pwmChannel = 0;
const int resolution = 10;

WiFiClient espClient;


void setup() {
  Serial.begin(115200);
  Serial.println("Setup started");

  // Initialize Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password);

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

void loop() 
{
  Blynk.run();  // Handle incoming Blynk commands
  Serial.println("Loop started");
  printLocalTime();
  // Get current time
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) 
  {
      Serial.println("Failed to obtain time");
      return;
  }

  int rawValue = analogRead(soilMoisture) / 5;  // divided by its voltage input
  int moistureValue = map(rawValue, 200,530, 100, 0); //Moisture 100 percent to 0 percent
  moistureValue = constrain(moistureValue, 0, 100);
  int dutyCycle = map(moistureValue,0, 100, 400, 0);   // Map the moisture value to PWM range
  dutyCycle = constrain(dutyCycle, 0, 400);

  Serial.printf("Moisture Percentage: %d\n", moistureValue);
  Serial.printf("PWM Value:    %d\n", dutyCycle);


  
  // Kirim nilai moistureValue ke Blynk pada pin virtual V0
  Blynk.virtualWrite(V0, moistureValue);



  // Hanya menulis nilai PWM jika moisture berada di rentang 0-60%
  if (moistureValue >= 0 && moistureValue <= 60) 
  {
    ledcWrite(pwmChannel, dutyCycle);
    Serial.println("PWM value written");
  } else 
  {
    // Matikan motor jika moisture berada di luar rentang yang diinginkan
    ledcWrite(pwmChannel, 0);
    Serial.println("Motor turned off due to out-of-range moisture value");
  }

  // Kontrol Otomatis
  if (!manual_override) {
    if ((timeinfo.tm_hour >= 6 && timeinfo.tm_hour < 8) ||
        (timeinfo.tm_hour >= 16 && timeinfo.tm_hour < 17)) {
      // Jika waktu penyiraman
      if (moistureValue >= 0 && moistureValue <= 60) {
        // Nyalakan pompa
        ledcWrite(pwmChannel, dutyCycle);
        Serial.println("PWM value written (automatic control)");
        // Kirim tegangan ke Blynk
        Blynk.virtualWrite(V1, voltage);
      } else {
        // Matikan pompa
        ledcWrite(pwmChannel, 0);
        Serial.println("Motor turned off due to out-of-range moisture value (automatic control)");
        // Kirim tegangan ke Blynk
        Blynk.virtualWrite(V1, 0);
      }
    } else {
      // Di luar waktu penyiraman
      // Matikan pompa
      ledcWrite(pwmChannel, 0);
      Serial.println("Pump off due to time restriction (automatic control)");
      // Kirim tegangan ke Blynk
      Blynk.virtualWrite(V1, 0);
    }
  } else {
    // Kontrol Manual
    if (moistureValue >= 0 && moistureValue <= 60) {
      // Nyalakan pompa
      ledcWrite(pwmChannel, dutyCycle);
      Serial.println("PWM value written (manual control)");
      // Kirim tegangan ke Blynk
      Blynk.virtualWrite(V1, voltage);
    } else {
      // Matikan pompa
      ledcWrite(pwmChannel, 0);
      Serial.println("Motor turned off due to out-of-range moisture value (manual control)");
      // Kirim tegangan ke Blynk
      Blynk.virtualWrite(V1, voltage);
    }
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
