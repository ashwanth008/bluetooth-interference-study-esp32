# ESP32 OLED menu

[Open the Arduino sketch](ESP32_OLED_Menu.ino) · [Project overview](../../README.md)

This standalone demo scrolls through three information pages on a 128 × 64 display. It shows fixed configuration values and requires no radio hardware.

## Connections

| Component | ESP32 connection | Other connection |
| --- | --- | --- |
| OLED VCC | 3.3 V | |
| OLED GND | GND | |
| OLED SDA | GPIO 5 | |
| OLED SCL | GPIO 4 | |
| UP button | GPIO 32 | GND |
| DOWN button | GPIO 22 | GND |
| SELECT button | GPIO 33 | GND |
| Optional indicator LED | GPIO 27 through a 330 Ω resistor to the anode | Cathode to GND |

Use normally open momentary buttons. The internal pull-ups keep each input HIGH until a press connects it to ground. Use GPIO numbers, not physical header positions.

## Run the menu

1. Download and extract the repository ZIP. Open `firmware/ESP32_OLED_Menu/ESP32_OLED_Menu.ino` in Arduino IDE. Select the matching ESP32 board and port.
2. Install Adafruit SSD1306 and Adafruit GFX Library with their dependencies. Wire comes with the ESP32 board package.
3. Upload the sketch. The screen should show Home and two menu rows.
4. Tap UP or DOWN to move through three pages. SELECT opens a page. Release and press SELECT again to return. Allow just over 100 ms for each press and release.
5. If the screen is blank, check the common ground, SDA and SCL order, and the display address. This sketch assumes a 128 × 64 SSD1306 at 0x3C.

## Navigation checks

| Action | Expected result |
| --- | --- |
| Press UP from OLED settings | The selection wraps to About. |
| Hold DOWN from About | The selection moves once to OLED settings. |
| Press SELECT on Button pins | The screen lists the three button GPIOs. |
| Press SELECT again | The menu returns with Button pins highlighted. |

The sketch uses elapsed time for debouncing. It keeps reading the controls while each input settles. Navigation was tested with simulated button input. A physical board and display have not been tested.
