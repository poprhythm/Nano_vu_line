/*
 * Standby: Several colored dots, weaving in and out of sync with each other.
 * Each strip's colours jump and its dots flare on its own channel's beats.
 */

#include "../common.h"
#include "patterns.h"

const uint8_t FADE_RATE = 2; // How long should the trails be. Very low value = longer trails.

void juggle() { 
  const uint8_t NUM_DOTS = 4; // Number of dots in use.
  const uint8_t HUE_INC = 16; // Incremental change in hue between each dot.
  static uint8_t thishue[2];  // Starting hue, per channel.
  const uint8_t basebeat = 5;

  for (uint8_t c = 0; c < N_CHANNELS; c++) {
    CRGB* leds = channels[c].leds;

    // On a beat the colours jump and each dot flares out to its neighbours
    bool hit;
    uint8_t swell = beatSwell(c, hit);
    if (hit) thishue[c] += 32;

    uint8_t curhue = thishue[c];
    fadeToBlackBy(leds, N_PIXELS, FADE_RATE);
    for (int i = 0; i < NUM_DOTS; i++) {
      uint8_t p = beatsin16(basebeat + i + NUM_DOTS, 0, N_PIXELS - 1);
      leds[p] |= CHSV(curhue, 255, 255);
      if (swell) addGlow(leds, p, CHSV(curhue, 255, swell / 2));
      curhue += HUE_INC;
    }
  }

  mirrorIfMono();
}
