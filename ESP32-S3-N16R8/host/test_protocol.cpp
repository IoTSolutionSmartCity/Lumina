#include "../esp32s3_homekit_builtin_led/LampButton.h"
#include "../esp32s3_homekit_builtin_led/LuminaProtocol.h"
#include "../esp32s3_homekit_builtin_led/UsbPower.h"

#include <cassert>
#include <cstring>
#include <iostream>

int main() {
  LampButton button;
  assert(!button.pressed(true, 100));
  assert(!button.pressed(false, 102));
  assert(!button.pressed(true, 104));
  assert(!button.pressed(true, 250));
  assert(button.pressed(false, 300));
  assert(!button.pressed(true, 301));
  assert(!button.pressed(false, 302));
  assert(!button.pressed(true, 1000));
  assert(!button.pressed(false, 4000));
  assert(!button.doubled);
  for (int press = 0; press < 4; press++) {
    assert(!button.pressed(true, 5000 + press * 300));
    assert(button.pressed(false, 5100 + press * 300));
    assert(button.doubled == (press % 2 == 1));
  }
  assert(!button.pressed(true, 9000));
  assert(button.pressed(false, 9100) && !button.doubled);

  static_assert(LAMP_LIGHT_LIMIT_PERCENT == 80, "30 LEDs per metre");
  assert(UsbPower::limitFor(410) == 24);
  assert(UsbPower::limitFor(920) == LAMP_LIGHT_LIMIT_PERCENT);
  assert(UsbPower::limitFor(1680) == LAMP_LIGHT_LIMIT_PERCENT);
  UsbPower usb;
  for (uint32_t t = 10; t < 50; t += 10) assert(!usb.update(1680, t));
  assert(usb.update(1680, 50) && usb.limit == LAMP_LIGHT_LIMIT_PERCENT);
  assert(!usb.update(1680, 60));
  for (uint32_t t = 70; t < 110; t += 10) assert(!usb.update(410, t));
  assert(!usb.update(1680, 110) && usb.limit == LAMP_LIGHT_LIMIT_PERCENT);
  for (uint32_t t = 120; t < 160; t += 10) assert(!usb.update(410, t));
  assert(usb.update(410, 160) && usb.limit == 24);
  usb.limit = 50;
  assert(usb.scale(4095, 765, 255) == 2047);
  assert(usb.scale(4095, 255, 255) == 4095);
  assert(usb.scale(2000, 0, 0) == 2000);
  for (int r = 0; r < 256; r += 5) for (int g = 0; g < 256; g += 5) for (int b = 0; b < 256; b += 5) {
    const uint8_t peak = r > g ? (r > b ? r : b) : (g > b ? g : b);
    const uint32_t total = usb.scale(r * 4095 / 255, r + g + b, peak) + usb.scale(g * 4095 / 255, r + g + b, peak) + usb.scale(b * 4095 / 255, r + g + b, peak);
    assert(total <= 4095 * 3 / 2);
  }

  const uint8_t halfRed[] = {0x02, 255, 0, 0, 128, 1};
  LuminaProtocol::Command color = LuminaProtocol::parse(halfRed, sizeof(halfRed));
  assert(color.kind == LuminaProtocol::Command::color);
  assert(color.red == 128);
  assert(color.green == 0);
  assert(color.blue == 0);
  assert(!color.debugLed);

  const uint8_t debugOn[] = {0x02, 10, 20, 30, 255, 1, 1};
  LuminaProtocol::Command mirrored = LuminaProtocol::parse(debugOn, sizeof(debugOn));
  assert(mirrored.kind == LuminaProtocol::Command::color);
  assert(mirrored.debugLed);
  assert(mirrored.red == 10 && mirrored.green == 20 && mirrored.blue == 30);

  const uint8_t off[] = {0x02, 255, 255, 255, 255, 0};
  LuminaProtocol::Command poweredOff = LuminaProtocol::parse(off, sizeof(off));
  assert(poweredOff.kind == LuminaProtocol::Command::color);
  assert(poweredOff.red == 0 && poweredOff.green == 0 && poweredOff.blue == 0);

  const uint8_t wifi[] = {0x10, 4, 'H', 'o', 'm', 'e', 8, 'p', 'a', 's', 's', 'w', 'o', 'r', 'd'};
  LuminaProtocol::Command network = LuminaProtocol::parse(wifi, sizeof(wifi));
  assert(network.kind == LuminaProtocol::Command::wifi);
  assert(std::strcmp(network.ssid, "Home") == 0);
  assert(std::strcmp(network.password, "password") == 0);

  const uint8_t truncated[] = {0x10, 4, 'H', 'o'};
  assert(LuminaProtocol::parse(truncated, sizeof(truncated)).kind == LuminaProtocol::Command::invalid);

  const uint8_t backOn[] = {0x06, 1};
  const uint8_t backOff[] = {0x06, 0};
  assert(LuminaProtocol::parse(backOn, 2).kind == LuminaProtocol::Command::back && LuminaProtocol::parse(backOn, 2).backOn);
  assert(LuminaProtocol::parse(backOff, 2).kind == LuminaProtocol::Command::back && !LuminaProtocol::parse(backOff, 2).backOn);
  assert(LuminaProtocol::parse(backOn, 1).kind == LuminaProtocol::Command::invalid);

  const uint8_t scan[] = {0x11};
  assert(LuminaProtocol::parse(scan, sizeof(scan)).kind == LuminaProtocol::Command::scan);

  uint8_t packet[40];
  const size_t length = LuminaProtocol::encodeScanResult(packet, sizeof(packet), "Home", -40, true, true);
  assert(length == 8);
  assert(packet[0] == 0x11);
  assert(packet[1] == 0x81);
  assert(static_cast<int8_t>(packet[2]) == -40);
  assert(packet[3] == 4);
  assert(std::memcmp(packet + 4, "Home", 4) == 0);

  const uint8_t saveBreath[] = {0x03, 4, 124, 58, 237, 40, 220};
  LuminaProtocol::Command breath = LuminaProtocol::parse(saveBreath, sizeof(saveBreath));
  assert(breath.kind == LuminaProtocol::Command::mode);
  assert(breath.modeId == 4);
  assert(breath.breath);
  assert(!breath.recalls);
  assert(breath.red == 124 && breath.green == 58 && breath.blue == 237);
  assert(breath.brightness == 40);
  assert(breath.breathMax == 220);

  const uint8_t flow[] = {0x05, 2, 255, 255, 0, 0, 0, 0, 255};
  LuminaProtocol::Command flowing = LuminaProtocol::parse(flow, sizeof(flow));
  assert(flowing.kind == LuminaProtocol::Command::flow);
  assert(flowing.flowCount == 2);
  assert(flowing.brightness == 255);
  assert(flowing.flowRgb[0] == 255 && flowing.flowRgb[5] == 255);

  const uint8_t recallWarm[] = {0x03, 1};
  LuminaProtocol::Command warm = LuminaProtocol::parse(recallWarm, sizeof(recallWarm));
  assert(warm.kind == LuminaProtocol::Command::mode);
  assert(warm.modeId == 1);
  assert(warm.recalls);

  const uint8_t badMode[] = {0x03, 9};
  assert(LuminaProtocol::parse(badMode, sizeof(badMode)).kind == LuminaProtocol::Command::invalid);

  const uint8_t ip[] = {192, 168, 1, 9};
  const size_t statusLength = LuminaProtocol::encodeWifiStatus(packet, sizeof(packet), 1, -55, ip, "Home");
  assert(statusLength == 12);
  assert(packet[0] == 0x12);
  assert(packet[1] == 1);
  assert(static_cast<int8_t>(packet[2]) == -55);
  assert(packet[3] == 192 && packet[6] == 9);
  assert(packet[7] == 4);

  std::cout << "lumina protocol ok\n";
  return 0;
}
