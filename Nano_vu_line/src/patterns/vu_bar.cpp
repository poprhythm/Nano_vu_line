/*
 * VU: Level bar - one configurable bar behind Rainbow, Two Tone, Hue Cycle and Gravimeter.
 * A style picks the colours, whether the bar grows from the bottom or the middle, and how the
 * peak dot behaves.
 */

#include "../common.h"
#include "patterns.h"

// ---- Colour schemes ----

// A scheme paints the whole bar (it is cut off to the level afterwards) and colours the peak dot
struct Scheme {
  void (*paint)(CRGB* leds, bool centered);
  CRGB (*peakColor)(uint8_t pos, bool centered);
  bool halfScaleCentered;               // When centered, reach full width at full volume instead of half volume
  // A constructor, not an aggregate: the compiler would otherwise keep each scheme as a constant in RAM
  Scheme(void (*p)(CRGB*, bool), CRGB (*pc)(uint8_t, bool), bool half)
    : paint(p), peakColor(pc), halfScaleCentered(half) {}
};

// Set one bar pixel: pos counts up from the bottom, or out from the middle when centered
static void setBarPixel(CRGB* leds, uint8_t pos, bool centered, CRGB color) {
  if (centered) setMirrored(leds, pos, color);
  else leds[pos] = color;
}

// Paint every pixel of a bar from a colour per position
static void paintByPosition(CRGB* leds, bool centered, CRGB (*colorAt)(uint8_t pos, uint8_t numPixels)) {
  uint8_t n = centered ? N_PIXELS_HALF : N_PIXELS;
  for (uint8_t i = 0; i < n; i++) {
    setBarPixel(leds, i, centered, colorAt(i, n));
  }
}

// Rainbow: green through purple
static uint8_t rainbowHue(uint8_t pixel, uint8_t num_pixels) {
  uint8_t hue = 96 - pixel * (145 / num_pixels);
  return hue;
}

static void rainbowPaint(CRGB* leds, bool centered) {
  if (centered) {
    // The two halves blend the long and short way round the colour wheel
    fill_gradient(leds, N_PIXELS_HALF  , CHSV(96, 255, 255), N_PIXELS - 1, CHSV(224, 255, 255),SHORTEST_HUES);
    fill_gradient(leds, N_PIXELS_HALF-1, CHSV(96, 255, 255), 0, CHSV(224, 255, 255),LONGEST_HUES);
  } else {
    fill_gradient(leds, 0, CHSV(96, 255, 255), N_PIXELS - 1, CHSV(224, 255, 255),SHORTEST_HUES);
  }
}

static CRGB rainbowPeakColor(uint8_t pos, bool centered) {
  return CHSV(rainbowHue(pos, centered ? N_PIXELS_HALF : N_PIXELS), 255, 255);
}

// Two tone: blue with a purple top third (of the strip, or of each half when centered)
static CRGB twoToneColor(uint8_t i, uint8_t numPixels) {
  return (i > numPixels - (numPixels / 3)) ? CRGB(CRGB::MediumPurple) : CRGB(CRGB::MediumBlue);
}

static void twoTonePaint(CRGB* leds, bool centered) {
  paintByPosition(leds, centered, twoToneColor);
}

static CRGB twoTonePeakColor(uint8_t pos, bool centered) {
  return twoToneColor(pos, centered ? N_PIXELS_HALF : N_PIXELS);
}

// Hue cycle: a rainbow whose starting hue drifts over time
static uint8_t hueOffset = 30;

static CRGB hueCycleColor(uint8_t pos, uint8_t numPixels) {
  return CHSV(hueOffset + (10 * pos), 255, 255);
}

static void hueCyclePaint(CRGB* leds, bool centered) {
  paintByPosition(leds, centered, hueCycleColor);
}

static CRGB hueCyclePeakColor(uint8_t pos, bool centered) {
  return CHSV(hueOffset, 255, 255);
}

