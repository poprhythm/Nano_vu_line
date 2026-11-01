// State shared between the main sketch, the helpers and the patterns
#pragma once

#include <FastLED.h>
#include "../config.h"

// Per-channel audio analysis state (index 0 = left, 1 = right)
struct Channel {
  CRGB* leds;                       // LED strip this channel drives
  uint8_t vol[SAMPLES];             // Collection of prior volume samples, at half resolution to fit a byte
  uint8_t volCount;                 // Frame counter for storing past volume data
  uint16_t lvl;                     // Current "dampened" audio level
  uint16_t minLvlAvg;               // For dynamic adjustment of graph low & high
  uint16_t maxLvlAvg;
  uint8_t peak;                     // Peak dot position
  uint8_t dotCount;                 // Frames since the peak dot last fell
};
extern Channel channels[2];

extern CRGB ledsLeft[N_PIXELS];
extern CRGB ledsRight[N_PIXELS];

extern uint8_t myhue;               // Slowly cycling hue shared by the patterns
extern int sensitivity;             // Current sensitivity setting
