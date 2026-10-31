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
# define PATTERN_TIME 10            // Seconds to show eaach pattern on auto [10]
# define STEREO true                // If true, L&R channels are independent. If false, both L&R outputs display same data from L audio channel [true]


uint8_t volCountLeft = 0;           // Frame counter for storing past volume data
uint16_t volLeft[SAMPLES];          // Collection of prior volume samples
uint16_t lvlLeft = 0;               // Current "dampened" audio level
uint16_t minLvlAvgLeft = 0;         // For dynamic adjustment of graph low & high
uint16_t maxLvlAvgLeft = 512;

uint8_t volCountRight = 0;          // Frame counter for storing past volume data
uint16_t volRight[SAMPLES];         // Collection of prior volume samples
uint16_t lvlRight = 0;              // Current "dampened" audio level
uint16_t minLvlAvgRight = 0;        // For dynamic adjustment of graph low & high
uint16_t maxLvlAvgRight = 512;

CRGB ledsLeft[N_PIXELS];
CRGB ledsRight[N_PIXELS];

uint8_t myhue = 0;

// func declarations for light effects
void vu4(bool is_centered, uint8_t channel);
void vu5(bool is_centered, uint8_t channel, uint32_t peakColor, uint32_t bodyColor);
void vu6(bool is_centered, uint8_t channel);
void vu7(bool show_background);
void vu8();
void vu9();
void vu10();
void balls();
//void fire();
void juggle();
void ripple(boolean show_background);
void sinelon();
void rainbow(uint8_t rate);

// names for each light effect pattern
const char patternName_0 [] PROGMEM = "VU: Rainbow";
const char patternName_1 [] PROGMEM = "VU: Rainbow Mid";
const char patternName_2 [] PROGMEM = "VU: Two Tone";
const char patternName_3 [] PROGMEM = "VU: Two Tone Mid";
const char patternName_4 [] PROGMEM = "VU: Hue Cycle";
const char patternName_5 [] PROGMEM = "VU: Ripple Lt";
const char patternName_6 [] PROGMEM = "VU: Shatter";
const char patternName_7 [] PROGMEM = "VU: Ocean Waves";
const char patternName_8 [] PROGMEM = "VU: Blend";
const char patternName_9 [] PROGMEM = "VU: Ripple";
const char patternName_10[] PROGMEM = "Sinelon";
const char patternName_11[] PROGMEM = "Bounce";
const char patternName_12[] PROGMEM = "Juggle";
const char patternName_13[] PROGMEM = "Rainbow Fast";
const char patternName_14[] PROGMEM = "Ripple";
const char patternName_15[] PROGMEM = "Rainbow";

// store them in a pattern
const char *const patternNames[] PROGMEM = {
  patternName_0, patternName_1, patternName_2, patternName_3,
  patternName_4, patternName_5, patternName_6, patternName_7,
  patternName_8, patternName_9, patternName_10, patternName_11,
  patternName_12, patternName_13, patternName_14, patternName_15
};

// --------------------
// --- Button Stuff ---
// --------------------
uint8_t longPressState = 0;
int buttonPushCounter = 0;
bool autoChangeVisuals = false;
Button modeBtn(BTN_PIN, DEBOUNCE_MS);

void incrementButtonPushCounter() {
  buttonPushCounter = (buttonPushCounter + 1) %16;
  EEPROM.update(1, buttonPushCounter);
}

int sensitivity = 0;
int sensitivitySetting;
const int sensitivitySettings[] = {
  680, 600, 712
};
int minSense = 600;
int maxSense = 712;

void incrementSensitivitySetting() {
  sensitivitySetting = (sensitivitySetting + 1) % 3;
  EEPROM.update(2, sensitivitySetting);
}

// LCD Display - set the LCD address to 0x27, if new version please use 0x3F instead.
LiquidCrystal_I2C lcd(0x27, 16, 2);

int displayedPattern = -1;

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

  modeBtn.begin();
  Serial.begin(57600);

  buttonPushCounter = 0;
  buttonPushCounter = (int)EEPROM.read(1); // load previous setting
  if (buttonPushCounter < 0 || buttonPushCounter >= 16) buttonPushCounter = 0; // blank/corrupt EEPROM

  sensitivitySetting = 0;
  sensitivitySetting = (int)EEPROM.read(2); // load previous setting
  if (sensitivitySetting < 0 || sensitivitySetting >= 3) sensitivitySetting = 0; // blank/corrupt EEPROM

//  Serial.print("Starting pattern ");
//  Serial.println(buttonPushCounter);
}

