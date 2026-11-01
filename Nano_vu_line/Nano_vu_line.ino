// --------------------------------
// -- VU Meter - Scott's version --
// --------------------------------

#include <FastLED.h>
#include <EEPROM.h>
#include <JC_Button.h>
#include <LiquidCrystal_I2C.h>

# define LEFT_OUT_PIN 6             // Left channel data out pin to LEDs [6]
# define RIGHT_OUT_PIN 7            // Right channel data out pin to LEDs [7]
# define LEFT_IN_PIN A0             // Left aux in signal [A0]
# define RIGHT_IN_PIN A7            // Right aux in signal [A7]
# define BTN_PIN 3                  // Push button on this pin [4]
# define DEBOUNCE_MS 20             // Number of ms to debounce the button [20]
# define LONG_PRESS 500             // Number of ms to hold the button to count as long press [500]
# define AUTO_PRESS 2000            // Number of ms to hold the button to toggle auto-cycle mode [2000]
# define N_PIXELS 32                // Number of pixels in each string [18]
# define MAX_MILLIAMPS 2000         // Maximum current to draw [500]
# define COLOR_ORDER GRB            // Colour order of LED strip [GRB]
# define LED_TYPE WS2812B           // LED string type [WS2812B]
# define DC_OFFSET 0                // DC offset in aux signal [0]
# define NOISE 0                    // Noise/hum/interference in aux signal [0]
# define SAMPLES 64                 // Length of buffer for dynamic level adjustment [64]
# define TOP (N_PIXELS + 2)         // Allow dot to go slightly off scale [(N_PIXELS + 2)]
# define PEAK_FALL 5                // Rate of peak falling dot [20]
# define N_PIXELS_HALF (N_PIXELS / 2)
# define IDLE_THRESHOLD 30          // Signal swing (ADC counts) above which we count it as sound; silence reads ~9-13, music 100+ [30]
# define IDLE_TIMEOUT 15            // Seconds of silence before the VU patterns switch to the idle pattern [15]
# define IDLE_BRIGHTNESS 40         // Peak brightness (0-255) of the idle pattern [40]
# define IDLE_MIN_BRIGHTNESS 14     // Brightness (0-255) the idle pattern dips to between pulses [14]
# define IDLE_SWEEP_PERCENT 50      // Speed of the idle dot's sweep as a percentage of the normal sinelon [50]
# define IDLE_PULSE_BPM 8           // Pulses per minute of the idle pattern's brightness [8]
# define PATTERN_TIME 10            // Seconds to show eaach pattern on auto [10]
# define STEREO true                // If true, L&R channels are independent. If false, both L&R outputs display same data from L audio channel [true]
# define N_CHANNELS (STEREO ? 2 : 1) // Number of channels with their own audio input


// Per-channel audio analysis state (index 0 = left, 1 = right)
struct Channel {
  CRGB* leds;                       // LED strip this channel drives
  uint16_t vol[SAMPLES];            // Collection of prior volume samples
  uint8_t volCount;                 // Frame counter for storing past volume data
  uint16_t lvl;                     // Current "dampened" audio level
  uint16_t minLvlAvg;               // For dynamic adjustment of graph low & high
  uint16_t maxLvlAvg;
  uint8_t peak;                     // Peak dot position
  uint8_t dotCount;                 // Frames since the peak dot last fell
};
Channel channels[2];

CRGB ledsLeft[N_PIXELS];
CRGB ledsRight[N_PIXELS];

uint8_t myhue = 0;

// func declarations for light effects
// Bar drawing shared by vu4/vu5/vu6 (declared here since Arduino can't generate prototypes for function pointer parameters)
void paintByPosition(CRGB* leds, bool centered, CRGB (*colorAt)(uint8_t pos, uint8_t numPixels));
void drawVuBar(uint8_t channel, bool centered, bool halfScaleCentered,
               void (*paint)(CRGB* leds, bool centered),
               CRGB (*peakColor)(uint8_t pos, bool centered));
