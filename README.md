# ESP32 Automatic Plant Watering

ESP32 automatic watering project using a capacitive soil-moisture sensor,
L298N motor driver, water pump, NTP scheduling, PWM control, and Blynk.

![Prototype hardware](hardware/prototype.jpg)

## Repository structure

- `firmware/automatic_plant_watering/`: final sketch.
- `experiments/`: development versions and soil-moisture tests.
- `hardware/prototype.jpg`: prototype photograph.

## Main hardware mapping

| Function | ESP32 pin |
|---|---:|
| L298N IN1 | GPIO 18 |
| L298N IN2 | GPIO 19 |
| L298N ENA / PWM | GPIO 21 |
| Soil-moisture analog input | GPIO 36 |

The main sketch uses the ESP32 Arduino core, `WiFi`, time/NTP support, and
`BlynkSimpleEsp32`. Fill in the Wi-Fi and Blynk placeholders before compiling.
