/*
 * Standby: Rainbow cycling around in clockwise direction
 */

void rainbow(uint8_t rate) {
  static uint8_t leftHue = 0;
  static uint8_t rightHue = 0;


  fill_rainbow(ledsLeft, N_PIXELS, leftHue, 7);
  fill_rainbow(ledsRight, N_PIXELS, rightHue, 7);


  int auxL = auxRead(0);
  int auxR = auxRead(1);
  float leftIntensity = 2.0 - (auxL / 128.0);
  float rightIntensity = 2.0 - (auxR / 128.0);
  for( int i = 0 ; i < N_PIXELS ; i++ )
     napplyGamma_video(ledsLeft[i], leftIntensity);
  for( int i = 0 ; i < N_PIXELS ; i++ )
     napplyGamma_video(ledsRight[i], rightIntensity);

  EVERY_N_MILLISECONDS(20) {
    leftHue = (leftHue + rate) % 255;
    rightHue = (rightHue - rate) % 255;
  }
   
  FastLED.show();
}
