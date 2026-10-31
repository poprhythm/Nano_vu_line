/*
 * VU: Old-skool green and red from bottom or middle
 */

void vu5(bool is_centered, uint8_t channel, uint32_t peakColor, uint32_t bodyColor) {

  CRGB* leds;
  uint8_t *peak;      // Pointer variable declaration
  uint16_t height = auxReading(channel);
  //const uint32_t peakColor = CRGB::MediumPurple;
  //const uint32_t bodyColor = CRGB::MediumBlue;

  if(channel == 0) {
    leds = ledsLeft;    // Store address of peakLeft in peak, then use *peak to
    peak = &peakLeft;   // access the value of that address
  }
  else {
    leds = ledsRight;
    peak = &peakRight;
  }

  if (height > *peak)
    *peak = height; // Keep 'peak' dot at top

  if(is_centered) {
    // Color pixels based on old school green / red
    for (uint8_t i = 0; i < N_PIXELS_HALF; i++) {
      if (i >= height) {
        // Pixels greater than peak, no light
        leds[N_PIXELS_HALF - i - 1] = CRGB::Black;
        leds[N_PIXELS_HALF + i] = CRGB::Black;
      } else {
        if (i > N_PIXELS_HALF - (N_PIXELS_HALF / 3)){
          leds[N_PIXELS_HALF - i - 1] = peakColor;
          leds[N_PIXELS_HALF + i] = peakColor;
        }
        else {
          leds[N_PIXELS_HALF - i - 1] = bodyColor;
          leds[N_PIXELS_HALF + i] = bodyColor;
        }
      }
    }
  
    // Draw peak dot
    if (*peak > 0 && *peak <= N_PIXELS_HALF - 1) {
      if (*peak > N_PIXELS_HALF - (N_PIXELS_HALF / 3)){
        leds[N_PIXELS_HALF - *peak - 1] = peakColor;
        leds[N_PIXELS_HALF + *peak] = peakColor;
      } else {
        leds[N_PIXELS_HALF - *peak - 1] = bodyColor;
        leds[N_PIXELS_HALF + *peak] = bodyColor;
      }
    }
    
  } else {
    // Color pixels based on old school green/red vu
    for (uint8_t i = 0; i < N_PIXELS; i++) {
      if (i >= height) leds[i] = CRGB::Black;
      else if (i > N_PIXELS - (N_PIXELS / 3)) leds[i] = peakColor;
      else leds[i] = bodyColor;
    }
  
    // Draw peak dot
    if (*peak > 0 && *peak <= N_PIXELS - 1) {
      if (*peak > N_PIXELS - (N_PIXELS / 3)) {
        leds[*peak] = peakColor;
      }
      else {
        leds[*peak] = bodyColor;
      }
    }
  }
  
  dropPeak(channel);

  averageReadings(channel);

  FastLED.show();
}
