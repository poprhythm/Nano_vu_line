/*
 * VU: Ocean waves (stereo)
 */

#include "../common.h"
#include "patterns.h"

static void sndwave();

void vuOceanWaves() {
  // Start from the ocean palette whenever we switch to this pattern, then drift away from it
  static uint32_t lastCall = 0;
  if (millis() - lastCall > 200) {
    currentPalette = OceanColors_p;
    targetPalette = OceanColors_p;
  }
  lastCall = millis();

  EVERY_N_SECONDS(5) { // Change the palette every 5 seconds.
    randomizeTargetPalette();
  }

  EVERY_N_MILLISECONDS(100) { // Palette blending capability once they do change.
    blendPalette();
  }

  EVERY_N_MILLIS_I(thistimer, 20) { // For fun, let's make the animation have a variable rate.
    uint8_t timeval = beatsin8(10, 20, 50); // Use a sinewave for the line below. Could also use peak/beat detection.
    thistimer.setPeriod(timeval); // Allows you to change how often this routine runs.
    fadeToBlackBy(ledsLeft, N_PIXELS, 20); // 1 = slow, 255 = fast fade. Depending on the faderate, the LED's further away will fade out.
    sndwave();
  }

  copyLeftToRight();
  

}

static void sndwave() {

  int sampleLeft = scaledAux(0);

  ledsLeft[N_PIXELS / 2] = ColorFromPalette(currentPalette, sampleLeft, sampleLeft * 2, LINEARBLEND); // Put the sample into the center
  
  for (int i = N_PIXELS - 1; i > N_PIXELS / 2; i--) { //move to the left      // Copy to the left, and let the fade do the rest.
    ledsLeft[i] = ledsLeft[i - 1];
  }

  for (int i = 0; i < N_PIXELS / 2; i++) { // move to the right    // Copy to the right, and let the fade do the rest.
    ledsLeft[i] = ledsLeft[i + 1];
  }

  averageReadings(0);

}
