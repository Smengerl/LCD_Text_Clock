#!/usr/bin/env python3
"""Writes schematic.svg next to this file. Change the wiring here, then run: python3 schematics/schematic.py"""
from pathlib import Path
from xml.sax.saxutils import escape

W, H = 1400, 1010
RED, BLACK, BLUE, GREEN, ORANGE, YELLOW = '#c62828', '#222', '#1565c0', '#2e7d32', '#e8710a', '#b08900'
out = []


def add(tag, _text=None, **attrs):
    a = ' '.join(f'{k.rstrip("_").replace("_", "-")}="{v}"' for k, v in attrs.items())
    out.append(f'<{tag} {a}/>' if _text is None else f'<{tag} {a}>{escape(_text)}</{tag}>')


def text(x, y, s, size=14, anchor='start', fill=BLACK, weight='normal'):
    add('text', s, x=x, y=y, font_size=size, text_anchor=anchor, fill=fill, font_weight=weight)


def box(x, y, w, h, fill='none', stroke=BLACK, width=2, dash=None):
    extra = {'stroke_dasharray': dash} if dash else {}
    add('rect', x=x, y=y, width=w, height=h, rx=4, fill=fill, stroke=stroke, stroke_width=width, **extra)


def wire(points, color=BLACK, width=2.5, dash=None):
    extra = {'stroke_dasharray': dash} if dash else {}
    add('polyline', points=' '.join(f'{x},{y}' for x, y in points), fill='none', stroke=color,
        stroke_width=width, **extra)


def dot(x, y, color=BLACK):
    add('circle', cx=x, cy=y, r=4, fill=color)


def pad(x, y):
    add('circle', cx=x, cy=y, r=5, fill='#fff', stroke='#a07800', stroke_width=2.5)


def resistor(x, y, vertical=True):
    if vertical:
        add('rect', x=x - 7, y=y, width=14, height=36, fill='#fff', stroke=BLACK, stroke_width=1.8)


# ---------------------------------------------------------------- ESP32 DevKit V1, 30 pins
ESP_X, ESP_W = 560, 200
LEFT = ['EN', 'VP', 'VN', 'D34', 'D35', 'D32', 'D33', 'D25', 'D26', 'D27', 'D14', 'D12', 'D13', 'GND', 'VIN']
RIGHT = ['D23', 'D22', 'TX0', 'RX0', 'D21', 'D19', 'D18', 'D5', 'TX2', 'RX2', 'D4', 'D2', 'D15', 'GND', '3V3']
TOP, STEP = 190, 30
box(ESP_X, TOP - 40, ESP_W, 15 * STEP + 50, fill='#f4f4f4')
text(ESP_X + ESP_W / 2, TOP - 15, 'ESP32 DevKit V1, 30 pins', 14, 'middle', weight='bold')
left, right = {}, {}
for i, (l, r) in enumerate(zip(LEFT, RIGHT)):
    y = TOP + 10 + i * STEP
    left.setdefault(l, (ESP_X, y))
    right.setdefault(r, (ESP_X + ESP_W, y))
    pad(ESP_X, y)
    pad(ESP_X + ESP_W, y)
    text(ESP_X + 12, y + 5, l, 13)
    text(ESP_X + ESP_W - 12, y + 5, r, 13, 'end')

# ---------------------------------------------------------------- button module, 56 x 16 mm
BX, BY, BW, BH = 40, 90, 320, 600
box(BX, BY, BW, BH, fill='#f3eafa', stroke='#5e2d79', width=3)
text(BX + BW / 2, BY - 14, '4 button module (inside of the board)', 16, 'middle', weight='bold')
for x, y in ((BX + 22, BY + 22), (BX + BW - 22, BY + 22), (BX + 22, BY + BH - 22), (BX + BW - 22, BY + BH - 22)):
    add('circle', cx=x, cy=y, r=11, fill='#fff', stroke='#5e2d79', stroke_width=3)

PIN_X = BX + BW
pins = {'1': left['VP'][1], '2': left['VN'][1], '3': left['D34'][1], '4': left['D35'][1], 'G': 500, 'V': 550}
for name, y in pins.items():
    pad(PIN_X, y)
    text(PIN_X - 12, y + 5, name, 14, 'end', weight='bold')

V_X, G_X = BX + 52, BX + 100  # supply and ground rail inside the board
# V rail feeds one pull-up per button
wire([(PIN_X, pins['V']), (V_X, pins['V']), (V_X, 140)], RED)
for n, x in zip('1234', (BX + 232, BX + 204, BX + 176, BX + 148)):
    y = pins[n]
    wire([(V_X, 140), (x, 140), (x, 148)], RED)
    resistor(x, 148)
    text(x + 10, 164, f'R{n}', 11)
    wire([(x, 184), (x, y)], GREEN)
    wire([(x, y), (PIN_X, y)], GREEN)
    dot(x, y, GREEN)

# switches between the outputs and ground
wire([(PIN_X, pins['G']), (G_X, pins['G'])])
for i, n in enumerate('1234'):
    x = BX + 232 - 28 * i
    sy = 340 + 40 * i
    wire([(x, pins[n]), (x, sy)], GREEN)
    add('circle', cx=x, cy=sy, r=3.5, fill=BLACK)
    add('circle', cx=x - 20, cy=sy, r=3.5, fill=BLACK)  # closer than the next line (28)
    wire([(x - 20, sy), (x - 4, sy - 11)])
    wire([(x - 20, sy), (G_X, sy)])
    dot(G_X, sy)
    text(x - 14, sy - 14, f'S{n}', 12, 'middle')
wire([(G_X, 340), (G_X, pins['G'])])

