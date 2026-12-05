# Hardware
The PCB, the 3D-printed controller case and the 3D-printed LED housings for the VU meter. Everything in this folder is licensed [CC BY 4.0](LICENSE).

![Finished controller](images/build-controller.jpg)

## PCB (`pcb/`)
A 30 × 70 mm two-layer through-hole board that the Arduino Nano plugs into.

- `VU Meter PCB.kicad_pro` / `.kicad_sch` / `.kicad_pcb`: the KiCad 7 project. It uses only KiCad's standard libraries.
- `gerbers/vu-meter-pcb-gerbers-v2.zip`: upload this to any PCB maker to order boards.
- `schematic.png`: the circuit.

![Schematic](pcb/schematic.png)

### Parts
| Ref | Part | Notes |
|---|---|---|
| NANO1 | Arduino Nano | Sits on two 15-pin female headers |
| AUD1 | 3.5 mm stereo jack (CUI SJ1-3523N) | Line-level audio in |
| C1 | 1000 µF 16 V electrolytic, 6.3 mm | Shared smoothing for the LED supply |
| C2, C3 | 10 µF electrolytic, 4 mm | Audio coupling |
| R1, R2 | 75 Ω | LED data lines |
| R3 | 10 kΩ | In series with the button |
| R4–R7 | 10 kΩ | Bias both audio inputs to half of AREF |
| NPXL1 | JST-XH 4-pin | 5V, GND, left data (D7), right data (D6) |
| LCD1 | JST-XH 4-pin | 5V, GND, SCL, SDA |
| BTN1 | JST-XH 2-pin | Push button |
| POW1 | JST-XH 2-pin | 5 V in |

You'll also need the mating JST-XH housings and crimps, a 1602 LCD with an I2C (PCF8574) backpack, a tactile push button, a DC barrel jack and a 5 V supply.

![Parts and bare PCB](images/build-parts.jpg)

### Things to know
- **LCD cable:** the LCD header is ordered 5V, GND, SCL, SDA. Most I2C backpacks are ordered GND, VCC, SDA, SCL, so cross the wires to match.
- **Left and right strips:** the board labels D7 as left and D6 as right, while the firmware drives the left channel on D6. This hasn't been checked on a finished build. If each strip follows the opposite channel, swap `LEFT_OUT_PIN` and `RIGHT_OUT_PIN` in `Nano_vu_line/config.h`.
- **Power (known issue):** the 5 V input goes to the Nano's VIN pin, which passes through its regulator, so the Nano runs at about 3.9 V. It works, but a future revision should feed the Nano's 5V pin instead.

## Controller case (`3d/controller-case/`)
A 92 × 45 × 56 mm box for the PCB, the 1602 LCD, the button, the stereo jack and a threaded DC barrel jack. It's held together with M2 and M3 hex socket bolts.

| File | Part |
|---|---|
| `case.stl` | Main body |
| `front-panel.stl` | Front panel with the LCD window |
| `back-panel.stl`, `back-panel-pcb.stl` | Two versions of the back panel: print the one that fits your build |
| `button-bracket.stl` | Holds the push button |
| `button-cover-6mm.stl` | Cap for a 6 mm tactile button |
| `usb-hole-cover.stl` | Covers the opening for the Nano's USB port |

![Controller case](images/controller-case-drawing.png)
![Button mount](images/button-mount.png)

## LED housing (`3d/led-housing/`)
One housing per channel. Each is three sections joined end to end, 526 mm overall, with 32 cells on a 16 mm pitch for a 32-LED WS2812B strip.

| File | Part |
|---|---|
| `housing-top-left/center/right.stl` | Louvred top that separates the LEDs (labelled "Diffuser" on the drawing) |
| `base-left/center/right-8.6mm.stl` | Base, the height shown on the drawing |
| `base-left/center/right-7.2mm.stl` | Alternative, lower base |
| `diffuser-insert-left/center/right.stl` | Flat strips that fill the opening in the top |
| `cover-plate.stl` | Flat slide-in plate, 43 × 15.5 mm |

![LED housing](images/led-housing-drawing.png)

## Printing
Everything was printed in white PLA, body and diffusers alike, without supports.
