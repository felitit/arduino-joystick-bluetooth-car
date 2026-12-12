# Arduino Joystick Bluetooth Car

> A two-wheel-drive Arduino car driven by a joystick remote over Bluetooth, with ultrasonic obstacle stopping and a simple autonomous mode.

<!-- Add a photo or GIF: docs/assets/demo.gif -->

## Overview

The project has two sketches, one per Arduino Uno:

- `firmware/transmitter`: reads an HW-504 joystick and sends commands through an HC-05 module.
- `firmware/receiver`: receives commands through an HC-06 module and drives the motors through an L298N.

Each message is two bytes: a command (`F`, `B`, `L`, `R`, `S`, `M`) and a speed (0-255). The transmitter sends a message only when the command changes or the speed changes by more than 4.

## Key Features

- Proportional forward and reverse speed from the joystick (60-255), fixed turn speed (180).
- In manual mode the car stops if the sensor facing the direction of travel reads less than 15 cm.
- The joystick button switches between manual and autonomous mode.
- In autonomous mode the car drives forward, and on an obstacle closer than 25 cm it backs up, measures both sides and turns toward the more open one.

## Tech Stack / Bill of Materials (BOM)

### Software

- Arduino C++ (AVR core)
- `SoftwareSerial`

### Hardware

| Component | Model | Qty | Notes |
| :--- | :--- | :---: | :--- |
| Microcontroller | Arduino Uno R3 | 2 | Remote and car |
| Joystick | HW-504 | 1 | With push button |
| Bluetooth module | HC-05 | 1 | Remote |
| Bluetooth module | HC-06 | 1 | Car |
| Motor driver | L298N | 1 | |
| DC gear motor | N20 | 2 | |
| Ultrasonic sensor | HC-SR04 or compatible | 2 | Front and rear |

A battery for each board is also needed.

The chassis files are not included in this repository. The car uses "Arduino Base Car (L298N, N20, Uno R3)" by kaushik, published on MakerWorld under CC BY-NC.

## Architecture / Wiring Diagram

<!-- Add a diagram: docs/assets/diagram.png -->

### Remote

| Part | Pin | Arduino |
| :--- | :--- | :--- |
| HW-504 | VRx | A0 |
| HW-504 | VRy | A1 |
| HW-504 | SW | D2 |
| HC-05 | TXD | D8 |
| HC-05 | RXD | D9 |

### Car

| Part | Pin | Arduino |
| :--- | :--- | :--- |
| HC-06 | TXD | D10 |
| HC-06 | RXD | D11 |
| L298N | IN1, IN2 (left motor) | D2, D3 |
| L298N | IN3, IN4 (right motor) | D4, D5 |
| L298N | ENA, ENB (speed) | D6, D9 |
| Front sensor | TRIG, ECHO | D12, D13 |
| Rear sensor | TRIG, ECHO | A1, A0 |

The Bluetooth RXD pins are 3.3 V inputs. Use a voltage divider between the Arduino TX pin and the module.

## Getting Started

### Prerequisites

- Arduino IDE (`SoftwareSerial` is included with the AVR core).
- An HC-05 configured as master and paired with the HC-06, both at 9600 baud.

### Installation & Setup

1. Clone the repository:
   ```bash
   git clone https://github.com/felitit/arduino-joystick-bluetooth-car.git
   ```
2. Open `firmware/transmitter/transmitter.ino`, select **Arduino Uno** and the port, then upload to the remote board.
3. Repeat with `firmware/receiver/receiver.ino` for the car board.

## Usage

Power both boards and wait for the modules to connect. Push the joystick to drive. Press the joystick button to switch modes.

Serial monitor output is available at 38400 baud on the remote and 9600 baud on the car.

## Roadmap / Future Improvements

- [ ] Add a link-loss failsafe. If the connection drops, the car keeps executing the last command.
- [ ] Make sensor reads and autonomous maneuvers non-blocking. Commands are delayed while they run.
- [ ] Replace time-based turns in autonomous mode. Turn angle depends on motors and battery voltage.

Identifiers and serial messages in the code are in Turkish.

## License

MIT. See [LICENSE](LICENSE). The license covers the code in this repository, not the third-party chassis model.
