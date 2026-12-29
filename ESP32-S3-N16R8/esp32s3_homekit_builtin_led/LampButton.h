#pragma once

#include <stdint.h>

// True once, on release, for a press of 30 ms to 1 s. Longer holds belong to HomeSpan.
// doubled is set when that press quickly followed another one.
struct LampButton {
  bool down = false;
  uint32_t since = 0;
  uint32_t lastPress = 0;
  bool doubled = false;

  bool pressed(bool isDown, uint32_t now) {
    if (isDown == down) {
      return false;
    }
    const uint32_t held = now - since;
    down = isDown;
    since = now;
    if (down || held < 30 || held >= 1000) {
      return false;
    }
    doubled = lastPress != 0 && now - lastPress < 600;
    lastPress = doubled ? 0 : now;
    return true;
  }
};
