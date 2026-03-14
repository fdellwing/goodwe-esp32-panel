#include "hal/display/DisplayService.h"

#include "hal/display/DisplayConfig.h"

namespace hal {
namespace display {

void DisplayService::begin() {
  device_.init();
  device_.setRotation(DisplayConfig::kRotation);
  device_.setTextDatum(middle_center);
  device_.fillScreen(TFT_BLACK);
}

DisplayDevice& DisplayService::device() {
  return device_;
}

}  // namespace display
}  // namespace hal