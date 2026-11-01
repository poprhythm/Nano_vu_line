/*
 * VU: Beat pulse - a ring of colour bursts out from the middle on each beat
 */

#include "../common.h"
#include "patterns.h"

void vuBeatPulse() {

  static bool beat[2];                  // A beat was found since the last tick
  static uint8_t pulse[2];              // Brightness of the ring, decays after a beat
  static uint8_t radius[2];             // Pixels from the middle the ring has reached
  static uint8_t hue[2];

  for (uint8_t c = 0; c < N_CHANNELS; c++) {
    if (beatDetected(c)) beat[c] = true;
  }

  EVERY_N_MILLISECONDS(10) {
    for (uint8_t c = 0; c < N_CHANNELS; c++) {
      if (beat[c]) {
        beat[c] = false;
        pulse[c] = 255;
        radius[c] = 0;
        hue[c] += 40;
      }

      pulse[c] = scale8(pulse[c], 235);
      if (radius[c] < N_PIXELS_HALF) radius[c]++;

      CRGB* leds = channels[c].leds;
      fill_solid(leds, N_PIXELS, CRGB::Black);
      for (uint8_t i = 0; i < radius[c]; i++) {
        setMirrored(leds, i, CHSV(hue[c] + i * 4, 255, scale8(pulse[c], 255 - i * 8)));
      }
    }
    mirrorIfMono();
  }
}
