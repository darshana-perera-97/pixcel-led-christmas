#include <FastLED.h>

// ===== CONFIG =====
#define DATA_PIN    2
#define NUM_LEDS    50
#define LED_TYPE    WS2812
#define COLOR_ORDER GRB
CRGB leds[NUM_LEDS];

#define BRIGHTNESS  220        // max overall brightness (0-255)
#define PATTERN_DURATION 60000 // 1 minute per pattern
#define TOTAL_PATTERNS 15

// ---- helpers ----
uint8_t safeBright(uint8_t v, uint8_t minv = 60) { return (v < minv) ? minv : v; }

// smooth lerp for uint8_t
uint8_t lerp8(uint8_t a, uint8_t b, uint8_t t){
  return a + ((uint16_t)(b - a) * t) / 255;
}

// ===== 1) Night Rider Smooth (always-lit band with soft tails) =====
void pattern_nightRider() {
  static int pos = 0;
  static int dir = 1;
  const uint8_t halo1 = 200, halo2 = 120, base = 40;

  for(int i=0;i<NUM_LEDS;i++){
    int d = abs(i - pos);
    uint8_t v = base;
    if(d==0) v = halo1;
    else if(d==1) v = halo2;
    // warm red with soft tail
    leds[i] = CRGB(v, v/8, v/12);
  }
  pos += dir;
  if(pos <= 0 || pos >= NUM_LEDS-1) dir = -dir;
  FastLED.show();
  delay(28);
}

// ===== 2) Smooth Wave (sine brightness wave across strip) =====
void pattern_smoothWave() {
  static uint16_t t = 0;
  for(int i=0;i<NUM_LEDS;i++){
    // sine wave across strip, phase-shifted by position
    float phase = ( (float)i / NUM_LEDS ) * 2.0 * PI + (t / 200.0);
    float s = (sin(phase) + 1.0) / 2.0; // 0..1
    uint8_t val = safeBright((uint8_t)(s * 200.0) + 55); // never <55
    // use a cool-cyan palette for this wave
    leds[i] = CHSV(160 + (i*2), 160, val);
  }
  t++;
  FastLED.show();
  delay(24);
}

// ===== 3) Left -> Right Color Flow (smooth hue sweep) =====
void pattern_leftToRight() {
  static uint8_t baseHue = 0;
  for(int i=0;i<NUM_LEDS;i++){
    // map position to hue offset and a moving phase for flow
    uint8_t hue = baseHue + map(i, 0, NUM_LEDS-1, 0, 128);
    uint8_t bri = safeBright(190 - (i / 2));
    leds[i] = CHSV(hue, 200, bri);
  }
  baseHue += 2; // move hue overall to make it look like flow
  // shift physical "movement" by rotating array slightly to the right
  CRGB last = leds[NUM_LEDS-1];
  for(int i=NUM_LEDS-1;i>0;i--) leds[i] = leds[i-1];
  leds[0] = last;
  FastLED.show();
  delay(32);
}

// ===== 4) Right -> Left Color Flow =====
void pattern_rightToLeft() {
  static uint8_t baseHue = 0;
  for(int i=0;i<NUM_LEDS;i++){
    uint8_t hue = baseHue + map(i, 0, NUM_LEDS-1, 0, 128);
    uint8_t bri = safeBright(190 - ( (NUM_LEDS-1 - i) / 2 ));
    leds[i] = CHSV(hue, 200, bri);
  }
  baseHue += 2;
  // rotate left to simulate flow
  CRGB first = leds[0];
  for(int i=0;i<NUM_LEDS-1;i++) leds[i] = leds[i+1];
  leds[NUM_LEDS-1] = first;
  FastLED.show();
  delay(32);
}

// ===== 5) Both Sides -> Center Flow (colors move from edges to center smoothly) =====
void pattern_bothToCenter() {
  static uint8_t phase = 0;
  for(int i=0;i<NUM_LEDS;i++){
    int centerDist = abs(i - (NUM_LEDS-1)/2);
    // closeness to edge produces stronger hue shift
    uint8_t hue = (i < NUM_LEDS/2) ? (80 + centerDist*3 + phase) : (160 + centerDist*3 + phase);
    // brightness increases as it approaches center (so center is brightest)
    uint8_t bri = safeBright(255 - map(centerDist, 0, NUM_LEDS/2, 0, 170));
    leds[i] = CHSV(hue, 200, bri);
  }
  phase += 1;
  FastLED.show();
  delay(28);
}