# power LED with its series resistor, to be removed
box(BX + 26, 585, 270, 72, stroke='#777', width=1.5, dash='6 4')
wire([(V_X, pins['V']), (V_X, 600), (V_X + 22, 600)], RED, dash='6 4')
add('rect', x=V_X + 22, y=593, width=36, height=14, fill='#fff', stroke=BLACK, stroke_width=1.8)
wire([(V_X + 58, 600), (V_X + 86, 600)], dash='6 4')
add('path', d=f'M{V_X + 86},589 L{V_X + 106},600 L{V_X + 86},611 Z', fill='#fff', stroke=BLACK, stroke_width=1.8)
wire([(V_X + 106, 589), (V_X + 106, 611)])
wire([(V_X + 106, 600), (V_X + 150, 600), (V_X + 150, 570), (G_X, 570), (G_X, pins['G'])], dash='6 4')
text(BX + 38, 630, 'Power LED with resistor:', 12)
text(BX + 38, 648, 'unsolder the LED (no light inside)', 12)

# ---------------------------------------------------------------- button module to ESP32
for n, esp in zip('1234', ('VP', 'VN', 'D34', 'D35')):
    wire([(PIN_X, pins[n]), left[esp]], GREEN)
gx, gy = left['GND']
wire([(PIN_X, pins['G']), (470, pins['G']), (470, gy), (gx, gy)])
vx, vy = right['3V3']
wire([(PIN_X, pins['V']), (440, pins['V']), (440, 690), (800, 690), (800, vy), (vx, vy)], ORANGE)
text(450, 683, 'V to 3V3, not 5 V', 13, fill=ORANGE, weight='bold')

# ---------------------------------------------------------------- I2C module and display
MX, MW = 940, 190
box(MX, 190, MW, 340, fill='#e8eefc', stroke='#1a237e')
text(MX + MW / 2, 215, 'I2C module (PCF8574)', 14, 'middle', weight='bold')
mpins = {'GND': 250, 'VCC': 290, 'SDA': 330, 'SCL': 370}
for name, y in mpins.items():
    pad(MX, y)
    text(MX + 12, y + 5, name, 13)
LED_UP, LED_LOW = 440, 476
pad(MX, LED_UP)
pad(MX, LED_LOW)
text(MX + 12, LED_UP + 5, 'LED, upper pin', 12)
text(MX + 12, LED_LOW + 5, 'LED, lower pin', 12)
text(MX + 12, 506, 'jumper: see A / B', 12, fill=BLUE)

gx, gy = right['GND']
wire([(gx, gy), (820, gy), (820, mpins['GND']), (MX, mpins['GND'])])
vx, vy = left['VIN']
wire([(vx, vy), (520, vy), (520, 720), (850, 720), (850, mpins['VCC']), (MX, mpins['VCC'])], RED)
text(528, 737, 'VIN (5 V) to VCC', 13, fill=RED)
for esp, name, x in (('D21', 'SDA', 870), ('D22', 'SCL', 890)):
    ex, ey = right[esp]
    wire([(ex, ey), (x, ey), (x, mpins[name]), (MX, mpins[name])], BLUE)
ex, ey = left['D32']
wire([(ex, ey), (500, ey), (500, 755), (910, 755), (910, LED_UP), (MX, LED_UP)], YELLOW, dash='9 5')
text(528, 772, 'D32 to LED, upper pin: variant B only', 13, fill=YELLOW, weight='bold')

LX = 1190
box(LX, 190, 170, 340, fill='#e9f5e9', stroke='#1b5e20')
text(LX + 85, 340, 'LCD 2004A', 16, 'middle', weight='bold')
text(LX + 85, 362, '20 x 4 characters', 13, 'middle')
for i in range(16):
    y = 232 + i * 18
    wire([(MX + MW, y), (LX, y)], '#777', 1.2)
    text(LX + 8, y + 4, str(i + 1), 10)
text((MX + MW + LX) / 2, 546, 'soldered, 16 pins', 12, 'middle')


# ---------------------------------------------------------------- the two backlight variants
def variant(x, title, lines, jumper):
    y = 800
    box(x, y, 650, 180, stroke='#777', width=1.5)
    text(x + 16, y + 28, title, 16, weight='bold')
    px = x + 70
    pad(px, y + 70)
    pad(px, y + 106)
    text(px - 14, y + 75, 'up', 11, 'end')
    text(px - 14, y + 111, 'low', 11, 'end')
    if jumper:
        box(px - 10, y + 60, 20, 56, fill='#333')
        text(px, y + 138, 'jumper on', 12, 'middle')
    else:
        wire([(px, y + 70), (px + 48, y + 70)], YELLOW, 3)
        text(px + 52, y + 74, 'D32', 12, fill=YELLOW, weight='bold')
        text(px, y + 138, 'jumper off', 12, 'middle')
    for i, s in enumerate(lines):
        text(x + 180, y + 62 + i * 24, s, 14)


variant(40, 'A: backlight through the I2C module', (
    'The transistor of the module switches the LED, powered from 5 V.',
    'No current from a GPIO. On or off only, no dimming.',
    'Leave D32 open. In the firmware remove HAS_BACKLIGHT:',
    'the backlight then stays on.'), True)
variant(710, 'B: backlight directly from GPIO 32', (
    'D32 feeds the LED anode (upper pin), dimming with PWM.',
    'With push buttons: switches off after 10 s, fades in and out.',
    'The GPIO carries the LED current. The firmware lowers the',
    'drive strength, but that is no guaranteed current limit.'), False)

svg = (f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" '
       f'font-family="Helvetica, Arial, sans-serif">\n<rect width="{W}" height="{H}" fill="#fff"/>\n'
       + '\n'.join(out) + '\n</svg>\n')
(Path(__file__).parent / 'schematic.svg').write_text(svg, encoding='utf-8')
