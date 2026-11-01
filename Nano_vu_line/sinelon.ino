/*
 * Standby: A colored dot sweeping back and forth, with fading trails
 */

void sinelon(uint8_t brightness, bool reactToBeats) {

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

  fadeToBlackBy(ledsLeft, N_PIXELS, THIS_FADE);
  int pos1 = beatsin16(THIS_BEAT, 0, N_PIXELS - 1);
  int pos2 = beatsin16(THAT_BEAT, 0, N_PIXELS - 1);
  int mid = (pos1 + pos2) / 2;
  ledsLeft[mid] += CHSV(myhue, 255, brightness);
  if (swell) {
    CHSV glow(myhue, 255, scale8(swell, brightness) / 2);
    if (mid > 0) ledsLeft[mid - 1] += glow;
    if (mid < N_PIXELS - 1) ledsLeft[mid + 1] += glow;
  }
  EVERY_N_MILLISECONDS(10) {
    myhue++;
  }
  
  // Copy left LED array into right LED array
  copyLeftToRight();
  
}
