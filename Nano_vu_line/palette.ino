/*
 * Palette blending shared by the palette VU patterns (vu9, vu10)
 */

CRGBPalette16 currentPalette;
CRGBPalette16 targetPalette;

// Pick a new random target palette
void randomizeTargetPalette() {
  for (int i = 0; i < 16; i++) {
    targetPalette[i] = CHSV(random8(), 255, 255);
  }
}

// Ease the current palette a step towards the target
void blendPalette() {
  const uint8_t maxChanges = 24;
  nblendPaletteTowardPalette(currentPalette, targetPalette, maxChanges);
}
