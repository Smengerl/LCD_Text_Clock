# LCD Text Clock

[![3D Printing](https://img.shields.io/badge/3D_printing-STL-green)](#3d-printed-parts)
[![PlatformIO](https://img.shields.io/badge/ESP32-PlatformIO-green)](#software)
[![License](https://img.shields.io/badge/license-CC%20BY--SA%204.0-blue)](http://creativecommons.org/licenses/by-sa/4.0/)

**Time, spelled out.** No hands, no digits: this clock simply tells you it is "ten past half seven". An ESP32, a character LCD and a printed housing make a desk clock that reads like a sentence.

<img src="./print/gallery/hero.jpg" alt="Text clock with four push buttons showing the time in German words" width="820" />

*Rendering, without the optional acrylic plate.*

- **🔤 Words instead of digits** - Time and date as text like "five minutes to four" (the texts in the firmware are German)
- **📶 Always right** - Sets the time via NTP
- **✨ Alive** - Animated transitions between texts
- **🔘 Your choice** - With four push buttons to flip through pages, or without
- **💡 Considerate** - With push buttons, the backlight dims and switches off by itself
- **🖥️ Flexible** - Firmware for 16 × 2, 40 × 2 and 20 × 4 displays; the housing is made for 20 × 4

The project is meant as an example of how to present text nicely on an LCD. It is easy to extend and adapt to your own use case.

## In real life

| Without push buttons | With 4 push buttons |
| -------------------- | ------------------- |
| ![Clock without push buttons](./print/photos/example_usage_nobuttons.jpg) | ![Clock with push buttons](./print/photos/example_usage.jpg) |

## Table of Contents

- [In real life](#in-real-life)
- [Inside](#inside)
- [Mechanics](#mechanics)
- [Electronics](#electronics)
- [Software](#software)
- [Assembly](#assembly)
- [Usage](#usage)
- [Customization ideas](#customization-ideas)
- [Development](#development)
- [Acknowledgements](#acknowledgements)
- [License](#license)
- [Authors](#authors)

## Inside

Five layers from front to back: the front, the optional tinted acrylic plate, the display, the ESP32 and the back. The button unit slides into the top.

<img src="./print/gallery/exploded.jpg" alt="Exploded view of the clock with all layers and screws" width="820" />

| ESP32 and buttons in the back | Version without push buttons | Back with cooling slots |
| :---: | :---: | :---: |
| <img src="./print/gallery/inside.jpg" width="270" alt="Open back with ESP32 and button unit"> | <img src="./print/gallery/plain.jpg" width="270" alt="Clock without push buttons"> | <img src="./print/gallery/back.jpg" width="270" alt="Back of the clock"> |

## Mechanics

The housing consists of a front (upper part) and a back (lower part). There are two versions, with and without push buttons.

| Front | Back | Isometric |
| ----- | ---- | --------- |
| ![Front, photo](./print/photos/front.jpg) | ![Back, photo](./print/photos/back.jpg) | ![Isometric view, photo](./print/photos/iso.jpg) |

### 3D-printed parts

Print the parts of **one** version, each once. The files are in `print/stl`, already in print orientation: load them as they are. The pictures show each part on the print bed.

| Part | On the print bed | Version | Time | Weight |
| ---- | ---------------- | ------- | ---- | ------ |
| [Upper_part.stl](./print/stl/Upper_part.stl) | <img src="./print/png/Upper_part.png" alt="Upper part" width="250"/> | with buttons | 1 h 16 min | 37 g |
| [Lower_part.stl](./print/stl/Lower_part.stl) | <img src="./print/png/Lower_part.png" alt="Lower part" width="250"/> | with buttons | 60 min | 29 g |
| [Pushbutton_base.stl](./print/stl/Pushbutton_base.stl) | <img src="./print/png/Pushbutton_base.png" alt="Push button base" width="250"/> | with buttons | 20 min | 5.1 g |
| [Pushbutton_cover.stl](./print/stl/Pushbutton_cover.stl) | <img src="./print/png/Pushbutton_cover.png" alt="Push button cover" width="250"/> | with buttons | 20 min | 3.3 g |
| [Upper_part_nobuttons.stl](./print/stl/Upper_part_nobuttons.stl) | <img src="./print/png/Upper_part_nobuttons.png" alt="Upper part without push buttons" width="250"/> | without buttons | 1 h 13 min | 39 g |
| [Lower_part_nobuttons.stl](./print/stl/Lower_part_nobuttons.stl) | <img src="./print/png/Lower_part_nobuttons.png" alt="Lower part without push buttons" width="250"/> | without buttons | 56 min | 28 g |
| **Total with buttons** | | | **2 h 56 min** | **74 g** |
| **Total without buttons** | | | **2 h 9 min** | **67 g** |

**Print settings**

- PETG, 0.4 mm nozzle, 0.2 mm layers, 2 walls, 5 top and 3 bottom layers, 15 % grid infill, textured PEI plate.
- No supports, no brim, no raft.
- Optional: fuzzy skin on the outer walls, ironing on top of the push button base and cover.
- The front of the clock lies face down on the bed. Printed the other way round and with ironing it can look cleaner, but it then needs a lot of support material.

Times and weights are estimates from Bambu Studio, not measured prints (Bambu Lab H2D, process *0.20mm Standard @BBL H2D*, one part per plate).

### Screws and acrylic plate

| Part | Qty | Used for |
| ---- | --- | -------- |
| Cylinder head screw M3×5 (DIN EN ISO 4762) | 4 | ESP32 to the back |
| Cylinder head screw M3×8 (DIN EN ISO 4762) | 4 | Display to the front. **Without the acrylic plate use M3×5**, M3×8 can hit the bottom of the holes |
| Cylinder head screw M3×10 (DIN EN ISO 4762) | 4 | Back to front |
| Acrylic plate, 100 × 49 × 2 mm, tinted black | 1 | Optional, in front of the display for a cleaner look (not used in the photos) |

### Cutting the acrylic plate

<img src="./print/acrylic/acrylic_plate.png" alt="Acrylic plate, 100 x 49 x 2 mm" width="500"/>

- Straight edges, no holes. Leave the protective film on while cutting and deburr the edges.
- The pocket in the housing measures 101 × 50 mm, so there is 0.5 mm clearance on each side. The visible opening is 93 × 39 mm.
- Laser cutter or CNC: [DXF](./print/acrylic/acrylic_plate.dxf) or [SVG](./print/acrylic/acrylic_plate.svg) (cutting line only, in mm).
- By hand: [PDF](./print/acrylic/acrylic_plate.pdf). Print it at 100 % (actual size) and check that the outline is exactly 100 mm wide.

## Electronics

### Electronic parts

| Part | Qty | Unit price | Example | Notes |
| ---- | --- | ---------- | ------- | ----- |
| ESP32 development board, 30 pins, with ESP32-WROOM-32 module | 1 | 5 USD | [AliExpress](https://de.aliexpress.com/item/1005006474308440.html) | "ESP32 DevKit V1" form factor: about 52 × 28 mm, four mounting holes for M3 at about 47.5 × 23 mm, USB-C, USB chip CH340C. The 38 pin boards (ESP32-DevKitC) do not fit, they have no mounting holes |
| 2004A character LCD module (20 × 4 characters, HD44780 compatible) | 1 | 5 USD | [AliExpress](https://de.aliexpress.com/item/1005006656450425.html) | Board 98 × 60 mm, mounting holes for M3 at 93 × 55 mm, frame 97 × 39.5 mm. A "negative" LCD (colored characters on black) looks best, especially behind the acrylic plate |
| PCF8574 I2C module for LCD (16 pins) | 1 | 1-2 USD | [AliExpress](https://de.aliexpress.com/item/1005006686091415.html) | About 42 × 19 mm, soldered to the back of the LCD. Pick one with a backlight jumper, see [Backlight](#backlight-two-variants) |
| 4 button module | 1 (optional) | 1-2 USD | [AliExpress](https://de.aliexpress.com/item/1005007272677522.html) | **Has integrated pull-up resistors** (pins V, G, 1 to 4). The housing is made for a board of 56 × 16 mm with buttons 12.5 mm apart. Unsolder its SMD LED |
| Jumper wires | 5 (11 with buttons) | < 1 USD |  | 4 for the I2C module, 1 for the backlight (variant B only), 6 for the button module |

Total cost: about 10-15 USD.

### Wiring

Go by the labels on your boards, the order of the pins can differ, especially on the button module.

| ESP32 pin | Connected to |
| --------- | ------------ |
| D21 (GPIO 21) | SDA of the I2C module |
| D22 (GPIO 22) | SCL of the I2C module |
| VIN (5 V) | VCC of the I2C module |
| GND | GND of the I2C module and of the button module |
| D32 (GPIO 32) | LED anode pin of the I2C module (backlight variant B only, jumper removed) |
| 3V3 | V of the button module (optional) |
| VP, VN, D34, D35 (GPIO 36, 39, 34, 35) | buttons 1 to 4 (optional) |

### Schematic

![Schematic: button module, ESP32, I2C module and display, with both backlight variants](./schematics/schematic.svg)

### Push buttons: integrated pull-ups

The 4 button module has a pull-up resistor for each button on its board, so no external resistors are needed. **They only work if the V pin of the module is connected to 3V3.** Do not use 5 V, the ESP32 inputs are not 5 V tolerant. GPIO 34 to 39 have no internal pull-up resistors, so without V the buttons trigger at random. The buttons switch to ground.

### Backlight: two variants

| | A: through the I2C module | B: directly from GPIO 32 |
| --- | --- | --- |
| Jumper on the I2C module | stays on | removed |
| Wiring | D32 stays open | D32 to the upper jumper pin (LED anode) |
| Firmware | remove `HAS_BACKLIGHT` | default |
| Function | always on | with push buttons: switches off after 10 s, fades in and out. Without: always on |
| LED current | switched by the transistor of the module, from 5 V | comes out of the GPIO |

> [!WARNING]
> **Risk of variant B:** the backlight current flows directly through a GPIO of the ESP32 (at most 40 mA). The current of the recommended display has not been measured. The firmware lowers the drive strength of GPIO 32 (`BACKLIGHT_DRIVE_STRENGTH`, default about 10 mA according to the ESP32 datasheet instead of about 20 mA). This reduces the current, but it is **not a guaranteed current limit**, and dimming with PWM does not lower the peak current. To be safe, measure the current, or use variant A. If the display is too dark in variant B, a higher drive strength means more current.

## Software

You need [PlatformIO](https://platformio.org/). It downloads the required libraries by itself.

1. Clone the repository:

   ```sh
   git clone https://github.com/Smengerl/LCD_Text_Clock.git
   ```

2. Open the project in PlatformIO.
3. Check the settings in [src/lcd_text_clock_config.hpp](./src/lcd_text_clock_config.hpp):
   - `HAS_BUTTONS`: **without the button module you must remove this line.** Otherwise the open inputs can flip the pages at random
   - `HAS_BACKLIGHT`: remove the line if you do not use the backlight control (see [Backlight](#backlight-two-variants))
   - `BACKLIGHT_DRIVE_STRENGTH`: drive strength of GPIO 32 in backlight variant B
   - `TIMEZONE`, `NTP_SERVER`: the default is Central European Time and `pool.ntp.org`
   - `I2C_ADDRESS_LCD`: the default is `0x27`
   - `LCD_CHAR_PER_LINE`, `LCD_LINES`: size of the display, the default is 20 × 4
4. Compile the project and upload it to the ESP32.

## Assembly

Wire and flash the electronics first and test them on the table.

1. Only with push buttons: click the button module into `Pushbutton_base`, snap `Pushbutton_cover` on top and slide the unit into the lower part.
2. Screw the ESP32 into the lower part with 4 × M3×5, USB port towards the opening.
3. Optional: remove the protective film from the acrylic plate and glue the plate into the pocket of the upper part, from the inside. A few dots of hot glue are enough.
4. Screw the display into the upper part with 4 × M3×8 (without the acrylic plate: M3×5).
5. Secure loose wires with a little hot glue.
6. Put both halves together and screw them from the back with 4 × M3×10.

Tighten all screws gently, they cut their thread into the plastic.

![Assembly of the version with push buttons](./print/assembly.gif)

## Usage

1. Power on the ESP32.
2. On first use only: connect to the WiFi access point of the ESP32 and enter the name and password of your WiFi on the configuration page.
3. Wait until the time is synchronized. The clock then shows the current time.
4. With push buttons: button 1 shows the next page, button 4 the previous one. Any button switches the backlight on (backlight variant B).

If the display lights up but shows no text, set the contrast with a small screwdriver through the round hole in the back of the housing.

## Customization ideas

The firmware is split into layers, so most additions touch one or two files. All paths are in `src`.

| Folder or file | Task |
| -------------- | ---- |
| `Setup.cpp` | The pages of this clock and what the buttons do |
| `pages/` | One function each, e.g. time and date. A page only writes text |
| `animation/` | Effects and their playback |
| `input/` | Short and long button presses |
| `display/` | LCD driver with line cache, backlight |
| `app/`, `system/` | Page changes and animations; WiFi and time |

- **New page:** derive from `Page`, implement `text()` and add an instance to `PAGES` in `Setup.cpp`.
- **New effect:** write a function that returns the character of one cell (`animation/Effects.cpp`) and use it in a
  `Transition`, in the configuration or in the `textChange()` of a page.
- **New button action:** add a line to `BINDINGS` in `Setup.cpp`. Buttons 2 and 3 are free. A page can also use the
  buttons itself while it is shown (`onButton()`).

- Add more pages, e.g. sensor data or a weather forecast with custom characters
- Write your own animations for text transitions
- Translate the texts (`src/pages/TextHelper.cpp`)

## Development

Contributions are welcome. See [CONTRIBUTING.md](./CONTRIBUTING.md) for details and follow the [CODE_OF_CONDUCT.md](./CODE_OF_CONDUCT.md).

The housing is designed in Autodesk Fusion. The complete design, including the storyboard of the assembly animation, is in [fusion_export.f3z](./print/fusion_export.f3z). STL files and part pictures are exported with my [AutoExporter add-in](https://github.com/Smengerl/fusion-exporter), the gallery renderings come from [render_gallery.py](./print/render_gallery.py). [CLAUDE.md](./CLAUDE.md) describes how to regenerate each file.

## Acknowledgements

- [ESPDateTime](https://github.com/mcxiaoke/ESPDateTime) by mcxiaoke
- WiFiManager by wnatth3
- LiquidCrystal_I2C by marcoschwartz

## License

This project is licensed under the [Creative Commons Attribution-ShareAlike 4.0 International License](http://creativecommons.org/licenses/by-sa/4.0/) (CC BY-SA 4.0), see [LICENSE.txt](./LICENSE.txt).

## Authors

- [Simon Gerlach](https://github.com/Smengerl)

---

If something in this README is missing or unclear, please open an issue in the repository so the instructions can be improved.
