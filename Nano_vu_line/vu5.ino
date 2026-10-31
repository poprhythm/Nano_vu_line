/*
 * VU: Old-skool green and red from bottom or middle
 */

// Top third of the strip (or half-strip, when centered) uses the peak colour
CRGB vu5Color(uint8_t i, uint8_t numPixels, CRGB peakColor, CRGB bodyColor) {
  return (i > numPixels - (numPixels / 3)) ? peakColor : bodyColor;
}

void vu5(bool is_centered, uint8_t channel, uint32_t peakColor, uint32_t bodyColor) {

  Channel &ch = channels[channel];
  CRGB* leds = ch.leds;
  uint16_t height = auxReading(channel);

  raisePeak(channel, height); // Keep 'peak' dot at top

  if(is_centered) {
    // Color pixels based on old school green / red
    for (uint8_t i = 0; i < N_PIXELS_HALF; i++) {
      // Pixels greater than peak get no light
      setMirrored(leds, i, (i >= height) ? CRGB(CRGB::Black) : vu5Color(i, N_PIXELS_HALF, peakColor, bodyColor));
    }
  
    // Draw peak dot
    if (ch.peak > 0 && ch.peak <= N_PIXELS_HALF - 1)
      setMirrored(leds, ch.peak, vu5Color(ch.peak, N_PIXELS_HALF, peakColor, bodyColor));
    
  } else {
    // Color pixels based on old school green/red vu
    for (uint8_t i = 0; i < N_PIXELS; i++) {
      leds[i] = (i >= height) ? CRGB(CRGB::Black) : vu5Color(i, N_PIXELS, peakColor, bodyColor);
    }
  
    // Draw peak dot
    if (ch.peak > 0 && ch.peak <= N_PIXELS - 1)
      leds[ch.peak] = vu5Color(ch.peak, N_PIXELS, peakColor, bodyColor);
  }
  
  dropPeak(channel);

  averageReadings(channel);
}
