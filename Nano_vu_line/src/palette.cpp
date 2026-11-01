/*
 * Palette blending shared by the palette VU patterns (vu9, vu10)
 */

#include "palette.h"

CRGBPalette16 currentPalette;
CRGBPalette16 targetPalette;

void randomizeTargetPalette() {
  for (int i = 0; i < 16; i++) {
    targetPalette[i] = CHSV(random8(), 255, 255);
  }
}

void blendPalette() {
  const uint8_t maxChanges = 24;
  nblendPaletteTowardPalette(currentPalette, targetPalette, maxChanges);
}
