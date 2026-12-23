# Bluetooth Interference Study Using ESP32

**Ashwanth K.** · First embedded systems project · [@ashwanth008](https://github.com/ashwanth008)

I started this project with a question about Bluetooth interference. Building the ESP32 interface gave me a second question to work through. When I press a button and the OLED shows a new status, what has the device actually verified?

This repository documents the interface I designed, the communication protocols I worked with, and the limits of what I could conclude from the display.

## Code

[Open the Arduino sketch](firmware/ESP32_OLED_Menu/ESP32_OLED_Menu.ino) · [Wiring and setup](firmware/ESP32_OLED_Menu/README.md)

The standalone demo uses a 128 × 64 SSD1306 OLED and three buttons. Use UP and DOWN to scroll through **OLED settings**, **Button pins** and **About**. SELECT opens a page or returns to the menu. The displayed values describe the configuration. The demo does not measure Bluetooth activity.

**Test status** — Menu navigation and debounce logic passed a host-side simulation. An ESP32 build and physical hardware test are still pending.

## Original prototype

| Part | Role in the project | What I practised |
| --- | --- | --- |
| ESP32 | Coordinates button input, menu state and screen updates | Organising embedded C++ around user actions |
| Push buttons | Navigate menus and select options | Filtering repeated input from contact bounce |
| SSD1306 OLED | Shows the current menu and diagnostic messages | Drawing readable feedback on a small display over I²C |
| SPI peripherals | Exchange data with the controller | Distinguishing peripheral communication from application behaviour |

## Design challenges

**One press, one selection.** A mechanical button can briefly switch between open and closed contacts during a single press. My code includes debouncing to keep those transitions from turning into extra menu actions.

**Useful feedback on a small screen.** I separated menu navigation from status messages. The original diagnostic screen included a failure message that prompts a wiring check. That message describes a possible program state. Its presence in the code does not establish that a physical test failed.

**Knowing what a test proves.** A responsive screen tells me the interface is running. A successful peripheral check provides evidence about local communication. Neither tells me whether another device received its Bluetooth data.

## Bluetooth and interference

Bluetooth shares the 2.4 GHz band with other devices. A receiver may have difficulty decoding a transmission when other signals overlap it in time and frequency. Bluetooth can change channels to reduce repeated overlap. Distance, obstacles and device behaviour can also affect a connection.

My project notes contain no recorded packet counts, latency measurements or controlled comparisons. I cannot claim a measured effect on Bluetooth performance from this prototype.

## Project notes

- [Interface design and lessons learned](docs/interface.md)
- [Observation worksheet for passive testing](docs/observations.md)

This repository includes the display and button interface only. Radio firmware and interference-generation procedures are excluded.
