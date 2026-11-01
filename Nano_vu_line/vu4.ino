/*
 * VU: Rainbow from bottom or middle, green through purple
 */

void vu4Paint(CRGB* leds, bool centered) {
  if (centered) {
    // The two halves blend the long and short way round the colour wheel
    fill_gradient(leds, N_PIXELS_HALF  , CHSV(96, 255, 255), N_PIXELS - 1, CHSV(224, 255, 255),SHORTEST_HUES);
    fill_gradient(leds, N_PIXELS_HALF-1, CHSV(96, 255, 255), 0, CHSV(224, 255, 255),LONGEST_HUES);
  } else {
    fill_gradient(leds, 0, CHSV(96, 255, 255), N_PIXELS - 1, CHSV(224, 255, 255),SHORTEST_HUES);
  }
}

CRGB vu4PeakColor(uint8_t pos, bool centered) {
  return CHSV(rainbowHue2(pos, centered ? N_PIXELS_HALF : N_PIXELS), 255, 255);
}

void vu4(bool is_centered, uint8_t channel) {
  drawVuBar(channel, is_centered, true, vu4Paint, vu4PeakColor);
}

uint8_t rainbowHue2(uint8_t pixel, uint8_t num_pixels) {
  uint8_t hue = 96 - pixel * (145 / num_pixels);
  return hue;
}
