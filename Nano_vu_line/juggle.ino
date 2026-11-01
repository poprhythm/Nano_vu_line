/*
 * Standby: Several colored dots, weaving in and out of sync with each other
 */

const uint8_t FADE_RATE = 2; // How long should the trails be. Very low value = longer trails.

void juggle() { 
  const uint8_t NUM_DOTS = 4; // Number of dots in use.
  const uint8_t HUE_INC = 16; // Incremental change in hue between each dot.
  static uint8_t thishue = 0; // Starting hue.
  static uint8_t curhue = 0;
  const uint8_t basebeat = 5;
  
  // On a beat the colours jump and each dot flares out to its neighbours
  bool hit;
  uint8_t swell = beatSwell(hit);
  if (hit) thishue += 32;

  curhue = thishue; // Reset the hue values?
  fadeToBlackBy(ledsLeft, N_PIXELS, FADE_RATE);
  for (int i = 0; i < NUM_DOTS; i++) {
    uint8_t p = beatsin16(basebeat + i + NUM_DOTS, 0, N_PIXELS - 1);
    ledsLeft[p] |= CHSV(curhue, 255, 255);
    if (swell) {
      CHSV glow(curhue, 255, swell / 2);
      if (p > 0) ledsLeft[p - 1] |= glow;
      if (p < N_PIXELS - 1) ledsLeft[p + 1] |= glow;
    }
    curhue += HUE_INC;
  }

  // Copy left LED array into right LED array
  copyLeftToRight();
  
}
