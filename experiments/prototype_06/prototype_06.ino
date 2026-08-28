#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include "time.h"

const char* ssid = "Your_SSID";
const char* password = "Your_Password";

const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = 25200;  // UTC +7.00
const int   daylightOffset_sec = 0;

#define IN1   18
#define IN2   19
#define ENA   21
#define soilMoisture 36

#define BLYNK_TEMPLATE_ID           "YOUR_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME         "Quickstart Template"
#define BLYNK_AUTH_TOKEN            "YOUR_BLYNK_AUTH_TOKEN"

#define BLYNK_PRINT Serial

BlynkTimer timer;

const int freq = 30000;
const int pwmChannel = 0;
const int resolution = 10;

WiFiClient espClient;

BLYNK_WRITE(V0)
{
  int value = param.asInt();
  Blynk.virtualWrite(V1, value);
}

BLYNK_CONNECTED()
{
  Blynk.setProperty(V3, "offImageUrl", "Your_Off_Image_URL");
  Blynk.setProperty(V3, "onImageUrl",  "Your_On_Image_URL");
  Blynk.setProperty(V3, "url", "Your_URL");
}

void myTimerEvent()
{
  Blynk.virtualWrite(V2, millis() / 1000);
}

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

  ledcSetup(pwmChannel, freq, resolution);
  ledcAttachPin(ENA, pwmChannel);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password);
  timer.setInterval(1000L, myTimerEvent);
}

void loop() {
  Blynk.run();
  timer.run();

  int rawValue = analogRead(soilMoisture) / 5;
  int moistureValue = map(rawValue, 200, 530, 100, 0);
  moistureValue = constrain(moistureValue, 0, 100);
  int dutyCycle = map(moistureValue, 0, 100, 400, 0);
  dutyCycle = constrain(dutyCycle, 0, 400);

  Serial.printf("Moisture Percentage: %d\n", moistureValue);
  Serial.printf("PWM Value:    %d\n", dutyCycle);

  if (moistureValue >= 0 && moistureValue <= 60) {
    ledcWrite(pwmChannel, dutyCycle);
  } else {
    ledcWrite(pwmChannel, 0);
  }

  delay(2000);
}

void printLocalTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    Serial.println("Failed to obtain time");
    return;
  }
  Serial.println(&timeinfo, "%A, %B %d %Y %H:%M:%S");
}
