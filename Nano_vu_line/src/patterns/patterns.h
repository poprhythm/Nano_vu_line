// The light patterns ("presets"). Each draws one frame; runPattern() in the main sketch picks one.
#pragma once

#include <Arduino.h>

// Level bar: one configurable pattern (vu_bar.cpp) behind Rainbow, Two Tone, Hue Cycle and Gravimeter
enum BarColors : uint8_t {
  BAR_RAINBOW,                          // Green through purple
  BAR_TWO_TONE,                         // Blue with a purple top third
  BAR_HUE_CYCLE,                        // Rainbow whose hue drifts over time
  BAR_BLUE_RED                          // Dim blue to red with a white peak dot
};
enum PeakStyle : uint8_t {
  PEAK_FALLS,                           // Peak dot hangs, then falls at a steady rate
  PEAK_GRAVITY                          // Peak dot falls under gravity and bounces
};
struct BarStyle {
  BarColors colors;
  bool centered;                        // Grow from the middle instead of the bottom
  PeakStyle peak;
  // A constructor, not an aggregate: the compiler would otherwise keep each style as a constant in RAM
  BarStyle(BarColors c, bool mid, PeakStyle p) : colors(c), centered(mid), peak(p) {}
};
void vuBar(uint8_t channel, BarStyle style);

// Other audio-reactive VU patterns
void vuRipple(bool showBackground);
void vuShatter();
void vuOceanWaves();
void vuPaletteBlend();
void vuBeatPulse();
void vuConfetti();

// Other patterns (most react to beats too)
void sinelon(uint8_t brightness = 255, bool reactToBeats = false, uint8_t speedPercent = 100);
void bounce();
void juggle();
void rainbow(uint8_t rate);
void ripple(bool showBackground);
void pacifica();
