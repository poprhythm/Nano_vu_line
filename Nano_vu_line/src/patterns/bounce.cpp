/*
 * Standby: Three balls bouncing under gravity.
 * Each strip has its own balls, kicked up by its own channel's beats.
 */

#include "../common.h"
#include "patterns.h"

// Ball colours: light cyan, light magenta, white (kept in flash)
const uint32_t BALL_COLORS[] PROGMEM = { 0x55FFFF, 0xFF55FF, 0xFFFFFF };

#define NUM_BALLS 3
static const float H0 = 0.5;
static const float BEAT_KICK = 0.9; // Upward velocity (m/s) a beat adds to each ball, a hop of about 3 pixels from rest
static float vImpact0 = sqrt(-2 * -9.81 * H0); // Impact velocity of the ball when it hits the ground if "dropped" from the top of the strip

// Per channel, per ball
static float h[2][NUM_BALLS]; // Heights
static float h0[2][NUM_BALLS]; // Height each ball started its current arc from (0 unless a beat kicked it in mid-air)
static float vImpact[2][NUM_BALLS]; // As time goes on the impact velocity will change, so keep those values
static long tLast[2][NUM_BALLS]; // The clock time of the last ground strike
static bool firstRun[2] = {true, true};

// Coefficient of Restitution (bounce damping) of a ball
static float restitution(int ball) {
  return 0.90 - float(ball) / (NUM_BALLS * NUM_BALLS);
}

static void bounceChannel(uint8_t c) {
  CRGB* leds = channels[c].leds;
  int pos[NUM_BALLS]; // The integer position of the dot on the strip (LED index)

  if (firstRun[c]) {
    for (int i = 0; i < NUM_BALLS; i++) { // Initialize variables
      tLast[c][i] = millis();
      h[c][i] = H0;
      h0[c][i] = 0;
      vImpact[c][i] = vImpact0; // Balls start on the ground and "pop" up at vImpact0
    }
    firstRun[c] = false;
  }

  // On a beat every ball gets an upward kick on top of its current motion, limited so it can't rise past the top of the strip
  bool beat;
  beatSwell(c, beat);
  if (beat) {
    for (int i = 0; i < NUM_BALLS; i++) {
      float vNow = vImpact[c][i] - 9.81 * (millis() - tLast[c][i]) / 1000; // Current upward velocity
      h0[c][i] = h[c][i];
      float vTop = sqrt(2 * 9.81 * max(H0 - h0[c][i], 0.0f)); // Speed that would just reach the top from here
      vImpact[c][i] = min(max(vNow, 0.0f) + BEAT_KICK, vTop);
      tLast[c][i] = millis();
    }
  }

  fill_solid(leds, N_PIXELS, CRGB::Black); // Clear the previous frame's balls

  for (int i = 0; i < NUM_BALLS; i++) {
    float tCycle = millis() - tLast[c][i]; // The time since the last time the ball was on the ground

    // A little kinematics equation calculates positon as a function of time, acceleration (gravity) and intial velocity
    float t = tCycle / 1000;
    h[c][i] = h0[c][i] + 0.5 * -9.81 * t * t + vImpact[c][i] * t;

    if (h[c][i] < 0) {
      // Speed it hits the ground at: the launch speed, unless a beat kicked it in mid-air
      float vHit = (h0[c][i] > 0) ? 9.81 * tCycle / 1000 - vImpact[c][i] : vImpact[c][i];
      h[c][i] = 0; // If the ball crossed the threshold of the "ground," put it back on the ground
      h0[c][i] = 0;
      vImpact[c][i] = restitution(i) * max(vHit, 0.0f); // and recalculate its new upward velocity as it's old velocity * COR
      tLast[c][i] = millis();

      if (vImpact[c][i] < 0.01) vImpact[c][i] = vImpact0; // If the ball is barely moving, "pop" it back up at vImpact0
    }
    pos[i] = constrain((int)(h[c][i] * (N_PIXELS - 1) / H0 + 0.5), 0, N_PIXELS - 1); // Map "h" to a "pos" integer index position on the LED strip
  }

  //Choose color of LEDs, then the "pos" LED on
  for (int i = 0; i < NUM_BALLS; i++) leds[pos[i]] = CRGB(pgm_read_dword(&BALL_COLORS[i]));
}

void bounce() {
  for (uint8_t c = 0; c < N_CHANNELS; c++) bounceChannel(c);
  mirrorIfMono();
}
