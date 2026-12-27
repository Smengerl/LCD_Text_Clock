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

- Displays the current time and date as text like "five minutes to four"
- 16x2, 40*2 or 20x4 character LCD display support
- Customizable animations
- Supports buttons to flip between modes showing different informationwhich can be easily extended 
- Automatic backlight switching and dimming (optional feature) 
- Automatic time synchronization using NTP

The whole project rather serves as an example how text on a LCD display can be beautifully presented to users and can easily be extended/adapter to match your usecase.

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
- No rafts/brim etc. reguired for any model.

### Print time and material

**Slicer settings:** Bambu Studio, printer Bambu Lab H2D 0.4 mm nozzle, process *0.20mm Standard @BBL H2D* (2 walls, 5 top / 3 bottom layers), textured PEI plate, one part per plate. PETG, 15 % grid infill, no supports.

The STL files are already turned into print orientation: load them as they are (the picture shows each part on the bed). Times and weights are slicer estimates, not measured prints.

**With push buttons**

| Part | On the print bed | Qty | Orientation | Time each | Weight each |
| ---- | ---------------- | --- | ----------- | --------- | ----------- |
| `Upper_part.stl` | <img src="print/png/Upper_part.png" width="200"/> | 1 | as loaded | 1 h 16 min | 37 g |
| `Lower_part.stl` | <img src="print/png/Lower_part.png" width="200"/> | 1 | as loaded | 60 min | 29 g |
| `Pushbutton_base.stl` | <img src="print/png/Pushbutton_base.png" width="200"/> | 1 | as loaded | 20 min | 5.1 g |
| `Pushbutton_cover.stl` | <img src="print/png/Pushbutton_cover.png" width="200"/> | 1 | as loaded | 20 min | 3.3 g |
| **Total** | | | | **2 h 56 min** | **74 g** |

**Without push buttons**

| Part | On the print bed | Qty | Orientation | Time each | Weight each |
| ---- | ---------------- | --- | ----------- | --------- | ----------- |
| `Upper_part_nobuttons.stl` | <img src="print/png/Upper_part_nobuttons.png" width="200"/> | 1 | as loaded | 1 h 13 min | 39 g |
| `Lower_part_nobuttons.stl` | <img src="print/png/Lower_part_nobuttons.png" width="200"/> | 1 | as loaded | 56 min | 28 g |
| **Total** | | | | **2 h 9 min** | **67 g** |

### Required parts

