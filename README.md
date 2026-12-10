# Arduino Human-Following Rover with I2C OLED Telemetry

[![Platform: Arduino Uno](https://img.shields.io/badge/Platform-Arduino_Uno-00979D?style=flat-square&logo=arduino&logoColor=white)](https://github.com/ALWINTR/Arduino-Human-Following-Robot)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue?style=flat-square)](LICENSE)

Ultrasonic target-following mobile robot built on **Arduino Uno**, **HC-SR04** proximity sensing, **L298N dual H-bridge drive**, and a **0.96" SSD1306 I2C OLED** displaying live human-detection status alongside printable A4 & mobile wiring guides.

## Hardware Pinout

| Module | Arduino Pin Mapping |
| :--- | :--- |
| SSD1306 OLED (`0x3C`) | `SDA -> A4`, `SCL -> A5` |
| HC-SR04 Ultrasonic | `TRIG -> D9`, `ECHO -> D10` |
| L298N Motor Driver | `ENA=D5`, `IN1=D6`, `IN2=D7`, `IN3=D8`, `IN4=D4`, `ENB=D3` |