// ===== 6) Full Strip Smooth Fade (all strip cycles between two hues slowly) =====
void pattern_fullFade() {
  static uint8_t t = 0;
  uint8_t h1 = 10;   // warm
  uint8_t h2 = 160;  // cool
  uint8_t mix = (sin( (float)t / 120.0 ) * 127.0) + 128; // 0..255-ish
  for(int i=0;i<NUM_LEDS;i++){
    uint8_t hue = lerp8(h1, h2, mix);
    leds[i] = CHSV(hue, 220, safeBright(200));
  }
  t++;
  FastLED.show();
  delay(40);
}

// ===== 7) Rainbow Breathe (soft rainbow with global breathe) =====
void pattern_rainbowBreathe() {
  static uint16_t t = 0;
  uint8_t breath = 100 + (uint8_t)( (sin(t/80.0)*55.0) ); // 45..155
  for(int i=0;i<NUM_LEDS;i++){
    leds[i] = CHSV( (i * 4 + t/2) & 255, 200, safeBright(breath) );
  }
  t++;
  FastLED.show();
  delay(30);
}

// ===== 8) Smooth RGB Chase (no off pixels; soft trailing chase) =====
void pattern_rgbChase() {
  static uint16_t head = 0;
  const uint8_t trail1 = 180, trail2 = 120, base = 60;
  for(int i=0;i<NUM_LEDS;i++){
    int d = (i + NUM_LEDS - (head % NUM_LEDS)) % NUM_LEDS;
    uint8_t v = base;
    if(d==0) v = 255;
    else if(d==1) v = trail1;
    else if(d==2) v = trail2;
    uint8_t hue = (i * 6 + head/2) & 255;
    leds[i] = CHSV(hue, 220, safeBright(v));
  }
  head++;
  FastLED.show();
  delay(22);
}

// ===== 9) Slow Warm Glow (soft warm amber) =====
void pattern_slowWarmGlow() {
  static int dir = 1;
  static uint8_t b = 140;
  if(b >= 245) dir = -1;
  if(b <= 120) dir = 1;
  b += dir;
  for(int i=0;i<NUM_LEDS;i++) leds[i] = CRGB(b, (b*190)/255, (b*80)/255); // warm amberish
  FastLED.show();
  delay(35);
}

// ===== 10) Soft Color Cycle (subtle shifting palette) =====
void pattern_softColorCycle() {
  static uint8_t base = 0;
  for(int i=0;i<NUM_LEDS;i++){
    uint8_t hue = base + (i * 2);
    leds[i] = CHSV(hue, 200, safeBright(200));
  }
  base += 1;
  FastLED.show();
  delay(26);
}

// ===== 11) Dual Snake (two colored snakes moving opposite but always lit) =====
void pattern_dualSnake() {
  static int headA = 0;
  static int headB = NUM_LEDS/2;
  static int dirA = 1;
  static int dirB = -1;
  // clear by writing low base (never zero)
  for(int i=0;i<NUM_LEDS;i++) leds[i] = CRGB(30,20,40);

  // draw snake A - blueish
  for(int s=0;s<8;s++){
    int p = (headA - s + NUM_LEDS) % NUM_LEDS;
    uint8_t v = safeBright(255 - s*22, 50);
    leds[p] = CHSV(160, 220, v);
  }
  // snake B - greenish
  for(int s=0;s<8;s++){
    int p = (headB + s) % NUM_LEDS;
    uint8_t v = safeBright(255 - s*22, 50);
    leds[p] = CHSV(95, 220, v);
  }

  headA = (headA + dirA + NUM_LEDS) % NUM_LEDS;
  headB = (headB + dirB + NUM_LEDS) % NUM_LEDS;
  FastLED.show();
  delay(30);
}

