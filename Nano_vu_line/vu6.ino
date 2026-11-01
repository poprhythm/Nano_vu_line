/*
 * VU: Rainbow from bottom or middle with hue cycling
 */

static uint8_t hueOffset = 30;

CRGB vu6Color(uint8_t pos, uint8_t numPixels) {
  return CHSV(hueOffset + (10 * pos), 255, 255);
}

void vu6Paint(CRGB* leds, bool centered) {
  paintByPosition(leds, centered, vu6Color);
}

CRGB vu6PeakColor(uint8_t pos, bool centered) {
  return CHSV(hueOffset, 255, 255);
}

void vu6(bool is_centered, uint8_t channel) {

  const uint8_t SHPEED = 10;

  EVERY_N_MILLISECONDS(SHPEED) {hueOffset++;}

  drawVuBar(channel, is_centered, false, vu6Paint, vu6PeakColor);
}
