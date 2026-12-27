# LCD Text Clock

[![3D Printing](https://img.shields.io/badge/3D_printing-STL-green)](#)
[![ESPhome](https://img.shields.io/badge/homeassistant-ESPhome-green)](#)
[![License](https://img.shields.io/badge/license-CC%20BY--SA%204.0-blue)](http://creativecommons.org/licenses/by-sa/4.0/)

A text-based clock using an LCD display with I2C interface on an ESP microcontroller with automatic NTP time sync.

## Table of Contents
- [Mechanics](#mechanics)
- [Electronics](#electronics)
- [Software](#software)
- [Usage](#usage)
- [Customization Ideas](#customization-ideas)
- [Acknowledgements](#acknowledgements)
- [Development](#development)
- [License](#license)
- [Authors](#authors)

- Displays the current time and date as text like "five minutes to four" (the firmware texts are German)
- 16x2, 40*2 or 20x4 character LCD display support
- Customizable animations
- Supports buttons to flip between modes showing different information which can be easily extended 
- Automatic backlight switching and dimming (optional feature) 
- Automatic time synchronization using NTP

The whole project rather serves as an example how text on a LCD display can be beautifully presented to users and can easily be extended/adapted to match your usecase.

| Without pushbuttons | With 4 pushbuttons |
| ---------------------------- | --------------------------------------------------------------------|
| ![example_usage_nobuttons](./print/photos/example_usage_nobuttons.jpg)  | ![example_usage](./print/photos/example_usage.jpg) |



## Mechanics

Two different types of housings for 20*4 LCD displays are provided.
Using the acrylic plate on top of the LCD is optional but gives a cleaner look (not used in the example photos)

Very simple housing that consist of a front and a back piece (Shown is the version with the pushbuttons)

| Front                                                | Back                                                 | Isometric |
| ---------------------------------------------------- | ---------------------------------------------------- | --------- |
| <img src="./print/rendering/front.png" alt="front"/> | <img src="./print/rendering/back.png" alt="back"/>   | <img src="./print/rendering/iso.png" alt="iso"/> |
| <img src="./print/photos/front.jpg" alt="front"/>    | <img src="./print/photos/back.jpg" alt="back"/>      | <img src="./print/photos/iso.jpg" alt="iso"/> |


### 3D-Printed Parts

1. Without pushbuttons:

| Filename                           | Thumbnail                                                                            | Required | Notes |
| ---------------------------------- | -------------------------------------------------------------------------------------| -------- | ------|
| `./print/stl/Lower_part_nobuttons.stl` | <img src="./print/png/Lower_part_nobuttons.png" alt="Lower part" width="300"/> | 1        |       |
| `./print/stl/Upper_part_nobuttons.stl` | <img src="./print/png/Upper_part_nobuttons.png" alt="Upper part" width="300"/> | 1        |       |


2. With 4 pushbuttons:


| Filename                       | Thumbnail                                                                              | Required | Notes |
| ------------------------------ | ---------------------------------------------------------------------------------------| -------- | ------|
| `./print/stl/Lower_part.stl`       | <img src="./print/png/Lower_part.png" alt="Lower part" width="300"/>             | 1        |       |
| `./print/stl/Upper_part.stl`       | <img src="./print/png/Upper_part.png" alt="Upper part" width="300"/>             | 1        |       |
| `./print/stl/Pushbutton_base.stl`  | <img src="./print/png/Pushbutton_base.png" alt="Pushbutton_base" width="300"/>   | 1        |       |
| `./print/stl/Pushbutton_cover.stl` | <img src="./print/png/Pushbutton_cover.png" alt="Pushbutton_cover" width="300"/> | 1        |       |


Printer settings:
- All printed parts designed for PETG. 
- Best experience on my printer was to print the front upside down (the actual front of the case facing the print bed) as this does not require any supports. For a cleaner look you can consider to print it reversed with ironing enabled but note that this requires a lot of support material. 
- Using fuzzy skin for all outside walls creates a nice look
- Use ironing to get a nice clean look on top of the pushbutton baseplate and cover
- No rafts/brim etc. required for any model.

### Print time and material

**Slicer settings:** Bambu Studio, printer Bambu Lab H2D 0.4 mm nozzle, process *0.20mm Standard @BBL H2D* (2 walls, 5 top / 3 bottom layers), textured PEI plate, one part per plate. PETG, 15 % grid infill, no supports.

The STL files are already turned into print orientation: load them as they are (the picture shows each part on the bed). Times and weights are slicer estimates, not measured prints.

**With push buttons**

| Part | On the print bed | Qty | Orientation | Time each | Weight each |
| ---- | ---------------- | --- | ----------- | --------- | ----------- |
| `Upper_part.stl` | <img src="print/png/Upper_part.png" width="200"/> | 1 | as loaded | 1 h 17 min | 37 g |
| `Lower_part.stl` | <img src="print/png/Lower_part.png" width="200"/> | 1 | as loaded | 59 min | 28 g |
| `Pushbutton_base.stl` | <img src="print/png/Pushbutton_base.png" width="200"/> | 1 | as loaded | 20 min | 5.1 g |
| `Pushbutton_cover.stl` | <img src="print/png/Pushbutton_cover.png" width="200"/> | 1 | as loaded | 20 min | 3.3 g |
| **Total** | | | | **2 h 57 min** | **74 g** |

**Without push buttons**

| Part | On the print bed | Qty | Orientation | Time each | Weight each |
| ---- | ---------------- | --- | ----------- | --------- | ----------- |
| `Upper_part_nobuttons.stl` | <img src="print/png/Upper_part_nobuttons.png" width="200"/> | 1 | as loaded | 1 h 14 min | 39 g |
| `Lower_part_nobuttons.stl` | <img src="print/png/Lower_part_nobuttons.png" width="200"/> | 1 | as loaded | 56 min | 28 g |
| **Total** | | | | **2 h 10 min** | **67 g** |

### Required parts

| Name              | Spec                          | Required | Notes |
| ----------------- | ----------------------------- | -------- | ------|
| cylinder head screw | M3×5 mm, e.g. DIN EN ISO 4762 | 4        | To attach ESP to back of housing |
| cylinder head screw | M3×5 mm, e.g. DIN EN ISO 4762 | 4        | To attach display to the front of the housing |
| cylinder head screw | M3×10 mm | 4        | To fix back and front of housing |
| semi-transparent acrylic board | max 2mm, 95-100mm * 40-50mm | 1        | Optional, for cleaner look |




The screws cut their own thread into the plastic; there are no countersinks.

**Check your boards before printing** (dimensions in the model):

| Board | Size | Mounting holes (centre to centre) |
| ----- | ---- | --------------------------------- |
| ESP32 dev module | 53 × 29 mm | 47.5 × 23 mm, 3 mm |
| 2004 LCD module | 98 × 60 mm | 94 × 55 mm |

ESP32 boards differ in size and hole spacing.

### Assembly

Wire and flash the electronics first (see [Electronics](#electronics) and [Software](#software)) and test them on the table.

1. Screw the ESP32 into the back (lower part) with 4 × M3×5, USB port towards the opening.
2. Optional: glue the acrylic plate into the front.
3. Screw the LCD into the front (upper part) with 4 × M3×5.
4. Only with push buttons: click the button PCB into `Pushbutton_base`, snap `Pushbutton_cover` on top and slide the unit into the lower part.
5. Close the housing and tighten it from the back with 4 × M3×10. Tighten gently, the threads are cut into plastic.
6. Secure loose wires with a little hot glue.



![assembly](./print/assembly.gif)






## Electronics

### Part list

| Unit price | Quantity | Partname                   | Example   | Notes |
| ---------- | -------- | -------------------------- | --------- | ----- |
| 5 USD      | 1        | ESP32 Dev module           | <a href="https://de.aliexpress.com/item/1005006474308440.html">AliExpress</a> | USB-C Version |
| 5 USD      | 1        | 2004 HD44780 character LCD module | <a href="https://de.aliexpress.com/item/1005006656450425.html">AliExpress</a> | Consider "negative" LCD (colored fonts on black background), as this gives a clean look, esp. when placing under an acrylic plate |
| 1-2 USD    | 1        | PCF8574 I2C module for LCD | <a href="https://de.aliexpress.com/item/1005006686091415.html">AliExpress</a> | You might want to pick one that has a jumper to enable/disable backlight as we can "misuse" this to dim the backlight via GPIO |
| 1-2 USD    | Optional | 4 button module            | <a href="https://de.aliexpress.com/item/1005007272677522.html">AliExpress</a> | Optional | Unsolder SMD LED |

Total cost about 10-15 USD!



### Schematics

<img src="./schematics/schematics.png" alt="schematics"/>

<img src="./schematics/breadboard.png" alt="schematics"/>

> [!WARNING]
> Both drawings run the ground wire to the pin labelled **CMD**. CMD belongs to the flash memory of the ESP32: connect ground to a **GND** pin instead.

### Wiring

As configured in `src/lcd_text_clock_config.hpp`:

| ESP32 | Connects to |
| ----- | ----------- |
| GPIO 21 | SDA of the I2C module |
| GPIO 22 | SCL of the I2C module |
| 5V | VCC of the I2C module |
| GND | GND of the I2C module and of the buttons |
| GPIO 32 | LED anode pin of the I2C module (jumper removed), for dimming |
| GPIO 36 (VP), 39 (VN), 34, 35 | buttons 1 to 4 (optional) |

The I2C address is `0x27`. Time zone, NTP server and features such as buttons or backlight dimming are set in the same file.


## Software

### Prerequisites

- PlatformIO
- LiquidCrystal_I2C (via PIO)
- ESPDateTime (via PIO)
- WiFiManager (via PIO)


### Installation

1. Clone the repository:
   ```sh
   git clone https://github.com/smengerl/LCD_Text_Clock.git
   ```
2. Open the project in PlatformIO.
3. Wait for PIO to configure and download the required libraries
4. Compile and upload the project to your ESP32 microcontroller.


## Usage
- Power on the ESP32.
- On first usage only: Configure the ESP to your local WiFi. For this, connect to the ESP's access point and use the default configuration page to enter your WLAN SSID and password 
- Wait for NTP sync
- The current time will be displayed on the LCD display.
- Use the (optional) buttons to flip through the pages and watch the animation


## Customization ideas

- Modify the text and backlight settings in the code to customize the display.
- Adjust the NTP server and time zone settings as needed.
- Add more pages, e.g. showing sensor data
- Get weather forecast via internet and display it on the screen with custom characters
- Write your own animations for text transitions


## Acknowledgements
- ESPDateTime library by mcxiaoke
- WiFiManager by wnatth3
- LiquidCrystal_I2C by marcoschwartz




## Development

Contributions are welcome.  
See `CONTRIBUTING.md` for details and follow the `CODE_OF_CONDUCT.md` when contributing.

All .stl, .png, and assembly pictures are automatically exported via my Fusion add-in, see [here](https://github.com/smengerl/fusion-exporter)

## License

This project is licensed under the Creative Commons Attribution-ShareAlike 4.0 International License (CC BY-SA 4.0) — see `LICENSE.txt` for details or visit http://creativecommons.org/licenses/by-sa/4.0/

## Authors

- Simon Gerlach <https://github.com/Smengerl>

---

If something in this README is missing or unclear, please open an issue in the repository so the instructions can be improved.