void vu4(bool is_centered, uint8_t channel);
void vu5(bool is_centered, uint8_t channel);
void vu6(bool is_centered, uint8_t channel);
void vu7(bool show_background);
void vu8();
void vu9();
void vu10();
void vu11(uint8_t channel);
void vu12();
void vu13();
void pacifica();
bool beatDetected(uint8_t channel);
uint8_t beatSwell(bool &hit);
void trackPeak(uint8_t channel);
uint16_t takePeak(uint8_t channel);
int applySensitivity(int n);
void balls();
void juggle();
void ripple(boolean show_background);
void sinelon(uint8_t brightness = 255, bool reactToBeats = false, uint8_t speedPercent = 100);
void rainbow(uint8_t rate);

// Names for each light effect pattern, in the order of the switch in runPattern.
// Names starting "VU:" react to audio and fall back to idle mode in silence.
#define PATTERN_NAME_LEN 17         // Longest name (16 chars, the LCD width) plus the terminator
const char patternNames[][PATTERN_NAME_LEN] PROGMEM = {
  "VU: Rainbow",
  "VU: Rainbow Mid",
  "VU: Two Tone",
  "VU: Two Tone Mid",
  "VU: Hue Cycle",
  "VU: Ripple Lt",
  "VU: Shatter",
  "VU: Ocean Waves",
  "VU: Blend",
  "VU: Ripple",
  "VU: Gravimeter",
  "VU: Beat Pulse",
  "VU: Confetti",
  "Sinelon",
  "Bounce",
  "Juggle",
  "Rainbow Fast",
  "Ripple",
  "Rainbow",
  "Pacifica"
};
#define N_PATTERNS ((int)(sizeof(patternNames) / sizeof(patternNames[0])))

bool isVuPattern(int pattern) {
  return strncmp_P("VU:", patternNames[pattern], 3) == 0;
}

// --------------------
// --- Button Stuff ---
// --------------------
uint8_t longPressState = 0;
int buttonPushCounter = 0;
bool autoChangeVisuals = false;
Button modeBtn(BTN_PIN, DEBOUNCE_MS);

// Advance to the next pattern without saving it (auto-cycle would wear out the EEPROM)
void nextPattern() {
  buttonPushCounter = (buttonPushCounter + 1) % N_PATTERNS;
}

void incrementButtonPushCounter() {
  nextPattern();
  EEPROM.update(1, buttonPushCounter);
}

void setAutoChange(bool on) {
  autoChangeVisuals = on;
  EEPROM.update(3, on);
}

int sensitivity = 0;
int sensitivitySetting;
const int sensitivitySettings[] = {
  600, 680, 712                     // ascending, so a long press steps low -> high
};
#define N_SENSITIVITIES ((int)(sizeof(sensitivitySettings) / sizeof(sensitivitySettings[0])))
const int minSense = sensitivitySettings[0];
const int maxSense = sensitivitySettings[N_SENSITIVITIES - 1];

void incrementSensitivitySetting() {
  sensitivitySetting = (sensitivitySetting + 1) % N_SENSITIVITIES;
  EEPROM.update(2, sensitivitySetting);
}

// LCD Display - set the LCD address to 0x27, if new version please use 0x3F instead.
LiquidCrystal_I2C lcd(0x27, 16, 2);

int displayedPattern = -1;
bool displayedAuto = false;

