/*
 * VU: Palette blending demo
 */

#include "../common.h"
#include "patterns.h"

static void soundtun();

void vuPaletteBlend() {

  EVERY_N_SECONDS(10) { // Change the target palette to a random one every 10 seconds.
    randomizeTargetPalette();
  }

  EVERY_N_MILLISECONDS(100) {
    blendPalette();
  }

  EVERY_N_MILLISECONDS(20) { // FastLED based non-blocking delay to update/display the sequence.
    soundtun();

  }
}

static void soundtun() {

  for (uint8_t c = 0; c < N_CHANNELS; c++) {
    int sample = scaledAux(c);
    CRGB newcolour = ColorFromPalette(currentPalette, constrain(sample, 0, 255), constrain(sample, 150, 255), LINEARBLEND);
    CRGB* leds = channels[c].leds;
    nblend(leds[0], newcolour, 128);
    for (int i = N_PIXELS - 1; i > 0; i--) {
      leds[i] = leds[i - 1];
    }
  }
  mirrorIfMono();

}
