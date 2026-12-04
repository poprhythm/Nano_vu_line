// Settings you may want to change: pins, strip size, power limit and behaviour tuning.
#pragma once

# define LEFT_OUT_PIN 6             // Left channel data out pin to LEDs [6]
# define RIGHT_OUT_PIN 7            // Right channel data out pin to LEDs [7]
# define LEFT_IN_PIN A0             // Left aux in signal [A0]
# define RIGHT_IN_PIN A7            // Right aux in signal [A7]
# define BTN_PIN 3                  // Push button on this pin [4]
# define DEBOUNCE_MS 20             // Number of ms to debounce the button [20]
# define LONG_PRESS 500             // Number of ms to hold the button to count as long press [500]
# define AUTO_PRESS 2000            // Number of ms to hold the button to toggle auto-cycle mode [2000]
// Number of pixels in each string. Keep it even so the centered patterns stay symmetric.
// A board with a different strip length can override it at build time, e.g.
//   arduino-cli compile --build-property "compiler.cpp.extra_flags=-DN_PIXELS=40" ...
#ifndef N_PIXELS
# define N_PIXELS 32
#endif
# define MAX_MILLIAMPS 2000         // Maximum current to draw [500]
# define COLOR_ORDER GRB            // Colour order of LED strip [GRB]
# define LED_TYPE WS2812B           // LED string type [WS2812B]
# define DC_OFFSET 0                // DC offset in aux signal [0]
# define NOISE 0                    // Noise/hum/interference in aux signal [0]
# define SAMPLES 64                 // Length of buffer for dynamic level adjustment [64]
# define TOP (N_PIXELS + 2)         // Allow dot to go slightly off scale [(N_PIXELS + 2)]
# define PEAK_FALL 5                // Rate of peak falling dot [20]
# define N_PIXELS_HALF (N_PIXELS / 2)
# define IDLE_THRESHOLD 30          // Signal swing (ADC counts) above which we count it as sound; silence reads ~9-13, music 100+ [30]
# define IDLE_TIMEOUT 15            // Seconds of silence before the VU patterns switch to the idle pattern [15]
# define IDLE_BRIGHTNESS 40         // Peak brightness (0-255) of the idle pattern [40]
# define IDLE_MIN_BRIGHTNESS 14     // Brightness (0-255) the idle pattern dips to between pulses [14]
# define IDLE_SWEEP_PERCENT 50      // Speed of the idle dot's sweep as a percentage of the normal sinelon [50]
# define IDLE_PULSE_BPM 8           // Pulses per minute of the idle pattern's brightness [8]
# define PATTERN_TIME 10            // Seconds to show eaach pattern on auto [10]
# define STEREO true                // If true, L&R channels are independent. If false, both L&R outputs display same data from L audio channel [true]
# define N_CHANNELS (STEREO ? 2 : 1) // Number of channels with their own audio input
