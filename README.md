
# Autonomous Dice-Flipping Robot

A personal embedded systems and mechatronics project that uses a microcontroller, MPU6050 motion sensor, and five servo motors to automatically rotate a dice until the number six faces upward.

## Hardware & Software

- **Microcontroller:** Arduino / ESP32
- **Sensor:** MPU6050 accelerometer and gyroscope
- **Actuators:** Five servo motors
- **Mechanical Design:** SolidWorks and 3D printing
- **Programming:** Arduino C/C++

## How It Works

1. The MPU6050 measures the dice's orientation using acceleration data.
2. The controller checks accelerometer and gyroscope readings to determine whether the dice has stopped moving.
3. After eight consecutive stable readings, the controller identifies the upward-facing number.
4. If the number is not six, the corresponding servo actuates to flip the dice.
5. The process repeats until six faces upward.

## Project Documentation

For details on the mechanical design, actuator selection, control logic, engineering challenges, and testing, see the [Project Showcase](https://docs.google.com/document/d/1piCwQN__iXtbV2hDFdl12C7HCBy-czSX5wKyUlr17So/edit?usp=sharing).

## Demonstration

[Watch the Robot in Action](https://youtu.be/F_clrjgVpsE)
