/*
 * Standby: Three balls bouncing under gravity
 */

#include "../common.h"
#include "patterns.h"

// Ball colours: light cyan, light magenta, white (kept in flash)
const uint32_t BALL_COLORS[] PROGMEM = { 0x55FFFF, 0xFF55FF, 0xFFFFFF };

void bounce() {

  const float H0 = 0.5;
  const int NUM_BALLS = 3;
  const float BEAT_KICK = 0.9; // Upward velocity (m/s) a beat adds to each ball, a hop of about 3 pixels from rest
  static float h[NUM_BALLS]; // An array of heights
  static float h0[NUM_BALLS]; // Height each ball started its current arc from (0 unless a beat kicked it in mid-air)
  static float vImpact0 = sqrt(-2 * -9.81 * H0); // Impact velocity of the ball when it hits the ground if "dropped" from the top of the strip
  static float vImpact[NUM_BALLS]; // As time goes on the impact velocity will change, so make an array to store those values
  static float tCycle[NUM_BALLS]; // The time since the last time the ball struck the ground
  static int pos[NUM_BALLS]; // The integer position of the dot on the strip (LED index)
  static long tLast[NUM_BALLS]; // The clock time of the last ground strike
  static float COR[NUM_BALLS]; // Coefficient of Restitution (bounce damping)
  static bool firstRun = true;

  if (firstRun) {
    for (int i = 0; i < NUM_BALLS; i++) { // Initialize variables
      tLast[i] = millis();
      h[i] = H0;
      h0[i] = 0;
      pos[i] = 0; // Balls start on the ground
      vImpact[i] = vImpact0; // And "pop" up at vImpact0
      tCycle[i] = 0;
      COR[i] = 0.90 - float(i) / pow(NUM_BALLS, 2);
    }
    firstRun = false;
  }

  // On a beat every ball gets an upward kick on top of its current motion, limited so it can't rise past the top of the strip
  bool beat;
  beatSwell(beat);
  if (beat) {
    for (int i = 0; i < NUM_BALLS; i++) {
      float vNow = vImpact[i] - 9.81 * (millis() - tLast[i]) / 1000; // Current upward velocity
      h0[i] = h[i];
      float vTop = sqrt(2 * 9.81 * max(H0 - h0[i], 0.0f)); // Speed that would just reach the top from here
      vImpact[i] = min(max(vNow, 0.0f) + BEAT_KICK, vTop);
      tLast[i] = millis();
    }
  }

  fill_solid(ledsLeft, N_PIXELS, CRGB::Black); // Clear the previous frame's balls

  for (int i = 0; i < NUM_BALLS; i++) {
    tCycle[i] = millis() - tLast[i]; // Calculate the time since the last time the ball was on the ground

    // A little kinematics equation calculates positon as a function of time, acceleration (gravity) and intial velocity
    h[i] = h0[i] + 0.5 * -9.81 * pow(tCycle[i] / 1000, 2.0) + vImpact[i] * tCycle[i] / 1000;

    if (h[i] < 0) {
      // Speed it hits the ground at: the launch speed, unless a beat kicked it in mid-air
      float vHit = (h0[i] > 0) ? 9.81 * tCycle[i] / 1000 - vImpact[i] : vImpact[i];
      h[i] = 0; // If the ball crossed the threshold of the "ground," put it back on the ground
      h0[i] = 0;
      vImpact[i] = COR[i] * max(vHit, 0.0f); // and recalculate its new upward velocity as it's old velocity * COR
      tLast[i] = millis();

      if (vImpact[i] < 0.01) vImpact[i] = vImpact0; // If the ball is barely moving, "pop" it back up at vImpact0
    }
    pos[i] = constrain(round(h[i] * (N_PIXELS - 1) / H0), 0, N_PIXELS - 1); // Map "h" to a "pos" integer index position on the LED strip
  }

  //Choose color of LEDs, then the "pos" LED on
  for (int i = 0; i < NUM_BALLS; i++) ledsLeft[pos[i]] = CRGB(pgm_read_dword(&BALL_COLORS[i]));

  copyLeftToRight();
}