| Name              | Spec                          | Required | Notes |
| ----------------- | ----------------------------- | -------- | ------|
| cylinder head screw | M3×5 mm, e.g. DIN EN ISO 4762 | 4        | To attach ESP to back of housing |
| cylinder head screw | M3×8 mm, e.g. DIN EN ISO 4762 | 4        | To attach display to front of housing. Without the acrylic plate: M3×5 mm |
| cylinder head screw | M3×10 mm, e.g. DIN EN ISO 4762 | 4        | To fix back and front of housing |
| acrylic plate, tinted black | 100 × 49 × 2 mm | 1        | Optional, for cleaner look. Goes in front of the display, see [Acrylic plate](#acrylic-plate) |

### Acrylic plate

<img src="./print/acrylic/acrylic_plate.png" alt="Acrylic plate, 100 x 49 x 2 mm" width="500"/>

- One piece, 100 × 49 mm, 2 mm thick, tinted black. Straight edges, no holes.
- The pocket in the housing measures 101 × 50 mm, so there is 0.5 mm clearance on each side. The visible opening is 93 × 39 mm.
- Leave the protective film on while cutting. Deburr the edges before gluing.
- Cutting templates: [DXF](./print/acrylic/acrylic_plate.dxf) and [SVG](./print/acrylic/acrylic_plate.svg) for a laser cutter or CNC (cutting line only, in mm), [PDF](./print/acrylic/acrylic_plate.pdf) for cutting by hand. Print the PDF at 100 % (actual size) and check that the outline is exactly 100 mm wide.




### Assembly

- The ESP is screwed to the back of the housing.
- The acrylic plate is placed into the pocket of the front from the inside and glued (optional). Remove the protective film first
- The LCD is then fixed to the front with 4 × M3×8. The plate keeps the display about 2 mm further back, so M3×5 would hardly grip. Without the plate use M3×5, because M3×8 can hit the bottom of the holes
- When using the pushbuttons, click the pushbutton PCB into the baseplate and snap-in the pushbutton top cover. Then slide it into the lower part of the housing  
- Finally the lower and the upper part of the housing are assembled and tightened via the screws (4 × M3×10). Tighten gently, the screws cut their thread into the plastic
- Consider using some hot glue to make sure everything stays in place



![assembly](./print/assembly.gif)






## Electronics

### Part list

| Unit price | Quantity | Partname                   | Example   | Notes |
| ---------- | -------- | -------------------------- | --------- | ----- |
| 5 USD      | 1        | ESP32 development board, 30 pins, with ESP32-WROOM-32 module | <a href="https://de.aliexpress.com/item/1005006474308440.html">AliExpress</a> | "ESP32 DevKit V1" form factor: about 52 × 28 mm, four mounting holes for M3 at about 47.5 × 23 mm, USB-C, USB chip CH340C. The 38 pin boards (ESP32-DevKitC) do not fit, they have no mounting holes |
| 5 USD      | 1        | 2004A character LCD module (20 × 4 characters, HD44780 compatible) | <a href="https://de.aliexpress.com/item/1005006656450425.html">AliExpress</a> | Board 98 × 60 mm, mounting holes for M3 at 93 × 55 mm, frame 97 × 39.5 mm. Consider "negative" LCD (colored fonts on black background), as this gives a clean look, esp. when placing under an acrylic plate |
| 1-2 USD    | 1        | PCF8574 I2C module for LCD (16 pins) | <a href="https://de.aliexpress.com/item/1005006686091415.html">AliExpress</a> | About 42 × 19 mm, soldered to the back of the LCD. The contrast is set through the round hole in the back of the housing. You might want to pick one that has a jumper to enable/disable backlight as we can "misuse" this to dim the backlight via GPIO |
| 1-2 USD    | 1 (optional) | 4 button module        | <a href="https://de.aliexpress.com/item/1005007272677522.html">AliExpress</a> | Only for the version with push buttons. The housing is made for a board of 56 × 16 mm with buttons 12.5 mm apart. Unsolder SMD LED |
| < 1 USD    | 5 (10 with buttons) | Jumper wires    |           | 4 for the I2C module, 1 for the backlight, 5 for the button module |

Total cost about 10-15 USD!



### Schematics

The drawings show the parts from the list above: the 30 pin ESP32 board, the 20 × 4 display and the 4 button module. Go by the labels on your boards, the order of the pins can differ, especially on the button module.

| ESP32 pin | Connected to |
| --------- | ------------ |
| D21 (GPIO 21) | SDA of the I2C module |
| D22 (GPIO 22) | SCL of the I2C module |
| VIN (5 V) | VCC of the I2C module |
| GND | GND of the I2C module and of the button module |
| D32 (GPIO 32) | LED anode pin of the I2C module (jumper removed), for dimming |
| VP, VN, D34, D35 (GPIO 36, 39, 34, 35) | buttons 1 to 4 (optional) |

The buttons switch to ground. GPIO 34 to 39 have no internal pull-up resistors: if a button triggers by itself, add 10 kΩ from its GPIO to 3V3.

<img src="./schematics/schematics.png" alt="schematics"/>

<img src="./schematics/breadboard.png" alt="breadboard"/>

Fritzing project: [schematics.fzz](./schematics/schematics.fzz)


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

- Simon Gerlach <https://github.com/Smenger>

---

If something in this README is missing or unclear, please open an issue in the repository so the instructions can be improved.
