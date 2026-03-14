#pragma once

#include <LovyanGFX.hpp>
#include <lgfx/v1/platforms/esp32s3/Bus_RGB.hpp>
#include <lgfx/v1/platforms/esp32s3/Panel_RGB.hpp>

namespace hal {
namespace display {

class DisplayDevice final : public lgfx::LGFX_Device {
 public:
  DisplayDevice();

 private:
  lgfx::Panel_RGB panel_;
  lgfx::Bus_RGB bus_;
  lgfx::Light_PWM backlight_;
};

}  // namespace display
}  // namespace hal