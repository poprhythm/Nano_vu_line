# NanoVULine
Code written to run on the Arduino Nano or Uno to drive LED strips such as WS2812B as a stereo VU meter

## Features
- 10 VU patterns that move in time to the music.
- 7 standby patterns that move without audio input.
- Press the button to change pattern, long press to automatically cycle through patterns.
- Potentiometers for brightness and sensitivity control.
- Remembers the last pattern that you used when you power it off and returns to it on power on.
- Supports 75 LEDs per channel (150 total) on Uno and Nano. Much more on Mega etc.
- Completely open source and hackable. Create your own patterns or use it in whatever you like!

## Demo
Demo of the previous VU meter showing all the available patterns:

[![Youtube video of VU meter in action](http://img.youtube.com/vi/jhyUqx6inwI/0.jpg)](https://www.youtube.com/watch?v=jhyUqx6inwI)

Updates to this design with the addition of brightness and sensistivity controls

[![Youtube video of VU meter in action](http://img.youtube.com/vi/Nhc9MvOH0Gs/0.jpg)](https://www.youtube.com/watch?v=Nhc9MvOH0Gs)

## Setting up the circuit
If you want to make this on your own, the schematic that I have used is:

![Wiring schematic](Schematic/Schematic.png)

And a breadboard image for prototyping and testing:

![Breadboard view](Schematic/Breadboard2.png)

## Installation and code usage
1. Download this repository and unzip it somewhere.
2. Open the [Arduino IDE](https://www.arduino.cc/en/Main/Software) then open `Nano_vu_line/Nano_vu_line.ino`.
3. You will need the FastLED, JC_Button and LiquidCrystal_I2C libraries installed. In the IDE, go to `Tools` -> `Manage Libraries`. Search for each one and install the latest version.
4. On the `config.h` tab, find the line that says `# define N_PIXELS` and change the number after it to the number of LEDs you have in each string.
6. Plug in the Arduino and upload the code in the usual way, ensuring that the correct board type and com port are selected in the `Tools` menu.

## Project layout
```
Nano_vu_line/
  Nano_vu_line.ino   setup/loop, button handling, idle detection, LCD and the list of patterns
  config.h           settings: pins, number of LEDs, power limit, idle-mode tuning
  src/
    audio, beat, strip, palette, bar_draw, state   shared helpers used by the patterns
    patterns/        one file per light pattern (vu_*.cpp react to the audio level)
```
To add a pattern, put a new `.cpp` in `src/patterns/`, declare it in `patterns.h`, then add its name and a `case` in `Nano_vu_line.ino`.
Note the Arduino IDE only compiles `src/` as `.cpp` / `.h` files, so patterns there are not `.ino` tabs.

## Boards with different strip lengths
`N_PIXELS` in `config.h` defaults to 32. A board with a different strip length can be flashed without editing it, by overriding the count at build time (keep it even):
```
# 32 LEDs per strip (the default)
arduino-cli compile --upload -p /dev/ttyUSB0 -b arduino:avr:nano:cpu=atmega328 Nano_vu_line

# 40 LEDs per strip
arduino-cli compile --upload -p /dev/ttyUSB0 -b arduino:avr:nano:cpu=atmega328 --build-property "compiler.cpp.extra_flags=-DN_PIXELS=40" Nano_vu_line
```

## Extra info
- The more LEDs you have, the more power you will need to provide. Make sure your power source is able to cope.
- In `config.h`, you can `# define MAX_MILLIAMPS` to be whatever you like. If you are using this from a PC USB port, leave this at 500mA, it will protect you from drawing too much current from the USB port. If you are running this from an AC charger / powerbank and need more brightness or more LEDs, then increase this number.
- If the controller seems to go weird, I've found a quick reflash of the code usually clears it up quickly.
- This project is for entertainment purposes only and the output is not calibrated in any way.
- Code is written to run on the Nano / Uno or equivalent. Using an AVR with more SRAM will result in being able to use more LEDs.

Code is based on demos from the [FastLED](http://fastled.io/) library and code from [Cinelights](https://www.youtube.com/channel/UCOG6Bi2kvpDa1c8gHWZI5CQ) YouTube channel.
