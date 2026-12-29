#pragma once

#include <Arduino.h>

#include "LuminaBle.h"
#include "LuminaModes.h"

// Onboard WS2812 on GPIO 48. The lamp color itself is the PWM on GPIO 4, 5, and 6.
namespace BoardLed {

constexpr uint8_t pin = 48;

enum class Seek : uint8_t { off, ble, ap };

inline bool wifiConfigured = false;
inline bool wifiUp = false;
inline Seek seekMode = Seek::off;
inline bool mirrorAppColor = false;
inline uint8_t mirrorRed = 0;
inline uint8_t mirrorGreen = 0;
inline uint8_t mirrorBlue = 0;
inline uint32_t greenUntil = 0;
inline uint8_t shownRed = 1;
inline uint8_t shownGreen = 1;
inline uint8_t shownBlue = 1;

inline void show(uint8_t red, uint8_t green, uint8_t blue) {
  if (red == shownRed && green == shownGreen && blue == shownBlue) {
    return;
  }
  shownRed = red;
  shownGreen = green;
  shownBlue = blue;
  neopixelWrite(pin, red, green, blue);
}

inline void setMirror(bool enabled, uint8_t red, uint8_t green, uint8_t blue) {
  mirrorAppColor = enabled;
  mirrorRed = red;
  mirrorGreen = green;
  mirrorBlue = blue;
}

inline void celebrateWifi() {
  wifiConfigured = true;
  greenUntil = millis() + 2500;
}

// Slow breath, about 5 seconds. Blue while the phone is being searched for,
// orange while the setup Wi-Fi is open.
inline void seekRgb(uint8_t &red, uint8_t &green, uint8_t &blue) {
  const float wave = (sinf(static_cast<float>(millis() % 5000) * 2.0f * PI / 5000.0f) + 1.0f) / 2.0f;
  const uint8_t level = static_cast<uint8_t>(8.0f + wave * 150.0f);
  red = 0;
  green = 0;
  blue = 0;
  if (seekMode == Seek::ble) {
    blue = level;
  } else if (seekMode == Seek::ap) {
    red = level;
    green = static_cast<uint8_t>(level * 2 / 5);
  }
}

inline void update() {
  const uint32_t now = millis();
  uint8_t red = 0;
  uint8_t green = 0;
  uint8_t blue = 0;

  if (seekMode != Seek::off) {
    seekRgb(red, green, blue);
    show(red, green, blue);
    return;
  }

  if (greenUntil != 0 && static_cast<int32_t>(greenUntil - now) > 0) {
    green = 160;
  } else if (LuminaModes::effectColor(red, green, blue)) {
  } else if (mirrorAppColor) {
    red = mirrorRed;
    green = mirrorGreen;
    blue = mirrorBlue;
  } else if (wifiUp || wifiConfigured) {
    // Wi-Fi is saved or connected. Red is only for "no Wi-Fi and no phone".
  } else if (LuminaBle::phoneConnected()) {
    if ((now / 800) % 2 == 0) {
      red = 200;
      green = 70;
    }
  } else {
    red = 160;
  }

  show(red, green, blue);
}

}  // namespace BoardLed
