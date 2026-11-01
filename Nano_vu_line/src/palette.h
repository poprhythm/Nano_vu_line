// Palette blending shared by the palette VU patterns
#pragma once

#include <FastLED.h>

extern CRGBPalette16 currentPalette;
extern CRGBPalette16 targetPalette;

// Pick a new random target palette
void randomizeTargetPalette();

// Ease the current palette a step towards the target
void blendPalette();
