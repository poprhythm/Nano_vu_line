// Shared drawing for the bar-style VU patterns
#pragma once

#include "common.h"

// Set one bar pixel: pos counts up from the bottom, or out from the middle when centered
void setBarPixel(CRGB* leds, uint8_t pos, bool centered, CRGB color);

// Paint every pixel of a bar from a colour per position
void paintByPosition(CRGB* leds, bool centered, CRGB (*colorAt)(uint8_t pos, uint8_t numPixels));

// Draw a level bar with a falling peak dot.
//   paint: fills the whole strip with the bar's colours (the bar is cut off to the level afterwards)
//   peakColor: colour of the peak dot at a position
//   halfScaleCentered: when centered, reach full width at full volume instead of half volume
void drawVuBar(uint8_t channel, bool centered, bool halfScaleCentered,
               void (*paint)(CRGB* leds, bool centered),
               CRGB (*peakColor)(uint8_t pos, bool centered));
