/*
 * VU: Two tone, blue with a purple top third, from bottom or middle
 */

#include "../common.h"
#include "../bar_draw.h"
#include "patterns.h"

// Top third of the strip (or half-strip, when centered) uses the peak colour
static CRGB vuTwoToneColor(uint8_t i, uint8_t numPixels) {
  return (i > numPixels - (numPixels / 3)) ? CRGB(CRGB::MediumPurple) : CRGB(CRGB::MediumBlue);
}

static void vuTwoTonePaint(CRGB* leds, bool centered) {
  paintByPosition(leds, centered, vuTwoToneColor);
}

static CRGB vuTwoTonePeakColor(uint8_t pos, bool centered) {
  return vuTwoToneColor(pos, centered ? N_PIXELS_HALF : N_PIXELS);
}

void vuTwoTone(bool is_centered, uint8_t channel) {
  drawVuBar(channel, is_centered, false, vuTwoTonePaint, vuTwoTonePeakColor);
}
