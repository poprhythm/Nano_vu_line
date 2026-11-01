// The light patterns ("presets"). Each draws one frame; runPattern() in the main sketch picks one.
#pragma once

#include <Arduino.h>

// Audio-reactive VU patterns
void vuRainbow(bool centered, uint8_t channel);
void vuTwoTone(bool centered, uint8_t channel);
void vuHueCycle(bool centered, uint8_t channel);
void vuRipple(bool showBackground);
void vuShatter();
void vuOceanWaves();
void vuPaletteBlend();
void vuGravimeter(uint8_t channel);
void vuBeatPulse();
void vuConfetti();

// Other patterns (most react to beats too)
void sinelon(uint8_t brightness = 255, bool reactToBeats = false, uint8_t speedPercent = 100);
void bounce();
void juggle();
void rainbow(uint8_t rate);
void ripple(bool showBackground);
void pacifica();