void setup() {
  delay(1000); // power-up safety delay
  
  // Reset EEPROM settings.
  //EEPROM.write(1, 0);
  //EEPROM.write(2, 0);

  analogReference(INTERNAL);

  lcd.init();  //initialize the lcd
  lcd.backlight();  //open the backlight

  FastLED.addLeds < LED_TYPE, LEFT_OUT_PIN, COLOR_ORDER > (ledsLeft, N_PIXELS).setCorrection(TypicalLEDStrip);
  FastLED.addLeds < LED_TYPE, RIGHT_OUT_PIN, COLOR_ORDER > (ledsRight, N_PIXELS).setCorrection(TypicalLEDStrip);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, MAX_MILLIAMPS);

  channels[0].leds = ledsLeft;
  channels[1].leds = ledsRight;
  channels[0].maxLvlAvg = channels[1].maxLvlAvg = 512;

  modeBtn.begin();

  buttonPushCounter = 0;
  buttonPushCounter = (int)EEPROM.read(1); // load previous setting
  if (buttonPushCounter < 0 || buttonPushCounter >= N_PATTERNS) buttonPushCounter = 0; // blank/corrupt EEPROM

  sensitivitySetting = 0;
  sensitivitySetting = (int)EEPROM.read(2); // load previous setting
  if (sensitivitySetting < 0 || sensitivitySetting >= N_SENSITIVITIES) sensitivitySetting = 0; // blank/corrupt EEPROM

  autoChangeVisuals = (EEPROM.read(3) == 1); // blank EEPROM reads 255, so defaults to off
}

void loop() {
  handleInput();
  updateIdle();
  EVERY_N_MILLISECONDS(10) {
    myhue++;                          // Shared slowly cycling hue for the standby patterns
  }
  runPattern();
  FastLED.show();
  updateDisplay();
}

// Read the button: short press = next pattern, long press = next sensitivity setting,
// very long press = toggle auto-cycle mode
void handleInput() {
  modeBtn.read(); 
  switch (longPressState) {
    case 0:                
      if (modeBtn.wasReleased()) {
        incrementButtonPushCounter();
        setAutoChange(false);
      }
      else if (modeBtn.pressedFor(LONG_PRESS))
      {
        longPressState = 1;
      } 
      break;
    
    case 1: // Held past LONG_PRESS: releasing now steps sensitivity, holding on toggles auto
      if (modeBtn.pressedFor(AUTO_PRESS)) {
        setAutoChange(!autoChangeVisuals);
        longPressState = 2;
      }
      else if (modeBtn.wasReleased()) {
        incrementSensitivitySetting();
        longPressState = 0;
      }
      break;

    case 2: // Auto toggled; wait for the release
      if (modeBtn.wasReleased()) longPressState = 0;
      break;
  }
  // Switch pattern if on auto
  if(autoChangeVisuals){
    EVERY_N_SECONDS(PATTERN_TIME) { 
      nextPattern();
    }
  }
}

// Watch both inputs for sound; idle is set after IDLE_TIMEOUT seconds of silence.
// Sound is the swing (max - min) over 100 ms windows, so a DC offset on the input doesn't count.
bool idle = false;
void updateIdle() {
  static uint16_t lo[2] = {1023, 1023};
  static uint16_t hi[2] = {0, 0};
  static uint8_t loudWindows = 0;       // Consecutive windows with sound
  static uint32_t lastSound = millis();

  for (uint8_t ch = 0; ch < 2; ch++) {
    uint16_t v = analogRead(ch == 0 ? LEFT_IN_PIN : RIGHT_IN_PIN);
    lo[ch] = min(lo[ch], v);
    hi[ch] = max(hi[ch], v);
  }

  EVERY_N_MILLISECONDS(100) {
    uint16_t swingL = hi[0] - lo[0];
    uint16_t swingR = hi[1] - lo[1];
    lo[0] = lo[1] = 1023;
    hi[0] = hi[1] = 0;
    bool loud = max(swingL, swingR) > IDLE_THRESHOLD;
    loudWindows = loud ? min(loudWindows + 1, 255) : 0;
    // Staying awake takes any sound, but waking from idle takes 3 windows so a pop doesn't end it
    if (loud && (!idle || loudWindows >= 3)) lastSound = millis();
  }

  idle = (millis() - lastSound) >= (uint32_t)IDLE_TIMEOUT * 1000UL;
}

// Draw a per-channel pattern: both channels if STEREO, otherwise mirror the left one
void forChannels(void (*draw)(uint8_t)) {
  for (uint8_t c = 0; c < N_CHANNELS; c++) draw(c);
  mirrorIfMono();
}

