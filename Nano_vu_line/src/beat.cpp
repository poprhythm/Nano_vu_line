#include "common.h"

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

// Beat envelope for one channel: jumps to 255 on that channel's beat and decays over about half
// a second. hit is set on the frame a beat is found. Call once per frame per channel.
uint8_t beatSwell(uint8_t channel, bool &hit) {
  static uint8_t swell[2];
  static uint32_t lastDecay[2];

  hit = beatDetected(channel);
  if (hit) swell[channel] = 255;

  // Decay in fixed 10 ms steps (the capped loop keeps a long pause from stalling a frame)
  uint32_t steps = (millis() - lastDecay[channel]) / 10;
  lastDecay[channel] += steps * 10;
  for (uint8_t t = 0; t < min(steps, 10UL); t++) {
    swell[channel] = scale8(swell[channel], 245);
  }
  return swell[channel];
}
