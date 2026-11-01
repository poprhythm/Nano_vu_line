/*
 * Standby: Ripple with or without background.
 * Each strip starts a new ripple on its own channel's beats.
 */

#include "../common.h"
#include "patterns.h"

// Brightness of a ripple ring k steps from the centre: 255 * 0.8^k (kept in flash)
static const uint8_t RIPPLE_FADE[] PROGMEM = { 255, 204, 163, 130, 104, 83, 66, 53, 42, 34, 27, 21, 17, 14, 11, 8 };

void ripple(bool show_background) {

  const uint8_t MAX_STEPS = 16;
  static uint8_t rippleColor[2];
  static uint8_t rippleCenter[2];
  static int rippleStep[2] = {-1, -1};

  for (uint8_t c = 0; c < N_CHANNELS; c++) {
    CRGB* leds = channels[c].leds;

    // -- fill background --
    if (show_background) {
      fill_solid(leds, N_PIXELS, CHSV(myhue, 255, 128));
    } else {
      fill_solid(leds, N_PIXELS, CRGB::Black);
    }

    // A beat starts a new ripple straight away
    bool beat;
    beatSwell(c, beat);
    if (beat) rippleStep[c] = -1;
  }

  EVERY_MS(50) {
    // Strips starting a ripple on the same tick share the position, so identical audio looks identical
    uint8_t newCenter = random8(N_PIXELS);

    for (uint8_t c = 0; c < N_CHANNELS; c++) {
      CRGB* leds = channels[c].leds;

      // -- do ripple --
      if (rippleStep[c] == -1) {
        rippleCenter[c] = newCenter;
        rippleColor[c] = myhue + 128;
        rippleStep[c] = 0;
      }

      if (rippleStep[c] == 0) {
        leds[rippleCenter[c]] = CHSV(rippleColor[c], 255, 255);
        rippleStep[c]++;
      } else {
        int step = rippleStep[c];
        if (step < MAX_STEPS) {
          leds[wrap(rippleCenter[c] + step)] = CHSV(rippleColor[c], 255, pgm_read_byte(&RIPPLE_FADE[step])); 
          leds[wrap(rippleCenter[c] - step)] = CHSV(rippleColor[c], 255, pgm_read_byte(&RIPPLE_FADE[step]));
          if (step > 3) {
            leds[wrap(rippleCenter[c] + step - 3)] = CHSV(rippleColor[c], 255, pgm_read_byte(&RIPPLE_FADE[step - 2]));
            leds[wrap(rippleCenter[c] - step + 3)] = CHSV(rippleColor[c], 255, pgm_read_byte(&RIPPLE_FADE[step - 2]));
          }
          rippleStep[c]++;
        } else {
          rippleStep[c] = -1;
        }
      }
    }
  }

  mirrorIfMono();
}