// Run selected pattern
void runPattern() {
  if (idle && isVuPattern(buttonPushCounter)) {
    // Phase offset 192 starts each pulse at the minimum, rises to IDLE_BRIGHTNESS and falls back
    sinelon(beatsin8(IDLE_PULSE_BPM, IDLE_MIN_BRIGHTNESS, IDLE_BRIGHTNESS, 0, 192), false, IDLE_SWEEP_PERCENT);
    return;
  }
  switch (buttonPushCounter) {
    case 0:
      forChannels([](uint8_t ch) { vu4(false, ch); });
      break;
  
    case 1:
      forChannels([](uint8_t ch) { vu4(true, ch); });
      break;
  
    case 2:
      forChannels([](uint8_t ch) { vu5(false, ch); });
      break;
  
    case 3:
      forChannels([](uint8_t ch) { vu5(true, ch); });
      break;
  
    case 4:
      forChannels([](uint8_t ch) { vu6(false, ch); });
      break;
      
    case 5:
      vu7(true);
      copyLeftToRight();
      break;
  
    case 6:
      vu8();
      copyLeftToRight();
      break;
  
    case 7:
      vu9();
      break;
  
    case 8:
      vu10();
      break;
    
    case 9:
      vu7(false);
      copyLeftToRight();
      break;
  
    case 10:
      forChannels(vu11);
      break;

    case 11:
      vu12();
      break;

    case 12:
      vu13();
      break;

    case 13:
      sinelon(255, true);
      break;
  
    case 14:
      balls();
      break;
  
    case 15:
      juggle();
      break;
  
    case 16:
      rainbow(10);
      break;
  
    case 17:
      ripple(true);
      break;
  
    case 18:
      rainbow(1);
      break;

    case 19:
      pacifica();
      break;
  }
}

// Redraw the LCD when the pattern or sensitivity changes
void updateDisplay() {
  if (displayedPattern == buttonPushCounter
        && displayedAuto == autoChangeVisuals
        && sensitivity == sensitivitySettings[sensitivitySetting])
    return;

  displayedPattern = buttonPushCounter;
  displayedAuto = autoChangeVisuals;
  sensitivity = sensitivitySettings[sensitivitySetting];

  // Get the pattern name out of the progmem
  char name[17];
  strcpy_P(name, patternNames[displayedPattern]);

  // Each row is built as a full 16 chars so we can overwrite without clearing the LCD
  char row[17];
  row[16] = 0;

  // Row 1: pattern name, centered
  memset(row, ' ', 16);
  memcpy(row + (16 - strlen(name)) / 2, name, strlen(name));
  if(autoChangeVisuals) row[0] = '@';
  lcd.setCursor(0, 0);
  lcd.print(row);

  // Row 2: sensitivity bar
  int numBars = (int)((sensitivity - minSense) / (float)(maxSense - minSense) * 10.0) + 1;
  numBars = constrain(numBars, 0, 16 - 5);

  memset(row, ' ', 16);
  memcpy(row, "Sens:", 5);
  memset(row + 5, 255, numBars); // 255 = block character
  lcd.setCursor(0, 1);
  lcd.print(row);
}

// ------------------
// -- VU functions --
// ------------------

// Scale level into 0..TOP; guards against level below min and an empty/inverted range
uint16_t barHeight(uint16_t lvl, uint16_t minLvl, uint16_t maxLvl) {
  if (lvl <= minLvl || maxLvl <= minLvl) return 0;
  return min((long)TOP * (lvl - minLvl) / (long)(maxLvl - minLvl), (long)TOP);
}

uint16_t auxReading(uint8_t channel) {

  Channel &c = channels[channel];
  int n = auxRead(channel);

  c.lvl = ((c.lvl * 15) + n) >> 4; // "Dampened" reading else looks twitchy (>>4 is divide by 16)
  c.vol[c.volCount] = ((long)n * (1023 - sensitivity)) >> 9; // Save sample for dynamic leveling
  c.volCount = (c.volCount + 1) % SAMPLES;

  // Calculate bar height based on dynamic min/max levels (fixed point):
  return barHeight(c.lvl, c.minLvlAvg, c.maxLvlAvg);
}

