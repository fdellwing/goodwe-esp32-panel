#pragma once

#include "hal/display/DisplayDevice.h"

namespace hal {
namespace display {

class DisplayService {
 public:
  void begin();
  DisplayDevice& device();

 private:
  DisplayDevice device_;
};

}  // namespace display
}  // namespace hal