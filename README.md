# ESP32 BLE Gamepad

A wireless Bluetooth Low Energy gamepad built on a breadboard with an ESP32-WROOM-32.

![Gamepad on breadboard](images/gamepad.png)

## Features
- 13 buttons: face, shoulder, Start, Select, PS and two stick clicks
- Two analog joysticks with a centre deadzone and Y-axis inversion
- Button debouncing (5 ms)
- About 100 reports per second (10 ms loop delay)

## Hardware
- ESP32-WROOM-32 development board
- 2 × analog joystick modules
- 11 × push buttons
- Breadboard, jumper wires, USB cable

## Pin mapping (from the code)
| Input | GPIO |
|---|---|
| Cross, Circle, Triangle, Square | 19, 22, 23, 21 |
| L1, L2, R1, R2 | 13, 12, 18, 5 |
| Start, Select, PS | 26, 25, 27 |
| L3, R3 | 34, 33 |
| Left stick X, Y | 36, 39 |
| Right stick X, Y | 35, 32 |

Buttons connect to GND. GPIO 34 has no internal pull-up, so L3 needs an external 10 kΩ resistor to 3.3 V.

## Build
1. Install ESP32 board support in the Arduino IDE.
2. Install the ESP32-BLE-Gamepad library.
3. Upload `code/gamepad/gamepad.ino`.
4. Pair the device over Bluetooth.

## Testing
![Mobile app test](images/test-mobile.png)
![Browser test](images/test-web.png)

## Team
Sujay R. Thakar and Darshit Mithaiwala
