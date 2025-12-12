#include <FastLED.h>

// —— pin & LED setup ——
#define DATA_PIN   2
#define NUM_LEDS   50
CRGB leds[NUM_LEDS];

// Vesak palette
const CRGB palette[5] = {
  CRGB::Blue,
  CRGB::Yellow,
  CRGB::Red,
  CRGB::White,
  CRGB::Orange
};

// —— animation timing & globals ——
#define FRAMES_PER_SECOND 60
const unsigned long ANIMATION_DURATION = 10 * 1000;  // 10 s
uint8_t gHue = 0;

// —— function prototypes ——

void animationRainbow();

void setup() {
  FastLED.addLeds<WS2811, DATA_PIN, RGB>(leds, NUM_LEDS);
  FastLED.setBrightness(128);
}

void loop() {

  animationRainbow();

}



// ——— 2) Rainbow cycle ———
void animationRainbow() {
  unsigned long start = millis();
  uint8_t hue = gHue;
  while (millis() - start < ANIMATION_DURATION) {
    fill_rainbow(leds, NUM_LEDS, hue++, 5);
    FastLED.show();
    FastLED.delay(1000 / FRAMES_PER_SECOND);
  }
  gHue++;
}
