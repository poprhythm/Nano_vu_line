/*
 * Standby: Pacifica - gentle blue-green ocean waves that swell on each beat
 * Adapted from the FastLED Pacifica example (Mark Kriegsman, Mary Corey March; public domain)
 */

// Kept in flash: as RAM palettes these would cost 144 bytes
const TProgmemRGBPalette16 pacifica_palette_1 PROGMEM = {
  0x000507, 0x000409, 0x00030B, 0x00030D, 0x000210, 0x000212, 0x000114, 0x000117,
  0x000019, 0x00001C, 0x000026, 0x000031, 0x00003B, 0x000046, 0x14554B, 0x28AA50 };
const TProgmemRGBPalette16 pacifica_palette_2 PROGMEM = {
  0x000507, 0x000409, 0x00030B, 0x00030D, 0x000210, 0x000212, 0x000114, 0x000117,
  0x000019, 0x00001C, 0x000026, 0x000031, 0x00003B, 0x000046, 0x0C5F52, 0x19BE5F };
const TProgmemRGBPalette16 pacifica_palette_3 PROGMEM = {
  0x000208, 0x00030E, 0x000514, 0x00061A, 0x000820, 0x000927, 0x000B2D, 0x000C33,
  0x000E39, 0x001040, 0x001450, 0x001860, 0x001C70, 0x002080, 0x1040BF, 0x2060FF };

// Add one layer of waves into the LED array
void pacificaLayer(const TProgmemRGBPalette16& p, uint16_t cistart, uint16_t wavescale, uint8_t bri, uint16_t ioff) {
  uint16_t ci = cistart;
  uint16_t waveangle = ioff;
  uint16_t wavescale_half = (wavescale / 2) + 20;
  for (uint16_t i = 0; i < N_PIXELS; i++) {
    waveangle += 250;
    uint16_t s16 = sin16(waveangle) + 32768;
    uint16_t cs = scale16(s16, wavescale_half) + wavescale_half;
    ci += cs;
    uint16_t sindex16 = sin16(ci) + 32768;
    uint8_t sindex8 = scale16(sindex16, 240);
    ledsLeft[i] += ColorFromPalette(p, sindex8, bri, LINEARBLEND);
  }
}

// Add extra 'white' to areas where the four layers of light have lined up brightly
void pacificaWhitecaps(uint8_t swell) {
  uint8_t basethreshold = beatsin8(9, 55, 65) - scale8(swell, 35); // Lower threshold = more whitecaps
  uint8_t wave = beat8(7);

  for (uint16_t i = 0; i < N_PIXELS; i++) {
    uint8_t threshold = scale8(sin8(wave), 20) + basethreshold;
    wave += 7;
    uint8_t l = ledsLeft[i].getAverageLight();
    if (l > threshold) {
      uint8_t overage = l - threshold;
      uint8_t overage2 = qadd8(overage, overage);
      ledsLeft[i] += CRGB(overage, overage2, qadd8(overage2, overage2));
    }
  }
}

// Deepen the blues and greens
void pacificaDeepenColors() {
  for (uint16_t i = 0; i < N_PIXELS; i++) {
    ledsLeft[i].blue = scale8(ledsLeft[i].blue, 145);
    ledsLeft[i].green = scale8(ledsLeft[i].green, 200);
    ledsLeft[i] |= CRGB(2, 5, 7);
  }
}

void pacifica() {
  static uint16_t sCIStart1, sCIStart2, sCIStart3, sCIStart4;
  static uint32_t sLastms = 0;
  static uint8_t swell = 0;             // Jumps to 255 on a beat, then decays

  bool beatL = beatDetected(0);
  bool beatR = STEREO ? beatDetected(1) : false;
  if (beatL || beatR) swell = 255;
  EVERY_N_MILLISECONDS(10) {
    swell = scale8(swell, 245);
  }
  uint8_t boost = scale8(swell, 50);    // Brightness added to every wave layer

  // Increment the four "color index start" counters, one for each wave layer,
  // each at a different speed
  uint32_t ms = millis();
  uint32_t deltams = ms - sLastms;
  sLastms = ms;
  uint16_t speedfactor1 = beatsin16(3, 179, 269) + (swell >> 1); // Waves surge on a beat
  uint16_t speedfactor2 = beatsin16(4, 179, 269) + (swell >> 1);
  uint32_t deltams1 = (deltams * speedfactor1) / 256;
  uint32_t deltams2 = (deltams * speedfactor2) / 256;
  uint32_t deltams21 = (deltams1 + deltams2) / 2;
  sCIStart1 += (deltams1 * beatsin88(1011, 10, 13));
  sCIStart2 -= (deltams21 * beatsin88(777, 8, 11));
  sCIStart3 -= (deltams1 * beatsin88(501, 5, 7));
  sCIStart4 -= (deltams2 * beatsin88(257, 4, 6));

  // Clear out the LED array to a dim background blue-green
  fill_solid(ledsLeft, N_PIXELS, CRGB(2, 6, 10));

  // Render each of four layers, with different scales and speeds, that vary over time
  pacificaLayer(pacifica_palette_1, sCIStart1, beatsin16(3, 11 * 256, 14 * 256), qadd8(beatsin8(10, 70, 130), boost), 0 - beat16(301));
  pacificaLayer(pacifica_palette_2, sCIStart2, beatsin16(4, 6 * 256, 9 * 256), qadd8(beatsin8(17, 40, 80), boost), beat16(401));
  pacificaLayer(pacifica_palette_3, sCIStart3, 6 * 256, qadd8(beatsin8(9, 10, 38), boost), 0 - beat16(503));
  pacificaLayer(pacifica_palette_3, sCIStart4, 5 * 256, qadd8(beatsin8(8, 10, 28), boost), beat16(601));

  pacificaWhitecaps(swell);
  pacificaDeepenColors();

  copyLeftToRight();
}
