/*
 * VU: Rainbow from bottom or middle, green through purple
 */

void vu4(bool is_centered, uint8_t channel) {
  
  Channel &ch = channels[channel];
  CRGB* leds = ch.leds;
  uint8_t i = 0;
  uint16_t height = auxReading(channel);
  
  // Draw vu meter part
  fill_solid(leds, N_PIXELS, CRGB::Black);
  if(is_centered) {
    
    // Fill with colour gradient
    fill_gradient(leds, N_PIXELS_HALF  , CHSV(96, 255, 255), N_PIXELS - 1, CHSV(224, 255, 255),SHORTEST_HUES);
    fill_gradient(leds, N_PIXELS_HALF-1, CHSV(96, 255, 255), 0, CHSV(224, 255, 255),LONGEST_HUES);
    
    // Black out ends
    for (i = 0; i < N_PIXELS; i++) {
      uint8_t numBlack = (N_PIXELS - min(height, N_PIXELS-1)) / 2;
      if(i <= numBlack -1 || i >= N_PIXELS - numBlack) leds[i] = CRGB::Black;
    }
    
    // Draw peak dot  
    raisePeak(channel, height/2); // Keep 'peak' dot at top

    if(ch.peak > 0 && ch.peak <= N_PIXELS_HALF-1)
      setMirrored(leds, ch.peak, CHSV(rainbowHue2(ch.peak, N_PIXELS_HALF),255,255));
  } 
  
  else {
    // Fill with color gradient
    fill_gradient(leds, 0, CHSV(96, 255, 255), N_PIXELS - 1, CHSV(224, 255, 255),SHORTEST_HUES);
    
    //Black out end
    for (i = 0; i < N_PIXELS; i++) {
      if(i >= height) leds[i] = CRGB::Black;
    }
    
    // Draw peak dot  
    raisePeak(channel, height); // Keep 'peak' dot at top
      
    if(ch.peak > 0 && ch.peak <= N_PIXELS-1)
      leds[ch.peak] = CHSV(rainbowHue2(ch.peak, N_PIXELS), 255, 255); // Set peak colour correctly
  }

  dropPeak(channel);
  averageReadings(channel);
}

uint8_t rainbowHue2(uint8_t pixel, uint8_t num_pixels) {
  uint8_t hue = 96 - pixel * (145 / num_pixels);
  return hue;
}
