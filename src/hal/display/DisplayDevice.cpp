#include "hal/display/DisplayDevice.h"

#include "hal/display/DisplayConfig.h"

namespace hal {
namespace display {

DisplayDevice::DisplayDevice() {
  {
    auto config = bus_.config();
    config.panel = &panel_;
    config.freq_write = DisplayConfig::kWriteFrequency;

    config.pin_d0 = DisplayConfig::kPinB0;
    config.pin_d1 = DisplayConfig::kPinB1;
    config.pin_d2 = DisplayConfig::kPinB2;
    config.pin_d3 = DisplayConfig::kPinB3;
    config.pin_d4 = DisplayConfig::kPinB4;
    config.pin_d5 = DisplayConfig::kPinG0;
    config.pin_d6 = DisplayConfig::kPinG1;
    config.pin_d7 = DisplayConfig::kPinG2;
    config.pin_d8 = DisplayConfig::kPinG3;
    config.pin_d9 = DisplayConfig::kPinG4;
    config.pin_d10 = DisplayConfig::kPinG5;
    config.pin_d11 = DisplayConfig::kPinR0;
    config.pin_d12 = DisplayConfig::kPinR1;
    config.pin_d13 = DisplayConfig::kPinR2;
    config.pin_d14 = DisplayConfig::kPinR3;
    config.pin_d15 = DisplayConfig::kPinR4;

    config.pin_henable = DisplayConfig::kPinDe;
    config.pin_vsync = DisplayConfig::kPinVsync;
    config.pin_hsync = DisplayConfig::kPinHsync;
    config.pin_pclk = DisplayConfig::kPinPclk;

    config.hsync_polarity = DisplayConfig::kHsyncPolarity;
    config.hsync_front_porch = DisplayConfig::kHsyncFrontPorch;
    config.hsync_pulse_width = DisplayConfig::kHsyncPulseWidth;
    config.hsync_back_porch = DisplayConfig::kHsyncBackPorch;
    config.vsync_polarity = DisplayConfig::kVsyncPolarity;
    config.vsync_front_porch = DisplayConfig::kVsyncFrontPorch;
    config.vsync_pulse_width = DisplayConfig::kVsyncPulseWidth;
    config.vsync_back_porch = DisplayConfig::kVsyncBackPorch;
    config.pclk_active_neg = DisplayConfig::kPclkActiveNeg;
    config.de_idle_high = DisplayConfig::kDeIdleHigh;
    config.pclk_idle_high = DisplayConfig::kPclkIdleHigh;

    bus_.config(config);
    panel_.setBus(&bus_);
  }

  {
    auto config = panel_.config();
    config.memory_width = DisplayConfig::kWidth;
    config.memory_height = DisplayConfig::kHeight;
    config.panel_width = DisplayConfig::kWidth;
    config.panel_height = DisplayConfig::kHeight;
    config.offset_x = DisplayConfig::kOffsetX;
    config.offset_y = DisplayConfig::kOffsetY;
    config.offset_rotation = 0;
    config.readable = false;
    config.invert = DisplayConfig::kInvert;
    config.rgb_order = DisplayConfig::kRgbOrder;
    config.dlen_16bit = false;
    config.bus_shared = false;
    panel_.config(config);
  }

  {
    auto config = panel_.config_detail();
    config.use_psram = DisplayConfig::kUsePsrRamFramebuffer;
    panel_.config_detail(config);
  }

  if (DisplayConfig::kUsePwmBacklight) {
    auto config = backlight_.config();
    config.pin_bl = DisplayConfig::kPinBacklight;
    config.invert = DisplayConfig::kBacklightInvert;
    config.freq = DisplayConfig::kBacklightFrequency;
    config.pwm_channel = DisplayConfig::kBacklightChannel;
    backlight_.config(config);
    panel_.setLight(&backlight_);
  }

  setPanel(&panel_);
}

}  // namespace display
}  // namespace hal