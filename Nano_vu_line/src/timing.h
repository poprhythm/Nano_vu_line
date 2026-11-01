// Lean replacements for FastLED's EVERY_N_MILLISECONDS / EVERY_N_SECONDS. FastLED keeps an 8 byte
// timer object plus an 8 byte guard variable for every use; these keep a single 4 byte timestamp.
#pragma once

#include <Arduino.h>

// True once every `period` ms. The first call only starts the clock, as FastLED's version does.
inline bool everyDue(uint32_t &last, uint32_t period) {
  uint32_t now = millis();
  if (last == 0) {
    last = now ? now : 1;
    return false;
  }
  if (now - last < period) return false;
  last = now;
  return true;
}

#define EVERY_PASTE2(a, b) a##b
#define EVERY_PASTE(a, b) EVERY_PASTE2(a, b)

// Use as:  EVERY_MS(20) { ... }   (each use needs its own scope or line)
#define EVERY_MS(period) \
  static uint32_t EVERY_PASTE(everyLast, __LINE__); \
  if (everyDue(EVERY_PASTE(everyLast, __LINE__), (period)))
#define EVERY_SECONDS(period) EVERY_MS((uint32_t)(period) * 1000UL)
