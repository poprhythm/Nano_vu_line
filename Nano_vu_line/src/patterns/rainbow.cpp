/*
 * Standby: Rainbow cycling around in clockwise direction.
 * Louder audio pushes each strip's colours from dim and deep towards full brightness.
 */

#include "../common.h"
#include "patterns.h"

// Gamma-style curve for one colour channel, using integer maths (pow() on every channel of every
// pixel held this pattern at 14 fps). gamma256 is the gamma in 1/256ths and stays above 0:
//   512 (gamma 2.0) squares the value, which darkens mid-tones
//   256 (gamma 1.0) leaves it alone
//   towards 0 pushes any lit channel up towards full brightness
static uint8_t gammaChannel(uint8_t x, int16_t gamma256) {
  if (x == 0) return 0;
  if (gamma256 >= 256) {
    // Blend from x (gamma 1) to x squared (gamma 2)
    uint8_t squared = ((uint16_t)x * x + 127) / 255;
    uint8_t out = x - (((uint16_t)(x - squared) * (gamma256 - 256)) >> 8);
    return out ? out : 1;               // A lit channel never goes out
  }
  // Blend from full brightness (gamma 0) back to x (gamma 1)
  return 255 - (((uint16_t)(255 - x) * gamma256) >> 8);
}

static void applyGamma(CRGB* leds, int16_t gamma256) {
  for (uint8_t i = 0; i < N_PIXELS; i++) {
    leds[i].r = gammaChannel(leds[i].r, gamma256);
    leds[i].g = gammaChannel(leds[i].g, gamma256);
    leds[i].b = gammaChannel(leds[i].b, gamma256);
  }
}

void rainbow(uint8_t rate) {
  const int16_t MIN_GAMMA = 64;         // Loudest the colours get pushed (gamma 0.25); stops them washing out to white
  static uint8_t hue[2];                // Starting hue of each strip
  static uint16_t level[2];             // Smoothed loudness of each channel

  for (uint8_t c = 0; c < 2; c++) {
    CRGB* leds = channels[c].leds;
    fill_rainbow(leds, N_PIXELS, hue[c], 7);

    // Envelope follower: rises over a few frames and eases back down more slowly, so beats swell
    // the colours instead of snapping them
    int aux = auxRead(c);
    if (aux > level[c]) level[c] += (aux - level[c] + 3) >> 2;
    else level[c] = (level[c] * 31 + 16) >> 5;
    int16_t gamma256 = max(512 - 2 * (int16_t)(level[c] * 5 / 8), (int)MIN_GAMMA);
    applyGamma(leds, gamma256);
  }

  EVERY_N_MILLISECONDS(20) {
    hue[0] += rate;
    hue[1] -= rate;
  }
}
