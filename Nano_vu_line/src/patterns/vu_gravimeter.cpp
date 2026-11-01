/*
 * VU: Gravimeter - level bar with a white dot that falls under gravity and bounces
 */

#include "../common.h"
#include "patterns.h"

void vuGravimeter(uint8_t channel) {

  const int16_t GRAVITY = 4;            // Per 10 ms tick, in 1/256 pixel units
  static int16_t pos[2];                // Dot height, in 1/256 pixels
  static int16_t vel[2];
  static uint32_t lastMs[2];

  Channel &ch = channels[channel];
  CRGB* leds = ch.leds;
  uint16_t height = auxReading(channel);

  // Step the physics in fixed 10 ms ticks so the fall doesn't depend on the frame rate
  uint32_t elapsed = (millis() - lastMs[channel]) / 10;
  lastMs[channel] += elapsed * 10;
  for (uint8_t t = 0; t < min(elapsed, 10UL); t++) {
    vel[channel] -= GRAVITY;
    pos[channel] += vel[channel];
    if (pos[channel] <= 0) {
      pos[channel] = 0;
      vel[channel] = -vel[channel] * 3 / 5; // Bounce, losing some energy
    }
  }

  // The bar pushes the dot up
  if ((int16_t)(height * 256) >= pos[channel]) {
    pos[channel] = height * 256;
    vel[channel] = 0;
  }

  // Draw the bar, blue at the bottom through to red at the top
  fill_solid(leds, N_PIXELS, CRGB::Black);
  for (uint8_t i = 0; i < height && i < N_PIXELS; i++) {
    leds[i] = CHSV(160 - i * 5, 255, 110);
  }

  // Draw the dot
  leds[min(pos[channel] >> 8, N_PIXELS - 1)] = CRGB::White;

  averageReadings(channel);
}
