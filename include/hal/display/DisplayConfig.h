#pragma once

#include <stdint.h>

namespace hal {
namespace display {

struct DisplayConfig {
  static constexpr const char* kPanelName = "Elecrow 7.0 RGB";

  static constexpr uint16_t kWidth = 800;
  static constexpr uint16_t kHeight = 480;
  static constexpr uint16_t kOffsetX = 0;
  static constexpr uint16_t kOffsetY = 0;
  static constexpr uint8_t kRotation = 0;

  static constexpr bool kInvert = false;
  static constexpr bool kRgbOrder = false;
  static constexpr bool kUsePsrRamFramebuffer = true;

  // Anti-Tearing Tuning (CrowPanel 7.0 RGB):
  // - 12 MHz statt 15 MHz reduziert Schreib-/Scan-Kollisionen.
  // - Ergebnis: im Betrieb kein sichtbares Tearing mehr.
  static constexpr uint32_t kWriteFrequency = 12000000;

  static constexpr int8_t kPinB0 = 15;
  static constexpr int8_t kPinB1 = 7;
  static constexpr int8_t kPinB2 = 6;
  static constexpr int8_t kPinB3 = 5;
  static constexpr int8_t kPinB4 = 4;

  static constexpr int8_t kPinG0 = 9;
  static constexpr int8_t kPinG1 = 46;
  static constexpr int8_t kPinG2 = 3;
  static constexpr int8_t kPinG3 = 8;
  static constexpr int8_t kPinG4 = 16;
  static constexpr int8_t kPinG5 = 1;

  static constexpr int8_t kPinR0 = 14;
  static constexpr int8_t kPinR1 = 21;
  static constexpr int8_t kPinR2 = 47;
  static constexpr int8_t kPinR3 = 48;
  static constexpr int8_t kPinR4 = 45;

  static constexpr int8_t kPinDe = 41;
  static constexpr int8_t kPinVsync = 40;
  static constexpr int8_t kPinHsync = 39;
  static constexpr int8_t kPinPclk = 0;

  static constexpr int8_t kPinBacklight = 2;

  static constexpr int8_t kTouchSda = 19;
  static constexpr int8_t kTouchScl = 20;
  static constexpr int8_t kTouchInt = -1;
  static constexpr int8_t kTouchRst = -1;

  static constexpr bool kBacklightInvert = false;
  static constexpr uint8_t kBacklightChannel = 7;
  static constexpr uint32_t kBacklightFrequency = 44100;
  static constexpr bool kUsePwmBacklight = true;

  static constexpr bool kHsyncPolarity = false;
  static constexpr uint16_t kHsyncFrontPorch = 40;
  static constexpr uint16_t kHsyncPulseWidth = 48;
  static constexpr uint16_t kHsyncBackPorch = 40;

  // V-Porch bewusst erhöht, um dem Panel mehr vertikale "Luft" zu geben.
  // Das vergrößert das sichere Zeitfenster zwischen zwei sichtbaren Scans.
  // Werte wurden ausgehend von (Front=1, Back=13) auf (Front=4, Back=20) gesetzt.
  static constexpr bool kVsyncPolarity = false;
  static constexpr uint16_t kVsyncFrontPorch = 4;
  static constexpr uint16_t kVsyncPulseWidth = 31;
  static constexpr uint16_t kVsyncBackPorch = 20;

  static constexpr bool kPclkActiveNeg = true;
  static constexpr bool kDeIdleHigh = false;
  static constexpr bool kPclkIdleHigh = false;
};

}  // namespace display
}  // namespace hal