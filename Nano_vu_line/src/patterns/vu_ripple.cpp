/*
 * VU: Ripple (mono) with or without background
 */

#include "../common.h"
#include "patterns.h"
 
static int rippleStep = -1;
static int peakspersec = 0;
static int peakcount = 0;
static unsigned int sampleavg;
static uint8_t rippleHue = 0;
static uint8_t bgcol = 0;

static void soundmems();
static void ripple3(bool show_background);

void vuRipple(boolean show_background) {
  
  EVERY_MS(1000) {
    peakspersec = peakcount; // Count the peaks per second. This value will become the foreground rippleHue.
    peakcount = 0; // Reset the counter every second.
  }

  soundmems();

  EVERY_MS(20) {
    ripple3(show_background);
  }
  
}

static void soundmems() {
  
  static uint16_t sampleSum;            // 64 x the running average of the level
  static unsigned long oldtime;
  unsigned long newtime = millis();
  unsigned int sample = scaledAux(0);
  
  sampleSum += sample - (sampleSum >> 6); // Running average over about the last 64 frames
  sampleavg = sampleSum >> 6;

  if ((sample > (sampleavg + map(sensitivity, 0, 1023, 200, 0))) && (newtime > (oldtime + 100))) { // Check for a peak, which is map(sensitivity) > the average, but wait at least 100ms for another.
    rippleStep = -1;
    peakcount++;
    oldtime = newtime;
  }
}

static void ripple3(bool show_background) {

  const uint8_t MAX_STEPS = 16;
  static int center = 0;
  
  if(show_background) {
    for (int i = 0; i < N_PIXELS; i++) {
      ledsLeft[i] = CHSV(bgcol, 255, constrain(sampleavg + map(sensitivity, 0, 1023, 0, 100), 0, 255)); // Set the background colour.
    }
  } else {
    fadeToBlackBy(ledsLeft, N_PIXELS, 64);
  }

  switch (rippleStep) {

  case -1: // Initialize ripple variables.
    center = random8(N_PIXELS);
    rippleHue = (peakspersec * 10) % 255; // More peaks/s = higher the hue colour.
    rippleStep = 0;
    bgcol = bgcol + 8;
    break;

  case 0:
    ledsLeft[center] = CHSV(rippleHue, 255, 255); // Display the first pixel of the ripple.
    rippleStep++;
    break;

  case MAX_STEPS: // At the end of the ripples.
    break;

  default: // Middle of the ripples.
    ledsLeft[wrap(center + rippleStep)] += CHSV(rippleHue, 255, 255 / rippleStep * 2);
    ledsLeft[wrap(center - rippleStep)] += CHSV(rippleHue, 255, 255 / rippleStep * 2);
    rippleStep++; // Next step.
    break;
  }
}
