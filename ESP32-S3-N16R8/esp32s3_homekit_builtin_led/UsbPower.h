#pragma once

#include <stdint.h>

#ifndef LAMP_LEDS_PER_METRE
  #define LAMP_LEDS_PER_METRE 30
#endif

// Heat in the silicone tubes: 40% at 60 LEDs per metre is an estimate, scaled to the strip used.
#ifndef LAMP_LIGHT_LIMIT_PERCENT
  #define LAMP_LIGHT_LIMIT_PERCENT (LAMP_LEDS_PER_METRE > 24 ? 2400 / LAMP_LEDS_PER_METRE : 100)
#endif

// All strips together. Each LED is taken as 60 mA at full white.
#ifndef LAMP_LED_COUNT
  #define LAMP_LED_COUNT 15
#endif

// Brightness limit for the USB-C board, in percent of full RGB white.
struct UsbPower {
  uint8_t limit = limitFor(0);
  uint8_t candidate = limitFor(0);
  uint8_t repeats = 0;
  uint32_t lastRead = 0;

  // A USB-C charger shows its current on the CC pin: above 1.23 V is 3 A, above 0.66 V is 1.5 A.
  static uint8_t limitFor(uint32_t ccMillivolts) {
    const uint32_t ledMilliamps = ccMillivolts >= 1230 ? 2600 : ccMillivolts >= 660 ? 900 : 216;
    const uint32_t charger = ledMilliamps * 100 / (LAMP_LED_COUNT * 60);
    return charger < LAMP_LIGHT_LIMIT_PERCENT ? charger : LAMP_LIGHT_LIMIT_PERCENT;
  }

  // True when the limit changed. Five equal readings in a row, so charger messages on CC are ignored.
  bool update(uint32_t ccMillivolts, uint32_t now) {
    if (now - lastRead < 10) {
      return false;
    }
    lastRead = now;
    const uint8_t next = limitFor(ccMillivolts);
    repeats = next == candidate ? repeats + (repeats < 5) : 1;
    candidate = next;
    if (repeats < 5 || next == limit) {
      return false;
    }
    limit = next;
    return true;
  }

  // Depends on the colour, not the brightness, so the slider stays smooth and single colours stay bright.
  uint16_t scale(uint16_t duty, uint16_t sum, uint8_t peak) const {
    const uint32_t allowed = static_cast<uint32_t>(limit) * 3 * peak;
    const uint32_t wanted = static_cast<uint32_t>(sum) * 100;
    return allowed >= wanted ? duty : static_cast<uint16_t>(duty * static_cast<uint64_t>(allowed) / wanted);
  }
};