// Blue to red: a dim bar with a white peak dot
static CRGB blueRedColor(uint8_t pos, uint8_t numPixels) {
  return CHSV(160 - pos * 160 / numPixels, 255, 110);   // Blue (160) at the bottom to red (0) at the top
}

static void blueRedPaint(CRGB* leds, bool centered) {
  paintByPosition(leds, centered, blueRedColor);
}

static CRGB whitePeakColor(uint8_t pos, bool centered) {
  return CRGB::White;
}

static Scheme schemeFor(BarColors colors) {
  switch (colors) {
    case BAR_RAINBOW:   return Scheme(rainbowPaint, rainbowPeakColor, true);
    case BAR_TWO_TONE:  return Scheme(twoTonePaint, twoTonePeakColor, false);
    case BAR_HUE_CYCLE: return Scheme(hueCyclePaint, hueCyclePeakColor, false);
    default:            return Scheme(blueRedPaint, whitePeakColor, false);
  }
}

// ---- Gravity peak ----

// The bar pushes the dot up; otherwise it falls under gravity and bounces. Returns its position
// in pixels (clamped to the last of the n positions).
static uint8_t updateGravityPeak(uint8_t channel, uint16_t level, uint8_t n) {

  const int16_t GRAVITY = 4;            // Per 10 ms tick, in 1/256 pixel units
  static int16_t pos[2];                // Dot height, in 1/256 pixels
  static int16_t vel[2];
  static uint32_t lastMs[2];

  // Step the physics in fixed 10 ms ticks so the fall doesn't depend on the frame rate
  uint32_t elapsed = (millis() - lastMs[channel]) / 10;
  lastMs[channel] += elapsed * 10;
  for (uint8_t t = 0; t < min(elapsed, 10UL); t++) {
    vel[channel] -= GRAVITY;
    pos[channel] += vel[channel];
    if (pos[channel] <= 0) {
      pos[channel] = 0;
      vel[channel] = -vel[channel] * 3 / 5; // Bounce, losing some energy
    }
  }

  if ((int16_t)(level * 256) >= pos[channel]) {
    pos[channel] = level * 256;
    vel[channel] = 0;
  }

  return min(pos[channel] >> 8, n - 1);
}

// ---- The bar ----

void vuBar(uint8_t channel, BarStyle style) {

  Scheme scheme = schemeFor(style.colors);
  bool centered = style.centered;

  if (style.colors == BAR_HUE_CYCLE) {
    EVERY_MS(10) {hueOffset++;}
  }

  Channel &ch = channels[channel];
  CRGB* leds = ch.leds;
  uint16_t height = auxReading(channel);
  uint8_t n = centered ? N_PIXELS_HALF : N_PIXELS;  // Positions in the bar

  uint8_t lit;                          // Positions lit, from the bottom or each side of the middle
  uint16_t peakLevel;
  if (!centered) {
    lit = min(height, N_PIXELS);
    peakLevel = height;
  } else if (scheme.halfScaleCentered) {
    lit = (min(height, N_PIXELS - 1) + 1) / 2;
    peakLevel = height / 2;
  } else {
    lit = min(height, N_PIXELS_HALF);
    peakLevel = height;
  }

  scheme.paint(leds, centered);
  for (uint8_t i = lit; i < n; i++) {
    setBarPixel(leds, i, centered, CRGB::Black);
  }

  // Peak dot
  if (style.peak == PEAK_GRAVITY) {
    uint8_t dot = updateGravityPeak(channel, peakLevel, n);
    setBarPixel(leds, dot, centered, scheme.peakColor(dot, centered));
  } else {
    raisePeak(channel, peakLevel); // Keep 'peak' dot at top
    if (ch.peak > 0 && ch.peak <= n - 1)
      setBarPixel(leds, ch.peak, centered, scheme.peakColor(ch.peak, centered));
    dropPeak(channel);
  }

  averageReadings(channel);
}
