#include "audio.h"

// Scale level into 0..TOP; guards against level below min and an empty/inverted range
static uint16_t barHeight(uint16_t lvl, uint16_t minLvl, uint16_t maxLvl) {
  if (lvl <= minLvl || maxLvl <= minLvl) return 0;
  return min((long)TOP * (lvl - minLvl) / (long)(maxLvl - minLvl), (long)TOP);
}

int auxRead(uint8_t channel) {
  int n;
  if(channel == 0)
    n = analogRead(LEFT_IN_PIN); // Raw reading from left line in
  else
    n = analogRead(RIGHT_IN_PIN);
 
  n = abs(n - 512 - DC_OFFSET); // Center on zero
  n = (n <= NOISE) ? 0 : (n - NOISE); // Remove noise/hum

  return n;
}

int scaledAux(uint8_t channel) {
  return applySensitivity(auxRead(channel));
}

uint16_t auxReading(uint8_t channel) {

  Channel &c = channels[channel];
  int n = auxRead(channel);

  c.lvl = ((c.lvl * 15) + n) >> 4; // "Dampened" reading else looks twitchy (>>4 is divide by 16)
  long sample = ((long)n * (1023 - sensitivity)) >> 10; // Save sample for dynamic leveling, halved to fit a byte
  c.vol[c.volCount] = min(sample, 255L);
  c.volCount = (c.volCount + 1) % SAMPLES;

  // Calculate bar height based on dynamic min/max levels (fixed point):
  return barHeight(c.lvl, c.minLvlAvg, c.maxLvlAvg);
}

/*
 * Function for dropping the peak
 */
void dropPeak(uint8_t channel) {
  Channel &c = channels[channel];
  if(++c.dotCount >= PEAK_FALL) { //fall rate
    if(c.peak > 0) c.peak--;
    c.dotCount = 0;
  }
}

/*
 * Function for averaging the sample readings
 */
void averageReadings(uint8_t channel) {

  Channel &c = channels[channel];
  uint16_t minLvl, maxLvl;

  // minLvl and maxLvl indicate the volume range over prior frames, used
  // for vertically scaling the output graph (so it looks interesting
  // regardless of volume level).  If they're too close together though
  // (e.g. at very low volume levels) the graph becomes super coarse
  // and 'jumpy'...so keep some minimum distance between them (this
  // also lets the graph go to zero when no sound is playing):
  uint8_t lo = c.vol[0], hi = c.vol[0];
  for (int i = 1; i < SAMPLES; i++) {
    if (c.vol[i] < lo) lo = c.vol[i];
    else if (c.vol[i] > hi) hi = c.vol[i];
  }
  minLvl = lo * 2;                      // Back to full scale
  maxLvl = hi * 2;
  if ((maxLvl - minLvl) < TOP) maxLvl = 10;

  c.minLvlAvg = (c.minLvlAvg * 63 + minLvl) >> 6; // Dampen min/max levels
  c.maxLvlAvg = (c.maxLvlAvg * 63 + maxLvl) >> 6; // (fake rolling average)
}

// Only one pattern runs at a time, so one set of peaks is enough. Call trackPeak every frame
// and takePeak when the pattern's timer fires; takePeak resets it. (An AC signal crosses zero,
// so single samples under-read.)
static uint16_t peaks[2];

void trackPeak(uint8_t channel) {
  uint16_t level = auxRead(channel);   // max() is a macro, so read the ADC once up front
  if (level > peaks[channel]) peaks[channel] = level;
}

uint16_t takePeak(uint8_t channel) {
  uint16_t peak = peaks[channel];
  peaks[channel] = 0;
  return peak;
}
