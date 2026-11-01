/*
 * VU: Rainbow from bottom or middle with hue cycling
 */

#include "../common.h"
#include "../bar_draw.h"
#include "patterns.h"

static uint8_t hueOffset = 30;

static CRGB vuHueCycleColor(uint8_t pos, uint8_t numPixels) {
  return CHSV(hueOffset + (10 * pos), 255, 255);
}

static void vuHueCyclePaint(CRGB* leds, bool centered) {
  paintByPosition(leds, centered, vuHueCycleColor);
}

static CRGB vuHueCyclePeakColor(uint8_t pos, bool centered) {
  return CHSV(hueOffset, 255, 255);
}

void vuHueCycle(bool is_centered, uint8_t channel) {

  const uint8_t SHPEED = 10;

  EVERY_N_MILLISECONDS(SHPEED) {hueOffset++;}

  drawVuBar(channel, is_centered, false, vuHueCyclePaint, vuHueCyclePeakColor);
}
