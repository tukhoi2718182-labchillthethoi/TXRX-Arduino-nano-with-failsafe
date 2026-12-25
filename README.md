# 8-Channel RC Wireless Controller – Arduino Nano & NRF24L01

## 1. Project Overview

This project focuses on developing an 8-channel wireless RC (Radio Control) transmitter and receiver system using two Arduino Nano boards and NRF24L01 wireless communication modules.

The system allows users to remotely control various devices through dual-axis joysticks, potentiometers, and toggle switches.

It is designed for applications such as RC cars, mobile robots, robotics platforms, and other wireless control systems.

The system also integrates adjustable Trim functionality and a Fail-safe mechanism to improve control precision and operational safety.

## 2. Hardware Components

| Component | Quantity |
|---|---:|
| Arduino Nano | 2 |
| NRF24L01 Wireless Module | 2 |
| 2-Axis Joystick Module | 2 |
| Potentiometer | 2 |
| Toggle Switch | 2 |
| Push Buttons (Trim Control) | 6 |
| Filtering Capacitors | 2 |

## 3. System Architecture

The system consists of two main units:

- **TX (Transmitter):** Reads input signals from joysticks, potentiometers, and switches, processes Trim adjustments, and transmits control data wirelessly through the NRF24L01 module.
- **RX (Receiver):** Receives wireless data, validates incoming packets, and generates 8-channel PWM signals for external devices.

## 4. Channel Configuration

### TX – Transmitter

| Channel | Function | Arduino Nano Pin |
|---|---|---|
| CH1 | Joystick X1 | A0 |
| CH2 | Joystick Y1 | A1 |
| CH3 | Joystick X2 | A2 |
| CH4 | Joystick Y2 | A3 |
| CH5 | Potentiometer 1 | A4 |
| CH6 | Potentiometer 2 | A5 |
| CH7 | Toggle Switch 1 | D7 |
| CH8 | Toggle Switch 2 | D8 |

### Trim Control

| Channel | Trim Increase (+) | Trim Decrease (-) |
|---|---|---|
| CH1 | D1 | D2 |
| CH2 | D3 | D4 |
| CH3 | D5 | D6 |

### RX – Receiver

| Channel | Arduino Nano Pin |
|---|---|
| CH1 | D0 |
| CH2 | D2 |
| CH3 | D3 |
| CH4 | D4 |
| CH5 | D5 |
| CH6 | D6 |
| CH7 | D7 |
| CH8 | D8 |

### NRF24L01 Pin Configuration

| NRF24L01 | Arduino Nano |
|---|---|
| VCC | 3.3V |
| GND | GND |
| CE | D9 |
| CSN | D10 |
| MOSI | D11 |
| MISO | D12 |
| SCK | D13 |

## 5. Main Features

### 5.1. Wireless Communication
- 8-channel wireless data transmission.
- Operates in the 2.4 GHz frequency band.
- Data rate: 250 Kbps.
- Automatic Acknowledgment (ACK).
- Transmission interval: approximately 20 ms.

### 5.2. Trim Adjustment
- Independent Trim adjustment for CH1, CH2, and CH3.
- Adjustable center position of control channels.
- 10 µs adjustment per step.
- Continuous adjustment when holding a Trim button.
- Adjustable Trim range: ±300 µs.

### 5.3. PWM Signal Output
- 8 independent Servo-style PWM output channels.
- PWM pulse range: 1000–2000 µs.
- Center pulse width: 1500 µs.
- Compatible with standard PWM-controlled servos, ESCs, and other compatible devices.

### 5.4. Fail-safe Protection

The receiver continuously monitors incoming wireless packets.

If no valid control packet is received within 500 ms, the Fail-safe mechanism is activated automatically.

Default Fail-safe configuration:

| Channel | Fail-safe Pulse Width |
|---|---:|
| CH1–CH6 | 1500 µs |
| CH7–CH8 | 1000 µs |

When communication is restored, the receiver automatically resumes normal operation using valid incoming control data.

## 6. Technical Specifications

| Parameter | Specification |
|---|---|
| Microcontroller | Arduino Nano |
| Wireless Module | NRF24L01 |
| Operating Frequency | 2.4 GHz |
| RF Channel | 100 |
| Data Rate | 250 Kbps |
| Control Channels | 8 |
| PWM Range | 1000–2000 µs |
| Center Position | 1500 µs |
| Transmission Interval | 20 ms |
| Fail-safe Timeout | 500 ms |
| Communication Protocol | SPI / RF24 |

## 7. Software & Libraries

- Arduino IDE
- RF24 Library by TMRh20
- Servo Library
- SPI Library

## 8. Installation & Setup

1. Install the Arduino IDE.
2. Install the RF24 library.
3. Install the Servo library.
4. Upload the TX firmware to the first Arduino Nano.
5. Upload the RX firmware to the second Arduino Nano.
6. Connect both NRF24L01 modules according to the wiring configuration.
7. Power on both units and test all 8 control channels.

## 9. Applications

- RC car control systems.
- Mobile robot control.
- Servo and ESC control.
- Wireless robotics platforms.
- Remote control systems for automation projects.
- Educational projects in Robotics and Mechatronics.

## 10. Safety & Implementation Notes

- The NRF24L01 module requires a regulated 3.3V power supply.
- A decoupling capacitor should be installed near each wireless module.
- Both TX and RX must use identical RF channel, data rate, and communication address settings.
- PWM outputs and Fail-safe behavior should be tested before connecting motors or high-power actuators.
- Arduino Nano pins D0 and D1 share functions with hardware UART and require special attention during programming and debugging.

## 11. License

MIT License

Copyright (c) 2026 Khôi Tú

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
