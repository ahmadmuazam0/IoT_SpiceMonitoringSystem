# ESP32 Kitchen Spice Monitor System

## Overview

The ESP32 Kitchen Spice Monitor System is a smart embedded IoT-based kitchen inventory monitoring system designed to monitor the quantity and status of multiple spice containers in real time.

The system uses:

* ESP32
* HX711 Load Cell Amplifiers
* Load Cells
* IR Sensors
* 16x2 I2C LCD
* Buzzer
* Web Dashboard
* FreeRTOS Multitasking

The system creates its own WiFi Hotspot and hosts a responsive web dashboard accessible directly from mobile phones, tablets, and laptops without requiring internet connectivity.

---

# Features

## Real-Time Weight Monitoring

* Supports 5 independent spice containers
* Each container uses:

  * 1 Load Cell
  * 1 HX711 Amplifier
* Real-time weight measurement
* Noise filtering and smoothing
* Negative value rejection
* Tare functionality

---

## Lid Open/Close Detection

IR sensors are used to detect whether the spice container lid is:

* OPEN
* CLOSED

This status is displayed on:

* Web dashboard
* Serial monitor
* LCD

---

## Smart Stock Monitoring

Each container supports:

* Low stock threshold
* Empty stock threshold

Automatic status detection:

| Status    | Condition                    |
| --------- | ---------------------------- |
| NORMAL    | Weight above threshold       |
| LOW STOCK | Weight below low threshold   |
| EMPTY     | Weight below empty threshold |

---

## Buzzer Alert System

Different buzzer patterns:

| Condition       | Buzzer Pattern |
| --------------- | -------------- |
| Low Stock       | Slow beep      |
| Empty Container | Fast beep      |

Features:

* Alarm bypass button
* Individual container alarm enable/disable

---

## LCD Display

16x2 I2C LCD displays:

* AP Name
* IP Address
* Container information
* Remaining percentage
* LOW/EMPTY alerts

Example:

```text
B1: Salt
75% Left OK
```

---

## Web Dashboard

Responsive mobile-friendly dashboard accessible through browser.

Features:

* Live weight monitoring
* Threshold configuration
* Tare buttons
* Alarm toggling
* Lid open/close status
* Real-time updates

---

# System Architecture

```text
+-----------------------+
|       ESP32           |
+-----------------------+
        |     |     |
        |     |     |
   HX711s   IRs   LCD
        |
   Web Dashboard
        |
    Mobile Phone
```

---

# Hardware Requirements

| Component        | Quantity |
| ---------------- | -------- |
| ESP32 Dev Board  | 1        |
| HX711 Modules    | 5        |
| Load Cells       | 5        |
| IR Sensors       | 5        |
| I2C LCD 16x2     | 1        |
| Active Buzzer    | 1        |
| Jumper Wires     | Multiple |
| Breadboard / PCB | 1        |

---

# Pin Configuration

## HX711

| Container | DT Pin  | SCK Pin |
| --------- | ------- | ------- |
| 1         | GPIO 14 | GPIO 12 |
| 2         | GPIO 27 | GPIO 12 |
| 3         | GPIO 26 | GPIO 12 |
| 4         | GPIO 25 | GPIO 12 |
| 5         | GPIO 33 | GPIO 12 |

---

## IR Sensors

| Sensor | GPIO    |
| ------ | ------- |
| IR1    | GPIO 4  |
| IR2    | GPIO 16 |
| IR3    | GPIO 17 |
| IR4    | GPIO 18 |
| IR5    | GPIO 19 |

---

## Other Peripherals

| Device  | GPIO    |
| ------- | ------- |
| Buzzer  | GPIO 23 |
| LCD SDA | GPIO 21 |
| LCD SCL | GPIO 22 |

---

# Software Architecture

The project is fully modular.

## File Structure

```text
KitchenSpiceMonitor/
│
├── KitchenSpiceMonitor.ino
│
├── config.h
├── globals.h
├── globals.cpp
│
├── lcd_manager.h
├── lcd_manager.cpp
│
├── sensor_manager.h
├── sensor_manager.cpp
│
├── web_server.h
├── web_server.cpp
│
├── json_manager.h
├── json_manager.cpp
│
├── buzzer.h
├── buzzer.cpp
│
├── tasks.h
├── tasks.cpp
│
├── html_page.h
```

