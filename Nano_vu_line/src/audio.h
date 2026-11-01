// Reading and analysing the line-in audio
#pragma once

#include <Arduino.h>
#include "state.h"

// Raw reading: distance of the input from the midpoint, with DC offset and noise removed
int auxRead(uint8_t channel);

// Scale a raw level by the sensitivity setting (higher = more sensitive)
inline int applySensitivity(int n) {
  return ((long)n * sensitivity) >> 9;
}

// Raw reading scaled by the sensitivity setting
int scaledAux(uint8_t channel);

// Damped, dynamically scaled bar height (0..TOP) for the VU bar patterns
uint16_t auxReading(uint8_t channel);

// Keep the channel's peak dot at the highest level seen
inline void raisePeak(uint8_t channel, uint16_t level) {
  Channel &c = channels[channel];
  if (level > c.peak) c.peak = level;
}

// Let the peak dot fall
void dropPeak(uint8_t channel);

// Update the dynamic min/max range used to scale the bar height
void averageReadings(uint8_t channel);

// Running peak of the raw level per channel, for patterns that react on a short timer
void trackPeak(uint8_t channel);
uint16_t takePeak(uint8_t channel);
