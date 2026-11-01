/*
 * Standby: A colored dot sweeping back and forth, with fading trails.
 * Each strip flares and changes colour on its own channel's beats.
 */

#include "../common.h"
#include "patterns.h"

void sinelon(uint8_t brightness, bool reactToBeats, uint8_t speedPercent) {

  const uint8_t THIS_BEAT = 23;
  const uint8_t THAT_BEAT = 28;
  const uint8_t THIS_FADE = 2; // How quickly does it fade? Lower = slower fade rate.

  static uint8_t hueShift[2];  // Per channel: the colour jumps on that channel's beats

  // Beat rates are scaled in 8.8 fixed point so slow speeds aren't rounded to whole BPM
  uint16_t thisBeat = THIS_BEAT * 256UL * speedPercent / 100;
  uint16_t thatBeat = THAT_BEAT * 256UL * speedPercent / 100;

  int pos1 = beatsin16(thisBeat, 0, N_PIXELS - 1);
  int pos2 = beatsin16(thatBeat, 0, N_PIXELS - 1);
  int mid = (pos1 + pos2) / 2;

  // The idle version doesn't react to beats, so it draws the left strip once and mirrors it
  uint8_t nChannels = reactToBeats ? N_CHANNELS : 1;
  for (uint8_t c = 0; c < nChannels; c++) {
    CRGB* leds = channels[c].leds;

    // On a beat the colour jumps and the dot flares out to its neighbours
    uint8_t swell = 0;
    if (reactToBeats) {
      bool hit;
      swell = beatSwell(c, hit);
      if (hit) hueShift[c] += 32;
    }
    uint8_t hue = myhue + hueShift[c];

    fadeToBlackBy(leds, N_PIXELS, THIS_FADE);
    leds[mid] += CHSV(hue, 255, brightness);
    if (swell) addGlow(leds, mid, CHSV(hue, 255, scale8(swell, brightness) / 2));
  }

  if (nChannels == 1) copyLeftToRight();
}
