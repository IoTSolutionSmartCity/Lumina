#pragma once

#include <Arduino.h>
#include "HomeSpan.h"

#define BACK_LIGHT_PIN 12

// The back light's own switch in the Home app. HomeSpan keeps its last state through a restart.
struct BackLight : Service::Switch {
  SpanCharacteristic *power;

  BackLight() : Service::Switch() {
    power = new Characteristic::On(true, true);
    new Characteristic::ConfiguredName("Back Light");
    pinMode(BACK_LIGHT_PIN, OUTPUT);
    digitalWrite(BACK_LIGHT_PIN, isOn());
  }

  bool isOn() {
    return power->getVal();
  }

  void set(bool on) {
    if (on != isOn()) {
      power->setVal(on);
    }
    digitalWrite(BACK_LIGHT_PIN, on);
  }

  boolean update() override {
    digitalWrite(BACK_LIGHT_PIN, power->getNewVal());
    return true;
  }
};
