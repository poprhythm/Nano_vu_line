/*
 * Standby: A colored dot sweeping back and forth, with fading trails
 */

#include "../common.h"
#include "patterns.h"

void sinelon(uint8_t brightness, bool reactToBeats, uint8_t speedPercent) {

  const uint8_t THIS_BEAT = 23;
  const uint8_t THAT_BEAT = 28;
  const uint8_t THIS_FADE = 2; // How quickly does it fade? Lower = slower fade rate.

  // On a beat the colour jumps and the dot flares out to its neighbours
  uint8_t swell = 0;
  if (reactToBeats) {
    bool hit;
    swell = beatSwell(hit);
    if (hit) myhue += 32;
  }

  // Beat rates are scaled in 8.8 fixed point so slow speeds aren't rounded to whole BPM
  uint16_t thisBeat = THIS_BEAT * 256UL * speedPercent / 100;
  uint16_t thatBeat = THAT_BEAT * 256UL * speedPercent / 100;

  fadeToBlackBy(ledsLeft, N_PIXELS, THIS_FADE);
  int pos1 = beatsin16(thisBeat, 0, N_PIXELS - 1);
  int pos2 = beatsin16(thatBeat, 0, N_PIXELS - 1);
  int mid = (pos1 + pos2) / 2;
  ledsLeft[mid] += CHSV(myhue, 255, brightness);
  if (swell) addGlow(mid, CHSV(myhue, 255, scale8(swell, brightness) / 2));
  // Copy left LED array into right LED array
  copyLeftToRight();
  
}
