// Helpers for drawing on the LED strips
#pragma once

#include <FastLED.h>
#include "state.h"

void copyLeftToRight();

// After drawing the left strip: if not STEREO, show the same on the right
inline void mirrorIfMono() {
  if (!STEREO) copyLeftToRight();
}

// Light pixel i mirrored out from the middle of the strip (for the "centered" patterns)
inline void setMirrored(CRGB* leds, uint8_t i, CRGB color) {
  leds[N_PIXELS_HALF - i - 1] = color;
  leds[N_PIXELS_HALF + i] = color;
}

// Add a colour to the pixels either side of pos on a strip (clipped at the ends)
void addGlow(CRGB* leds, uint8_t pos, CRGB color);

// Wrap a pixel index that may be just off either end of the strip
int wrap(int pixel);
