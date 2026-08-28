#include <FS.h>
#include <SD.h>
#include <SPI.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <NTPClient.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

//Pin Driver L289N
#define IN1   13
#define IN2   12
#define ENA   14

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 25200, 10 * 60 * 1000);

const int pumpPin = 27;
const int sensorPin = 34;
const int dryValue = 2000;
const int wetValue = 1000;

// Sesuaikan pin untuk modul SD Card
#define SD_CS 5    // GPIO 5 untuk Chip Select
//#define SD_MOSI 23 // GPIO 23 untuk MOSI
//#define SD_MISO 19 // GPIO 19 untuk MISO
//#define SD_SCK 18  // GPIO 18 untuk SCK

//fungsi untuk menulis ke dalam file
void writeFile(fs::FS &fs, const char *path, const char *message) {
    Serial.printf("Writing file: %s\n", path);

    File file = fs.open(path, FILE_WRITE);
    if (!file) {
        Serial.println("Failed to open file for writing");
        return;
    }
    if (file.print(message)) {
        Serial.println("File written");
    } else {
        Serial.println("Write failed");
    }
    file.close();
}

void appendFile(fs::FS &fs, const char *path, const char *message) {
    Serial.printf("Appending to file: %s\n", path);

    File file = fs.open(path, FILE_APPEND);
    if (!file) {
        Serial.println("Failed to open file for appending");
        return;
    }
    if (file.print(message)) {
        Serial.println("Message appended");
    } else {
        Serial.println("Append failed");
    }
    file.close();
}

void setup() {
  Serial.begin(115200);
  pinMode(pumpPin, OUTPUT);
  pinMode(sensorPin, INPUT);
  
  ledcSetup(0, 5000, 8);
  ledcAttachPin(pumpPin, 0);
  
  display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS);
  display.clearDisplay();
  display.display();
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  timeClient.begin();
  while(!timeClient.update()) {
    timeClient.forceUpdate();
  }

    SD.begin(SD_CS);  
  if(!SD.begin(SD_CS)) {
    Serial.println("Card Mount Failed");
    return;
  }
  uint8_t cardType = SD.cardType();
  if(cardType == CARD_NONE) {
    Serial.println("No SD card attached");
    return;
  }
  Serial.println("Initializing SD card...");
  if (!SD.begin(SD_CS)) {
    Serial.println("ERROR - SD card initialization failed!");
    return;    // init failed
  }
   // If the data.txt file doesn't exist
  // Create a file on the SD card and write the data labels
  File file = SD.open("/log.txt");
  if(!file) {
    Serial.println("File doesn't exist");
    Serial.println("Creating file...");
    writeFile(SD, "/log.txt", "Tanggal-Waktu\t Kondisi\t PWM Value\r\n");
  }
  else {
    Serial.println("File already exists");  
  }
  file.close();
}

void loop() {
  timeClient.update();
  int hour = timeClient.getHours();
  Serial.print("Time: ");
  Serial.print(timeClient.getFormattedTime());
  Serial.print(", Day: ");
  Serial.println(timeClient.getDay());
  int sensorValue = analogRead(sensorPin);
  float humidity = map(sensorValue, dryValue, wetValue, 0, 100);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print("Humidity: ");
  display.print(humidity);
  display.print("%");
  display.setCursor(0, 10);
  display.print("Time: ");
  display.print(timeClient.getFormattedTime());
  display.display();

  /*
  if ((hour >= 6 && hour <= 7) || (hour >= 17 && hour <= 18)) {
    int pumpSpeed = map(sensorValue, dryValue, wetValue, 0, 255);
    ledcWrite(0, pumpSpeed);
    if (sensorValue > dryValue) {
      digitalWrite(pumpPin, HIGH);
      delay(5000);
      digitalWrite(pumpPin, LOW);
      while (sensorValue > wetValue) {
        sensorValue = analogRead(sensorPin);
        pumpSpeed = map(sensorValue, dryValue, wetValue, 0, 255);
        ledcWrite(0, pumpSpeed);
        delay(1000);
      }
    } 
    esp_sleep_enable_timer_wakeup(30 * 60 * 1000000);
    esp_deep_sleep_start();
  } else {
    esp_sleep_enable_timer_wakeup(30 * 60 * 1000000);
    esp_deep_sleep_start();
  }
}
  */

   // Menambahkan data waktu dan kelembapan tanah ke file pada kartu SD
  String data = timeClient.getFormattedDate() + "\t" + timeClient.getFormattedTime() + "\t" + String(humidity) + "\t" + String(ledcRead(0)) + "\r\n";
  appendFile(SD, "/log.txt", data.c_str());
}
