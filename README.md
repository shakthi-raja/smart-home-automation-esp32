# Smart Home Automation with ESP32 and Blynk

An IoT-based smart home automation prototype built with an ESP32, Blynk, and a set of environmental sensors. The system combines remote control, automatic device behavior, and local visual/audio feedback to manage lighting and fan operation in a small-room setup.

## Overview

This project demonstrates how an ESP32 can coordinate multiple sensors and outputs to create a responsive smart home system. It supports manual control through the Blynk mobile app, automatic control based on room conditions, and on-device feedback through an OLED display and buzzer.

## Key Features

- Remote fan and lighting control through the Blynk app
- Automatic fan control based on temperature readings
- Automatic lighting control using motion and ambient light detection
- Clap-based light mode switching using a sound sensor
- OLED wake-up behavior triggered by proximity detection
- Local status feedback using an OLED display and buzzer

## Hardware Components

- ESP32 development board
- DHT22 temperature sensor
- PIR motion sensor
- LDR/light sensor module
- Sound sensor module
- HC-SR04 ultrasonic sensor
- 0.96" I2C OLED display
- Relay module for fan control
- LED output for lighting control
- Buzzer
- Breadboard, jumper wires, and power supply

## Pin Mapping

| Module            | ESP32 Pin | Notes                                |
| ----------------- | --------- | ------------------------------------ |
| DHT22 Data        | GPIO 4    | Digital 1-wire protocol              |
| LDR Sensor        | GPIO 34   | Input used for dark/bright detection |
| PIR Motion Sensor | GPIO 25   | `HIGH` when motion is detected       |
| Sound Sensor      | GPIO 14   | `HIGH` on sound detection            |
| Ultrasonic TRIG   | GPIO 12   | Trigger pulse output                 |
| Ultrasonic ECHO   | GPIO 27   | Echo pulse input                     |
| Buzzer            | GPIO 13   | Active buzzer feedback output        |
| LED Chain         | GPIO 2    | Output through a 220 ohm resistor    |
| Relay Module      | GPIO 5    | `LOW` = relay on, `HIGH` = relay off |
| OLED SDA          | GPIO 21   | Default ESP32 I2C data line          |
| OLED SCL          | GPIO 22   | Default ESP32 I2C clock line         |

## Wiring Notes

- The HC-SR04 `ECHO` line is connected through a voltage divider using `1k ohm` and `2k ohm` resistors to safely reduce the signal level for the ESP32.
- The relay module is powered from a separate `9V` battery supply in the physical setup.
- The LED chain uses `3 LEDs in parallel`.
- GPIO `2` drives the LED chain through a `220 ohm` resistor, so the LEDs are not connected directly to the ESP32 pin.
- The relay logic in code is active-low, which means `LOW` turns the fan on and `HIGH` turns it off.

## System Behavior

- `Fan mode`
  Supports `OFF`, `ON`, and `AUTO` modes through Blynk.
- `Light mode`
  Supports `OFF`, `ON`, and `AUTO` modes, with clap-based cycling.
- `AUTO fan logic`
  Turns the relay on when the measured temperature exceeds the configured threshold.
- `AUTO light logic`
  Turns the light on when motion is detected and the ambient environment is dark.
- `OLED display`
  Shows live system state and wakes when a nearby object is detected.

## Project Structure

```text
.
|-- README.md
|-- main.ino
|-- secrets.example.h
|-- docs/
|   `-- images/
|       |-- hardware-setup-01.jpg
|       `-- hardware-setup-02.jpg
`-- .gitignore
```

## Setup

### 1. Install Required Libraries

Install the following Arduino libraries before uploading the sketch:

- `Blynk`
- `DHT sensor library`
- `Adafruit GFX Library`
- `Adafruit SSD1306`

### 2. Configure Secrets

Private credentials are intentionally excluded from version control.

1. Copy `secrets.example.h` to `secrets.h`.
2. Update the file with your Blynk credentials and Wi-Fi details.
3. Keep `secrets.h` local only.

Example:

```cpp
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "YOUR_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"
#define WIFI_SSID "YOUR_WIFI_NAME"
#define WIFI_PASS "YOUR_WIFI_PASSWORD"
```

### 3. Upload the Sketch

1. Open `main.ino` in the Arduino IDE.
2. Select your ESP32 board and port.
3. Install the ESP32 board package if it is not already available.
4. Upload the sketch to the device.

## Project Images

![Hardware setup 1](docs/images/hardware-setup-01.jpg)

![Hardware setup 2](docs/images/hardware-setup-02.jpg)
