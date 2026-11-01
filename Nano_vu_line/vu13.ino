/*
 * VU: Confetti - random sparkles that fade out, more of them the louder it gets
 */

void vu13() {

  const uint8_t nChannels = STEREO ? 2 : 1;

  for (uint8_t c = 0; c < nChannels; c++) {
    trackPeak(c);
  }

  EVERY_N_MILLISECONDS(15) {
    myhue++;
    for (uint8_t c = 0; c < nChannels; c++) {
      CRGB* leds = channels[c].leds;
      fadeToBlackBy(leds, N_PIXELS, 20);

      int level = applySensitivity(takePeak(c));  // min() is a macro, so don't call takePeak inside it
      uint8_t sparks = min(level >> 7, 6);
      if (random8() < 12) sparks++;     // A little life even when it is quiet
      while (sparks--) {
        leds[random8(N_PIXELS)] = CHSV(myhue + random8(64), 255, 255);
      }
    }
    if (!STEREO) copyLeftToRight();
  }
}
