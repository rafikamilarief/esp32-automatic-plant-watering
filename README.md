# ESP32 Automatic Plant Watering

An academic ESP32 prototype that reads a capacitive soil-moisture sensor and
controls a water pump through an L298N driver. The final sketch combines
moisture-based PWM control, time restrictions obtained through NTP, and Blynk
monitoring.

![Prototype hardware](hardware/prototype.jpg)

## Repository structure

- `firmware/automatic_plant_watering/`: selected final sketch.
- `experiments/`: nine development prototypes, a soil-moisture test, and a
  worked variant retained to show the learning progression.
- `hardware/prototype.jpg`: prototype photograph recovered from the original
  project report.

## Main hardware mapping

| Function | ESP32 pin |
|---|---:|
| L298N IN1 | GPIO 18 |
| L298N IN2 | GPIO 19 |
| L298N ENA / PWM | GPIO 21 |
| Soil-moisture analog input | GPIO 36 |

The main sketch uses the ESP32 Arduino core, `WiFi`, time/NTP support, and
`BlynkSimpleEsp32`. Replace the placeholder Blynk and Wi-Fi values locally
before compiling. Never commit real credentials.

## Status and scope

This is preserved coursework by Rafi Kamil Arief. Credentials and student ID
values were removed from the public copy. Source organization and secret scans
were checked during curation, but compilation and hardware behavior were not
re-verified. Calibration values, library versions, and the ESP32 Arduino core
version may need adjustment.

No standalone circuit-schematic file was found for this exact 2023 project;
the repository therefore includes the original prototype photograph instead
of attaching a schematic from a different irrigation project.

