#include <FastLED.h>

// ===== LED CONFIG =====
#define DATA_PIN 2
#define NUM_LEDS 50
#define LED_TYPE WS2812
#define COLOR_ORDER GRB

CRGB leds[NUM_LEDS];

// ===== TIMING CONSTANTS =====
#define PATTERN_DURATION 60000  // 1 minute per pattern (60,000 ms)
#define TOTAL_PATTERNS 22       // Now 22 patterns (added Color Wave)

// ===== 21. COLOR WAVE PATTERN (NEW) =====
void colorWave() {
  static uint8_t hue = 0;
  static uint8_t wavePos = 0;
  static int dir = 1;
  
  // Create wave effect across LEDs with single color
  for(int i = 0; i < NUM_LEDS; i++) {
    uint8_t brightness = 255;
    
    // Wave brightness modulation
    int waveDistance = abs(i - wavePos);
    if (waveDistance > 10) waveDistance = 20 - waveDistance; // Mirror effect
    brightness = map(waveDistance * 10, 0, 255, 255, 50); // Dim at edges
    
    leds[i] = CHSV(hue, 255, brightness);
  }
  
  // Change color every 3 seconds (20 colors cycle)
  if (wavePos % 150 == 0) {  // ~3 seconds at 20ms delay
    hue += 12;  // 12 = ~20 unique colors (360/20=18, close enough)
  }
  
  wavePos += dir;
  if (wavePos >= NUM_LEDS || wavePos <= 0) dir = -dir;
  
  FastLED.show();
  delay(20);
}

// ===== ALL ORIGINAL 21 PATTERNS (unchanged) =====
void nightRider() {
  static int pos = 0;
  static int dir = 1;
  FastLED.clear();
  leds[pos] = CRGB::Red;
  if (pos > 0) leds[pos - 1] = CRGB(60, 0, 0);
  if (pos < NUM_LEDS - 1) leds[pos + 1] = CRGB(60, 0, 0);
  FastLED.show();
  delay(30);
  pos += dir;
  if (pos == NUM_LEDS - 1 || pos == 0) dir = -dir;
}

void rainbowFlow() {
  static uint8_t hue = 0;
  for(int i = 0; i < NUM_LEDS; i++)
    leds[i] = CHSV(hue + i * 5, 255, 255);
  hue++;
  FastLED.show();
  delay(20);
}

void candyCane() {
  for(int i = 0; i < NUM_LEDS; i++)
    leds[i] = ((i / 3) % 2 == 0) ? CRGB::Red : CRGB::White;
  FastLED.show();
  delay(100);
}

void redGreenFade() {
  static uint8_t v = 0;
  static int dir = 1;
  for(int i=0; i<NUM_LEDS; i++)
    leds[i] = CRGB(v, 255 - v, 0);
  v += dir;
  if(v == 255 || v == 0) dir = -dir;
  FastLED.show();
  delay(10);
}

void stars() {
  fadeToBlackBy(leds, NUM_LEDS, 40);
  leds[random(NUM_LEDS)] = CRGB::White;
  FastLED.show();
  delay(20);
}

void snowfall() {
  fadeToBlackBy(leds, NUM_LEDS, 30);
  leds[random(NUM_LEDS)] = CRGB(180,180,255);
  FastLED.show();
  delay(30);
}

void christmasTwinkle() {
  fadeToBlackBy(leds, NUM_LEDS, 40);
  leds[random(NUM_LEDS)] = (random(2)==0) ? CRGB::Red : CRGB::Green;
  FastLED.show();
  delay(30);
}

void greenWipe() {
  static int i = 0;
  leds[i] = CRGB::Green;
  FastLED.show();
  i = (i + 1) % NUM_LEDS;
  delay(30);
}

void redWipe() {
  static int i = 0;
  leds[i] = CRGB::Red;
  FastLED.show();
  i = (i + 1) % NUM_LEDS;
  delay(30);
}

void runningDots() {
  static int offset = 0;
  for(int i=0; i<NUM_LEDS; i++) {
    if((i + offset) % 4 == 0) leds[i] = CRGB::Red;
    else if((i + offset) % 4 == 2) leds[i] = CRGB::Green;
    else leds[i] = CRGB::Black;
  }
  offset++;
  FastLED.show();
  delay(80);
}

void glitter() {
  fadeToBlackBy(leds, NUM_LEDS, 40);
  if(random(5)==0) leds[random(NUM_LEDS)] = CRGB::White;
  FastLED.show();
  delay(20);
}