---

# FreeRTOS Tasks

## Sensor Task

Handles:

* HX711 updates
* Weight filtering
* Lid detection
* Threshold checks

---

## LCD Task

Handles:

* LCD updates
* Rotating container display

---

## Buzzer Task

Handles:

* Alert sounds
* Alarm patterns

---

## Serial Task

Handles:

* Serial debugging
* Sensor logs

---

# WiFi Hotspot

ESP32 creates its own hotspot.

## Default Credentials

| Parameter  | Value       |
| ---------- | ----------- |
| SSID       | KSM         |
| Password   | 12345678    |
| IP Address | 192.168.4.1 |

---

# Accessing Dashboard

## Step 1

Power ON ESP32.

---

## Step 2

Connect mobile or laptop to:

```text
SSID: KSM
PASSWORD: 12345678
```

---

## Step 3

Open browser and visit:

```text
http://192.168.4.1
```

---

# Weight Calibration

Each load cell requires calibration.

## Calibration Variable

Inside container initialization:

```cpp
containers[i].calibrationFactor = 420.0;
```

Adjust according to your load cell.

---

# Noise Filtering

The project includes:

## Low Pass Filtering

```cpp
filtered =
(filtered * 0.85f) +
(raw * 0.15f);
```

---

## Noise Removal

```cpp
if(filtered < 1.0f)
filtered = 0;
```

---

# Tare Function

The tare button:

* Removes current container offset
* Sets current weight as zero

Useful when:

* Empty jar is placed
* Container replaced

---

# LCD Startup Screen

Example:

```text
AP: KSM
192.168.4.1
```

---

# Example Dashboard

Each container card displays:

* Spice name
* Weight
* Lid status
* LOW/EMPTY/NORMAL status
* Threshold controls
* Tare button
* Alarm toggle button

---

# Required Arduino Libraries

Install from Arduino Library Manager.

## Required Libraries

### ESP32 Board Package

Install:

* ESP32 by Espressif Systems

---

### Libraries

| Library           | Author          |
| ----------------- | --------------- |
| ESPAsyncWebServer | me-no-dev       |
| AsyncTCP          | me-no-dev       |
| HX711_ADC         | Olav Kallhovd   |
| ArduinoJson       | Benoit Blanchon |
| hd44780           | Bill Perry      |

---

# Arduino IDE Settings

## Board

```text
ESP32 Dev Module
```

---

## Flash Frequency

```text
80 MHz
```

---

## Upload Speed

```text
115200
```

---

# Troubleshooting

## LCD Showing Garbage Characters

### Fixes

* Use proper I2C address
* Use:

```cpp
Wire.begin(21,22);
```

* Use:

```cpp
Wire.setClock(100000);
```

* Ensure proper grounding

---

## HX711 Showing Zero

### Possible Causes

* Wrong calibration factor
* Incorrect wiring
* Negative raw values
* Sensor saturation

---

## Webpage Not Opening

### Fixes

* Connect to ESP32 hotspot
* Visit:

```text
192.168.4.1
```

* Disable mobile data on phone

---

## Weight Fluctuation

### Fixes

* Improve grounding
* Use stable 5V supply
* Increase filtering factor
* Avoid loose wires

---

# Future Improvements

Possible upgrades:

* Cloud connectivity
* MQTT support
* Firebase integration
* Mobile app
* Battery backup
* SD card logging
* OTA firmware updates
* Touchscreen LCD
* Voice assistant integration
* AI-based usage prediction

---

# Developed By

## Muhammad Zain Saddique

Embedded Systems & IoT Developer

---

# License

This project is open-source and available for educational and personal use.

---

# Conclusion

This project demonstrates:

* Embedded Systems
* IoT
* ESP32 Networking
* Sensor Integration
* FreeRTOS
* Web Dashboard Design
* Real-Time Monitoring
* Modular Firmware Architecture

A complete production-style smart kitchen monitoring solution using ESP32.
