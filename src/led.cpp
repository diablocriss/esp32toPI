#include "led.h"
#include "config.h"
#include <FastLED.h>

static CRGB leds[LED_NUM];

void led_init() {
    FastLED.addLeds<LED_TYPE, PIN_LED_DATA, LED_COLOR_ORDER>(leds, LED_NUM)
           .setCorrection(TypicalLEDStrip);
    FastLED.setBrightness(80);
    led_off();
}

void led_set(uint8_t r, uint8_t g, uint8_t b) {
    fill_solid(leds, LED_NUM, CRGB(r, g, b));
    FastLED.show();
}

void led_off() {
    FastLED.clear(true);
}
