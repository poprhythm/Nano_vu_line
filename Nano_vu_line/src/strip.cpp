#include "strip.h"

void copyLeftToRight() {
  for (uint8_t i = 0; i < N_PIXELS; i++) {
    ledsRight[i] = ledsLeft[i];
  }
}

void addGlow(CRGB* leds, uint8_t pos, CRGB color) {
  if (pos > 0) leds[pos - 1] += color;
  if (pos < N_PIXELS - 1) leds[pos + 1] += color;
}

int wrap(int pixel) {
  if (pixel < 0) return N_PIXELS + pixel;
  if (pixel > N_PIXELS - 1) return pixel - N_PIXELS;
  return pixel;
}
