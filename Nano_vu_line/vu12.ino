/*
 * VU: Beat pulse - a ring of colour bursts out from the middle on each beat
 */

// Beat detector for one channel: call every frame, returns true on the frame a beat is found.
// A beat is a rise of the short-term level above the longer-term average.
bool beatDetected(uint8_t channel) {

  const uint8_t BEAT_MARGIN = 10;       // Minimum rise above the average level to count as a beat
  const uint16_t BEAT_GAP_MS = 150;     // Minimum time between beats
  static uint16_t fast[2];              // Short average of the level
  static uint16_t slow[2];              // 64 x the long average of the level
  static uint32_t lastTick[2];
  static uint32_t lastBeat[2];

  trackPeak(channel);

  uint32_t now = millis();
  if (now - lastTick[channel] < 10) return false;
  lastTick[channel] = now;

  uint16_t peak = takePeak(channel);
  uint16_t avg = slow[channel] >> 6;
  fast[channel] = (fast[channel] * 3 + peak) >> 2;
  slow[channel] += peak - avg;

  if (fast[channel] > avg + (avg >> 2) + BEAT_MARGIN && now - lastBeat[channel] > BEAT_GAP_MS) {
    lastBeat[channel] = now;
    return true;
  }
  return false;
}

// Beat envelope for the standby patterns: jumps to 255 on a beat in either channel and decays
// over about half a second. hit is set on the frame a beat is found.
uint8_t beatSwell(bool &hit) {
  static uint8_t swell = 0;

  hit = beatDetected(0);
  if (STEREO && beatDetected(1)) hit = true;
  if (hit) swell = 255;

  EVERY_N_MILLISECONDS(10) {
    swell = scale8(swell, 245);
  }
  return swell;
}

void vu12() {

  static bool beat[2];                  // A beat was found since the last tick
  static uint8_t pulse[2];              // Brightness of the ring, decays after a beat
  static uint8_t radius[2];             // Pixels from the middle the ring has reached
  static uint8_t hue[2];
  const uint8_t nChannels = STEREO ? 2 : 1;

  for (uint8_t c = 0; c < nChannels; c++) {
    if (beatDetected(c)) beat[c] = true;
  }

  EVERY_N_MILLISECONDS(10) {
    for (uint8_t c = 0; c < nChannels; c++) {
      if (beat[c]) {
        beat[c] = false;
        pulse[c] = 255;
        radius[c] = 0;
        hue[c] += 40;
      }

      pulse[c] = scale8(pulse[c], 235);
      if (radius[c] < N_PIXELS_HALF) radius[c]++;

      CRGB* leds = channels[c].leds;
      fill_solid(leds, N_PIXELS, CRGB::Black);
      for (uint8_t i = 0; i < radius[c]; i++) {
        setMirrored(leds, i, CHSV(hue[c] + i * 4, 255, scale8(pulse[c], 255 - i * 8)));
      }
    }
    if (!STEREO) copyLeftToRight();
  }
}
