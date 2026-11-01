// --------------------------------
// -- VU Meter - Scott's version --
// --------------------------------

#include <FastLED.h>
#include <EEPROM.h>
#include <JC_Button.h>
#include <LiquidCrystal_I2C.h>

#include "config.h"
#include "src/common.h"
#include "src/bar_draw.h"


// func declarations for light effects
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