// ===== 12) Dual Color Waves (overlapping gentle waves) =====
void pattern_dualColorWaves() {
  static uint16_t t = 0;
  for(int i=0;i<NUM_LEDS;i++){
    float p1 = sin( (i/6.0) + t/90.0 );
    float p2 = sin( (i/8.0) - t/110.0 );
    float mix = (p1 + p2 + 2.0) / 4.0; // 0..1
    uint8_t bri = safeBright((uint8_t)(mix * 200.0) + 55);
    uint8_t hue = 90 + (uint8_t)(mix * 120);
    leds[i] = CHSV(hue, 200, bri);
  }
  t++;
  FastLED.show();
  delay(26);
}

// ===== 13) Ocean Wave (cool blues with moving crest) =====
void pattern_oceanWave() {
  static uint16_t t = 0;
  for(int i=0;i<NUM_LEDS;i++){
    float phase = (i/5.0) - (t/40.0);
    float s = (sin(phase) + 1.0) / 2.0;
    uint8_t bri = safeBright((uint8_t)(s * 210.0) + 40);
    uint8_t hue = 160 + (uint8_t)(s * 30);
    leds[i] = CHSV(hue, 200, bri);
  }
  t++;
  FastLED.show();
  delay(24);
}

// ===== 14) Fire Glow Smooth (always warm, soft) =====
void pattern_fireGlowSmooth() {
  static uint16_t t = 0;
  for(int i=0;i<NUM_LEDS;i++){
    // layered noise-like smoothness using sin variations
    float n = (sin((i*0.3) + t/40.0) + sin((i*0.7) - t/60.0)) * 0.5 + 0.5; // 0..1
    uint8_t bri = safeBright((uint8_t)(n * 200.0) + 55);
    // warm fire hues (red -> orange -> yellow)
    uint8_t hue = 8 + (uint8_t)(n * 30);
    leds[i] = CHSV(hue, 240, bri);
  }
  t++;
  FastLED.show();
  delay(28);
}

// ===== 15) Aurora Gradient (soft shifting multi-hue gradient) =====
void pattern_auroraGradient() {
  static uint16_t t = 0;
  for(int i=0;i<NUM_LEDS;i++){
    float sway = sin((float)i/6.0 + t/120.0) * 0.5 + 0.5; // 0..1
    uint8_t hue = 120 + (uint8_t)(sway * 110); // greens -> purples
    uint8_t bri = safeBright(170 + (uint8_t)(sway * 85));
    leds[i] = CHSV(hue, 220, bri);
  }
  t++;
  FastLED.show();
  delay(30);
}

// ===== SETUP =====
void setup() {
  FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(BRIGHTNESS);
  // initialize to a soft warm state (never off)
  for(int i=0;i<NUM_LEDS;i++) leds[i] = CRGB(40,20,10);
  FastLED.show();
}

// ===== MAIN =====
void loop() {
  static unsigned long patternStartTime = 0;
  static int current = 0;

  // switch pattern every PATTERN_DURATION
  if(millis() - patternStartTime >= PATTERN_DURATION){
    current = (current + 1) % TOTAL_PATTERNS;
    patternStartTime = millis();
    // gentle "softening" moment is implicit because patterns never write black;
    // no hard clear or instant off is used.
  }

  // run selected pattern
  switch(current){
    case 0: pattern_nightRider(); break;
    case 1: pattern_smoothWave(); break;
    case 2: pattern_leftToRight(); break;
    case 3: pattern_rightToLeft(); break;
    case 4: pattern_bothToCenter(); break;
    case 5: pattern_fullFade(); break;
    case 6: pattern_rainbowBreathe(); break;
    case 7: pattern_rgbChase(); break;
    case 8: pattern_slowWarmGlow(); break;
    case 9: pattern_softColorCycle(); break;
    case 10: pattern_dualSnake(); break;
    case 11: pattern_dualColorWaves(); break;
    case 12: pattern_oceanWave(); break;
    case 13: pattern_fireGlowSmooth(); break;
    case 14: pattern_auroraGradient(); break;
    default: pattern_fullFade(); break;
  }
}