int auxRead(uint8_t channel) {
  int n;
  if(channel == 0)
    n = analogRead(LEFT_IN_PIN); // Raw reading from left line in
  else
    n = analogRead(RIGHT_IN_PIN);
 
  n = abs(n - 512 - DC_OFFSET); // Center on zero
  n = (n <= NOISE) ? 0 : (n - NOISE); // Remove noise/hum

  return n;
}

void copyLeftToRight() {
  for (uint8_t i = 0; i < N_PIXELS; i++) {
    ledsRight[i] = ledsLeft[i];
  }
}

// After drawing the left strip: if not STEREO, show the same on the right
void mirrorIfMono() {
  if (!STEREO) copyLeftToRight();
}

// Add a colour to the pixels either side of pos on the left strip (clipped at the ends)
void addGlow(uint8_t pos, CRGB color) {
  if (pos > 0) ledsLeft[pos - 1] += color;
  if (pos < N_PIXELS - 1) ledsLeft[pos + 1] += color;
}

// Keep the channel's peak dot at the highest level seen
void raisePeak(uint8_t channel, uint16_t level) {
  Channel &c = channels[channel];
  if (level > c.peak) c.peak = level;
}

// Light pixel i mirrored out from the middle of the strip (for the "centered" patterns)
void setMirrored(CRGB* leds, uint8_t i, CRGB color) {
  leds[N_PIXELS_HALF - i - 1] = color;
  leds[N_PIXELS_HALF + i] = color;
}

// Scale a raw level by the sensitivity setting (higher = more sensitive)
int applySensitivity(int n) {
  return ((long)n * sensitivity) >> 9;
}

// Raw reading scaled by the sensitivity setting
int scaledAux(uint8_t channel) {
  return applySensitivity(auxRead(channel));
}

// Running peak of the raw level per channel, for patterns that react on a short timer
// (an AC signal crosses zero, so single samples under-read). Call trackPeak every frame
// and takePeak when the timer fires; takePeak resets it. Only one pattern should use
// this at a time.
uint16_t peaks[2];

void trackPeak(uint8_t channel) {
  uint16_t level = auxRead(channel);   // max() is a macro, so read the ADC once up front
  if (level > peaks[channel]) peaks[channel] = level;
}

uint16_t takePeak(uint8_t channel) {
  uint16_t peak = peaks[channel];
  peaks[channel] = 0;
  return peak;
}

/*
 * Function for dropping the peak
 */
void dropPeak(uint8_t channel) {
  Channel &c = channels[channel];
  if(++c.dotCount >= PEAK_FALL) { //fall rate
    if(c.peak > 0) c.peak--;
    c.dotCount = 0;
  }
}

/*
 * Function for averaging the sample readings
 */
void averageReadings(uint8_t channel) {

  Channel &c = channels[channel];
  uint16_t minLvl, maxLvl;

  // minLvl and maxLvl indicate the volume range over prior frames, used
  // for vertically scaling the output graph (so it looks interesting
  // regardless of volume level).  If they're too close together though
  // (e.g. at very low volume levels) the graph becomes super coarse
  // and 'jumpy'...so keep some minimum distance between them (this
  // also lets the graph go to zero when no sound is playing):
  minLvl = maxLvl = c.vol[0];
  for (int i = 1; i < SAMPLES; i++) {
    if (c.vol[i] < minLvl) minLvl = c.vol[i];
    else if (c.vol[i] > maxLvl) maxLvl = c.vol[i];
  }
  if ((maxLvl - minLvl) < TOP) maxLvl = 10;

  c.minLvlAvg = (c.minLvlAvg * 63 + minLvl) >> 6; // Dampen min/max levels
  c.maxLvlAvg = (c.maxLvlAvg * 63 + maxLvl) >> 6; // (fake rolling average)
}
