# NanoVULine
A stereo, music-reactive LED VU meter. An Arduino Nano drives two WS2812B LED strips, one per audio channel, with a 16×2 LCD and a single button to control it.

This is a fork of [s-marley/Nano_vu_line](https://github.com/s-marley/Nano_vu_line), extended with an LCD, beat detection, stereo beat effects, new patterns and an idle mode.

## Features
- **20 light patterns.** 13 VU patterns follow the music level, and 7 more patterns react to the beat.
- **Stereo.** The left and right strips follow their own audio channel, beats included.
- **Beat detection.** Patterns flare, bounce, ripple or swell on each beat.
- **LCD.** Shows the current pattern, the sensitivity level, and `@` when auto-cycle is on.
- **Idle mode.** After 15 seconds of silence, the VU patterns fade to a dim, slowly pulsing sweep, and they wake up when the music returns.
- **Auto-cycle.** Steps to the next pattern every 10 seconds.
- **Remembers your settings.** The pattern, sensitivity and auto-cycle survive a power cycle.
- **Any strip length.** 32 LEDs per strip by default; other lengths are a build option (see below).

## Controls
| Button | Action |
|---|---|
| Short press | Next pattern (also turns auto-cycle off) |
| Hold about ½ s, then release | Next sensitivity level (3 levels) |
| Hold 2 s | Turn auto-cycle on or off |

## Patterns
| Pattern | What it does |
|---|---|
| VU: Rainbow | Level bar from the bottom, green through purple, with a falling peak dot |
| VU: Rainbow Mid | The same, growing out from the middle |
| VU: Two Tone | Blue level bar with a purple top third |
| VU: Two Tone Mid | The same, growing out from the middle |
| VU: Hue Cycle | Rainbow level bar whose colours drift over time |
| VU: Ripple Lt | Ripples on peaks over a coloured background (mono) |
| VU: Shatter | Three scrolling-colour bars that split and slide with the level (mono) |
| VU: Ocean Waves | Colour waves pushed out from the centre by the level (mono) |
| VU: Blend | Palette colours scroll along the strip with the level |
| VU: Ripple | Ripples on peaks over black (mono) |
| VU: Gravimeter | Dim blue-to-red bar with a white dot that falls under gravity and bounces |
| VU: Beat Pulse | A ring of colour bursts out from the middle on each beat |
| VU: Confetti | Sparkles that fade out, more of them the louder it gets |
| Sinelon | A sweeping dot that flares and changes colour on the beat |
| Bounce | Three balls bouncing under gravity, kicked up by each beat |
| Juggle | Coloured dots weaving in and out, flaring on the beat |
| Rainbow Fast | A fast-cycling rainbow that brightens with the music |
| Ripple | Ripples across the strip; each beat starts a new one |
| Rainbow | A slow-cycling rainbow that brightens with the music |
| Pacifica | Gentle ocean waves that swell on each beat |

The patterns marked "mono" follow the left channel on both strips.

## Hardware
![Finished controller](hardware/images/build-controller.jpg)

The [`hardware/`](hardware/) folder has everything needed to build one. Its files are licensed [CC BY 4.0](hardware/LICENSE).
- **A PCB**, 30 × 70 mm. It comes with KiCad sources, Gerbers ready to order and a parts list.
- **A 3D-printed controller case** for the PCB, LCD, button and jacks.
- **3D-printed LED housings,** one per channel. Each holds a 32-LED strip behind diffusers.

You'll need:
- Arduino Nano (ATmega328P). CH340 clones work too.
- Two 32-LED WS2812B strips
- A 16×2 character LCD with an I2C backpack (PCF8574, address `0x27`)
- A push button, a 3.5 mm stereo jack and the PCB parts (see [hardware/README.md](hardware/README.md))
- A 5 V supply big enough for the LEDs. The code limits the draw to 2 A; change `MAX_MILLIAMPS` in `config.h` if needed.

### Wiring
| Connection | Nano pin |
|---|---|
| Left strip data | D6 (see the note below) |
| Right strip data | D7 |
| Left audio in | A0 |
| Right audio in | A7 |
| Button (other side to GND) | D3 |
| LCD SDA / SCL | A4 / A5 |

The pins are set in `Nano_vu_line/config.h`. The PCB labels D7 as left and D6 as right, the reverse of the firmware; this hasn't been checked on a finished build. If each strip follows the opposite channel, swap `LEFT_OUT_PIN` and `RIGHT_OUT_PIN`.

![Schematic](hardware/pcb/schematic.png)

The original project's schematic is in [`Schematic/`](Schematic/). It uses different pins and component values, and has potentiometers instead of the LCD.

## Building and flashing
1. Install the **FastLED**, **JC_Button** and **LiquidCrystal_I2C** libraries (Arduino IDE: `Tools` → `Manage Libraries`).
2. Open `Nano_vu_line/Nano_vu_line.ino` in the Arduino IDE, choose the **Arduino Nano** board with the **ATmega328P** processor, and upload. If the upload fails with "not in sync", try the **ATmega328P (Old Bootloader)** processor instead.

With [arduino-cli](https://arduino.github.io/arduino-cli/):
```
# 32 LEDs per strip (the default)
arduino-cli compile --upload -p /dev/ttyUSB0 -b arduino:avr:nano:cpu=atmega328 Nano_vu_line

# 40 LEDs per strip
arduino-cli compile --upload -p /dev/ttyUSB0 -b arduino:avr:nano:cpu=atmega328 --build-property "compiler.cpp.extra_flags=-DN_PIXELS=40" Nano_vu_line
```
`N_PIXELS` in `config.h` sets the default strip length. Keep it even so the centered patterns stay symmetric.

## Project layout
```
Nano_vu_line/
  Nano_vu_line.ino   setup/loop, button handling, idle detection, LCD and the list of patterns
  config.h           settings: pins, number of LEDs, power limit, idle-mode tuning
  src/
    audio, beat, strip, palette, state, timing   shared helpers used by the patterns
    patterns/        one file per light pattern (vu_*.cpp react to the audio level)
hardware/
  pcb/               KiCad project, Gerbers and schematic
  3d/                STLs for the controller case and LED housings
  images/            drawings and build photos
```
To add a pattern, put a new `.cpp` in `src/patterns/`, declare it in `patterns.h`, then add its name and a `case` in `Nano_vu_line.ino`.
The Arduino IDE only compiles files under `src/` as `.cpp` / `.h`, so the patterns there don't show up as `.ino` tabs.

## Extra info
- The more LEDs you have, the more power you need. Make sure your supply can cope, and keep `MAX_MILLIAMPS` within what it can deliver (500 mA if you power it from a computer's USB port).
- This project is for entertainment only; the output is not calibrated in any way.

## Credits
- PCB, controller case and LED housings by [poprhythm](https://github.com/poprhythm).
- Original project, circuit and demos by [s-marley](https://github.com/s-marley/Nano_vu_line). Demo videos of the original: [patterns](https://www.youtube.com/watch?v=jhyUqx6inwI), [brightness and sensitivity controls](https://www.youtube.com/watch?v=Nhc9MvOH0Gs).
- Patterns based on demos from the [FastLED](http://fastled.io/) library (including Pacifica, by Mark Kriegsman and Mary Corey March) and code from the [Cinelights](https://www.youtube.com/channel/UCOG6Bi2kvpDa1c8gHWZI5CQ) YouTube channel.