void loop() {
  
  // Read button
  modeBtn.read(); 
  switch (longPressState) {
    case 0:                
      if (modeBtn.wasReleased()) {
        // Serial.print("Short press, ptrn ");
        // Serial.println(buttonPushCounter);
        incrementButtonPushCounter();
        autoChangeVisuals = false;
      }
      else if (modeBtn.pressedFor(LONG_PRESS))
      {
        longPressState = 1;
        incrementSensitivitySetting();
      } 
      break;
    
    case 1:
      if (modeBtn.wasReleased()) {
        longPressState = 0;
        // Serial.print("Long press, auto, ptrn ");
        // Serial.println(buttonPushCounter);
        //autoChangeVisuals = true;
      }
     break;
  }
  // Switch pattern if on auto
  if(autoChangeVisuals){
    EVERY_N_SECONDS(PATTERN_TIME) { 
      incrementButtonPushCounter();
      // Serial.print("Auto, ptrn ");
      // Serial.println(buttonPushCounter); 
    }
  }

  // Run selected pattern
  switch (buttonPushCounter) {
    case 0:
      vu4(false, 0);
      if (STEREO) vu4(false, 1);
      else copyLeftToRight();
      break;
  
    case 1:
      vu4(true, 0);
      if (STEREO) vu4(true, 1);
      else copyLeftToRight();
      break;
  
    case 2:
      vu5(false, 0, CRGB::MediumPurple, CRGB::MediumBlue);
      if (STEREO) vu5(false, 1, CRGB::MediumPurple, CRGB::MediumBlue);
      else copyLeftToRight();
      break;
  
    case 3:
      vu5(true, 0, CRGB::MediumPurple, CRGB::MediumBlue);
      if (STEREO) vu5(true, 1, CRGB::MediumPurple, CRGB::MediumBlue);
      else copyLeftToRight();
      break;
  
    case 4:
      vu6(false, 0);
      if (STEREO) vu6(false, 1);
      else copyLeftToRight();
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
      sinelon();
      break;
  
    case 11:
      balls();
      break;
  
    case 12:
      juggle();
      break;
  
    case 13:
      //fire();
      rainbow(10);
      break;
  
    case 14:
      ripple(true);
      break;
  
    case 15:
      rainbow(1);
      break;
  }

  FastLED.show();
  

  if (displayedPattern != buttonPushCounter
        || sensitivity != sensitivitySettings[sensitivitySetting])
  {
    displayedPattern = buttonPushCounter;
    sensitivity = sensitivitySettings[sensitivitySetting];
              
    char strBuf[17];
    // Get the pattern name out of the progmem
    strcpy_P(strBuf, (char *)pgm_read_word(&(patternNames[displayedPattern])));

    // center offset
    int offset = (16 - strlen(strBuf)) / 2;

    lcd.clear();
    lcd.setCursor(offset, 0);
    lcd.print(strBuf);

    int numBars = (int)((sensitivity - minSense) / (float)(maxSense - minSense) * 10.0) + 1;
    Serial.println(numBars);

    lcd.setCursor(0,1);
    lcd.print("Sens:");
    for (int i = 0; i < numBars; i ++)
    {
      lcd.write((uint8_t)255); // block character
    }

    if(autoChangeVisuals) {
      lcd.setCursor(0,0);
      lcd.print("@");
    }
  }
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

  uint16_t height = 0;

  int n = auxRead(channel);

  if(channel == 0) {
    lvlLeft = ((lvlLeft * 15) + n) >> 4; // "Dampened" reading else looks twitchy (>>3 is divide by 32)
    volLeft[volCountLeft] = n * ((float)(1023 - sensitivity) / 512);
    volCountLeft = (volCountLeft + 1) % SAMPLES;
    // Calculate bar height based on dynamic min/max levels (fixed point):
    height = barHeight(lvlLeft, minLvlAvgLeft, maxLvlAvgLeft);
  }
  else {
    lvlRight = ((lvlRight * 15) + n) >> 4; // "Dampened" reading (else looks twitchy)
    volRight[volCountRight] = n * ((float)(1023 - sensitivity) / 512); // Save sample for dynamic leveling
    volCountRight = (volCountRight +1 ) % SAMPLES;
    // Calculate bar height based on dynamic min/max levels (fixed point):
    height = barHeight(lvlRight, minLvlAvgRight, maxLvlAvgRight);
  }
  height = min(height, TOP);
  return height;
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

/*
 * Function for dropping the peak
 */
uint8_t peakLeft, peakRight;
void dropPeak(uint8_t channel) {
  
  static uint8_t dotCountLeft, dotCountRight;
 
  if(channel == 0) {
    if(++dotCountLeft >= PEAK_FALL) { //fall rate 
      if(peakLeft > 0) peakLeft--;
      dotCountLeft = 0;
    }
  } else {
    if(++dotCountRight >= PEAK_FALL) { //fall rate 
      if(peakRight > 0) peakRight--;
      dotCountRight = 0;
    }
  }
}

/*
 * Function for averaging the sample readings
 */
void averageReadings(uint8_t channel) {

  uint16_t minLvl, maxLvl;

  // minLvl and maxLvl indicate the volume range over prior frames, used
  // for vertically scaling the output graph (so it looks interesting
  // regardless of volume level).  If they're too close together though
  // (e.g. at very low volume levels) the graph becomes super coarse
  // and 'jumpy'...so keep some minimum distance between them (this
  // also lets the graph go to zero when no sound is playing):
  if(channel == 0) {
    minLvl = maxLvl = volLeft[0];
    for (int i = 1; i < SAMPLES; i++) {
      if (volLeft[i] < minLvl) minLvl = volLeft[i];
      else if (volLeft[i] > maxLvl) maxLvl = volLeft[i];
    }
    if ((maxLvl - minLvl) < TOP) maxLvl = 10;
    
    minLvlAvgLeft = (minLvlAvgLeft * 63 + minLvl) >> 6; // Dampen min/max levels
    maxLvlAvgLeft = (maxLvlAvgLeft * 63 + maxLvl) >> 6; // (fake rolling average)
  }

  else {
    minLvl = maxLvl = volRight[0];
    for (int i = 1; i < SAMPLES; i++) {
      if (volRight[i] < minLvl) minLvl = volRight[i];
      else if (volRight[i] > maxLvl) maxLvl = volRight[i];
    }
    if ((maxLvl - minLvl) < TOP) maxLvl = 10;
    minLvlAvgRight = (minLvlAvgRight * 63 + minLvl) >> 6; // Dampen min/max levels
    maxLvlAvgRight = (maxLvlAvgRight * 63 + maxLvl) >> 6; // (fake rolling average)
  }
}
