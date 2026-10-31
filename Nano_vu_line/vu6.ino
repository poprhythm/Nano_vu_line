/*
 * VU: Rainbow from bottom or middle with hue cycling
 */

void vu6(bool is_centered, uint8_t channel) {

  const uint8_t SHPEED = 10;
  static uint8_t hueOffset = 30;

  Channel &ch = channels[channel];
  CRGB* leds = ch.leds;
  uint16_t height = auxReading(channel);

  raisePeak(channel, height); // Keep 'peak' dot at top
  
  EVERY_N_MILLISECONDS(SHPEED) {hueOffset++;}

  if(is_centered) {
    // Color pixels based on rainbow gradient
    for (uint8_t i = 0; i < N_PIXELS_HALF; i++) {
      setMirrored(leds, i, (i >= height) ? CRGB(CRGB::Black) : CRGB(CHSV(hueOffset + (10 * i),255,255)));
    }

    // Draw peak dot  
    if (ch.peak > 0 && ch.peak <= N_PIXELS_HALF - 1)
      setMirrored(leds, ch.peak, CHSV(hueOffset,255,255));
  }
  
  else {
    // Color pixels based on rainbow gradient
    for (uint8_t i = 0; i < N_PIXELS; i++) {
      leds[i] = (i >= height) ? CRGB(CRGB::Black) : CRGB(CHSV(hueOffset + (10 * i),255,255));
    }
    // Draw peak dot  
    if (ch.peak > 0 && ch.peak <= N_PIXELS - 1)
      leds[ch.peak] = CHSV(hueOffset, 255, 255);
  
  }
  dropPeak(channel);

  averageReadings(channel);
}
