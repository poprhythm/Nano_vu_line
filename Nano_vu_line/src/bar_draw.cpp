#include "bar_draw.h"

void setBarPixel(CRGB* leds, uint8_t pos, bool centered, CRGB color) {
  if (centered) setMirrored(leds, pos, color);
  else leds[pos] = color;
}

void paintByPosition(CRGB* leds, bool centered, CRGB (*colorAt)(uint8_t pos, uint8_t numPixels)) {
  uint8_t n = centered ? N_PIXELS_HALF : N_PIXELS;
  for (uint8_t i = 0; i < n; i++) {
    setBarPixel(leds, i, centered, colorAt(i, n));
  }
}

void drawVuBar(uint8_t channel, bool centered, bool halfScaleCentered,
               void (*paint)(CRGB* leds, bool centered),
               CRGB (*peakColor)(uint8_t pos, bool centered)) {

  Channel &ch = channels[channel];
  CRGB* leds = ch.leds;
  uint16_t height = auxReading(channel);
  uint8_t n = centered ? N_PIXELS_HALF : N_PIXELS;  // Positions in the bar

  uint8_t lit;                          // Positions lit, from the bottom or each side of the middle
  uint16_t peakLevel;
  if (!centered) {
    lit = min(height, N_PIXELS);
    peakLevel = height;
  } else if (halfScaleCentered) {
    lit = (min(height, N_PIXELS - 1) + 1) / 2;
    peakLevel = height / 2;
  } else {
    lit = min(height, N_PIXELS_HALF);
    peakLevel = height;
  }

  raisePeak(channel, peakLevel); // Keep 'peak' dot at top

  paint(leds, centered);
  for (uint8_t i = lit; i < n; i++) {
    setBarPixel(leds, i, centered, CRGB::Black);
  }

  // Draw peak dot
  if (ch.peak > 0 && ch.peak <= n - 1)
    setBarPixel(leds, ch.peak, centered, peakColor(ch.peak, centered));

  dropPeak(channel);

  averageReadings(channel);
}