void fireGlow() {
  static uint8_t heat;
  heat = random(180,255);
  fill_solid(leds, NUM_LEDS, CRGB(heat, heat/3, 0));
  FastLED.show();
  delay(40);
}

void waveRG() {
  static uint8_t hue = 0;
  for(int i=0; i<NUM_LEDS; i++)
    leds[i] = CHSV(hue + i*8, 255, 255);
  hue++;
  FastLED.show();
  delay(20);
}

void redMeteor() {
  fadeToBlackBy(leds, NUM_LEDS, 60);
  leds[random(NUM_LEDS)] = CRGB::Red;
  FastLED.show();
  delay(20);
}

void greenMeteor() {
  fadeToBlackBy(leds, NUM_LEDS, 60);
  leds[random(NUM_LEDS)] = CRGB::Green;
  FastLED.show();
  delay(20);
}

void alternateRG() {
  static bool flip = false;
  for(int i=0; i<NUM_LEDS; i++)
    leds[i] = (i%2==0) ? (flip?CRGB::Green:CRGB::Red) : (flip?CRGB::Red:CRGB::Green);
  flip = !flip;
  FastLED.show();
  delay(400);
}

void pulseRed() {
  static uint8_t b = 0;
  static int dir = 1;
  fill_solid(leds, NUM_LEDS, CRGB(b,0,0));
  b += dir;
  if(b == 255 || b == 0) dir = -dir;
  FastLED.show();
  delay(5);
}

void pulseGreen() {
  static uint8_t b = 0;
  static int dir = 1;
  fill_solid(leds, NUM_LEDS, CRGB(0,b,0));
  b += dir;
  if(b == 255 || b == 0) dir = -dir;
  FastLED.show();
  delay(5);
}

void breatheRGB() {
  static uint8_t t = 0;
  fill_rainbow(leds, NUM_LEDS, t, 5);
  t++;
  FastLED.show();
  delay(30);
}

void christmasChase() {
  static int pos = 0;
  for(int i=0; i<NUM_LEDS; i++) {
    if(i == pos) leds[i] = CRGB::Red;
    else if(i == (pos + 1) % NUM_LEDS) leds[i] = CRGB::Green;
    else leds[i] = CRGB::Black;
  }
  pos = (pos + 1) % NUM_LEDS;
  FastLED.show();
  delay(60);
}

void xmasBurst() {
  leds[random(NUM_LEDS)] = CHSV(random8(), 255, 255);
  FastLED.show();
  delay(20);
}

// ===== SETUP =====
void setup() {
  FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.clear();
  FastLED.setBrightness(255);
}

// ===== MAIN LOOP - 1 MINUTE PER PATTERN (22 PATTERNS NOW) =====
void loop() {
  static unsigned long patternStartTime = 0;
  static int currentPattern = 0;
  
  // Check if it's time to switch patterns (1 minute)
  if (millis() - patternStartTime >= PATTERN_DURATION) {
    currentPattern = (currentPattern + 1) % TOTAL_PATTERNS;  // 22 patterns
    patternStartTime = millis();
    
    // Brief pause between patterns for clean transition
    FastLED.clear();
    FastLED.show();
    delay(200);
  }
  
  // Run current pattern (if-else chain - Arduino compatible)
  if (currentPattern == 0) nightRider();
  else if (currentPattern == 1) rainbowFlow();
  else if (currentPattern == 2) candyCane();
  else if (currentPattern == 3) redGreenFade();
  else if (currentPattern == 4) stars();
  else if (currentPattern == 5) snowfall();
  else if (currentPattern == 6) christmasTwinkle();
  else if (currentPattern == 7) greenWipe();
  else if (currentPattern == 8) redWipe();
  else if (currentPattern == 9) runningDots();
  else if (currentPattern == 10) glitter();
  else if (currentPattern == 11) fireGlow();
  else if (currentPattern == 12) waveRG();
  else if (currentPattern == 13) redMeteor();
  else if (currentPattern == 14) greenMeteor();
  else if (currentPattern == 15) alternateRG();
  else if (currentPattern == 16) pulseRed();
  else if (currentPattern == 17) pulseGreen();
  else if (currentPattern == 18) breatheRGB();
  else if (currentPattern == 19) christmasChase();
  else if (currentPattern == 20) xmasBurst();
  else if (currentPattern == 21) colorWave();  // NEW PATTERN #22
}
