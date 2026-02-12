# 🚗 ESP32 Tank PWM Web Controller

Web-based dual motor control system using ESP32 in Access Point mode.\
Control left and right motors independently via browser with PWM speed
control.

------------------------------------------------------------------------

## 📌 Overview

This project turns an ESP32 into a WiFi Access Point and hosts a web
interface to control two DC motors (tank drive style).\
Each motor can move forward or backward using PWM for speed control.

------------------------------------------------------------------------

## 🛠 Hardware Requirements

-   ESP32 Dev Board
-   Motor Driver (L298N / L9110 / MX1508 or similar)
-   2x DC Motors
-   External power supply for motors
-   Jumper wires

------------------------------------------------------------------------

## 🔌 Pin Configuration

  Function          GPIO
  ----------------- ------
  Left PWM          26
  Left Direction    25
  Right PWM         33
  Right Direction   32

You can modify the GPIO pins in the code if needed.

------------------------------------------------------------------------

## ⚙️ PWM Configuration

-   Frequency: 1000 Hz
-   Resolution: 8-bit (0--255)
-   Default Speed: 180

``` cpp
const int SPEED = 180;
```

Adjust `SPEED` to change motor power.

------------------------------------------------------------------------

## 📶 WiFi Configuration

ESP32 creates its own WiFi network:

SSID: ESP32_TANK\
Password: 12345678

### How to Connect

1.  Upload the code to ESP32\
2.  Open Serial Monitor (115200 baud)\
3.  Note the printed IP address\
4.  Connect to WiFi: ESP32_TANK\
5.  Open browser and enter the IP address

------------------------------------------------------------------------

## 🌐 Web Control Interface

### Left Motor

-   Forward\
-   Backward

### Right Motor

-   Forward\
-   Backward

Behavior: - Press and hold → Motor runs\
- Release → Motor stops

------------------------------------------------------------------------

## 🧠 How It Works

### Access Point Mode

``` cpp
WiFi.softAP(ssid, password);
```

### Web Server Routes

  URL   Action
  ----- ----------------
  /LF   Left Forward
  /LB   Left Backward
  /RF   Right Forward
  /RB   Right Backward
  /S    Stop

------------------------------------------------------------------------

## ⚠️ Important Notes

-   Do NOT power motors directly from ESP32 5V\
-   Use separate motor power supply\
-   Make sure ESP32 GND and Motor Driver GND are connected together

------------------------------------------------------------------------

## 🚀 Possible Improvements

-   Add speed slider (real-time control)\
-   Add forward/backward combined buttons\
-   Add turning mode (tank steering)\
-   Add soft start to prevent sudden jerk\
-   Add battery voltage monitoring\
-   Upgrade to WebSocket for smoother control

------------------------------------------------------------------------

## 📁 Project Structure

ESP32_TANK_PWM.ino\
README.md

------------------------------------------------------------------------

## 📜 License

Free for educational and personal use.
