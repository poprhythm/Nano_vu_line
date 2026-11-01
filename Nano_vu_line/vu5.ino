/*
 * VU: Two tone, blue with a purple top third, from bottom or middle
 */

// Top third of the strip (or half-strip, when centered) uses the peak colour
CRGB vu5Color(uint8_t i, uint8_t numPixels) {
  return (i > numPixels - (numPixels / 3)) ? CRGB(CRGB::MediumPurple) : CRGB(CRGB::MediumBlue);
}

void vu5Paint(CRGB* leds, bool centered) {
  paintByPosition(leds, centered, vu5Color);
}

CRGB vu5PeakColor(uint8_t pos, bool centered) {
  return vu5Color(pos, centered ? N_PIXELS_HALF : N_PIXELS);
}

void vu5(bool is_centered, uint8_t channel) {
  drawVuBar(channel, is_centered, false, vu5Paint, vu5PeakColor);
}
