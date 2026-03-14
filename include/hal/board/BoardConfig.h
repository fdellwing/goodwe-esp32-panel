#pragma once

#include <stdint.h>

namespace hal {
namespace board {

struct BoardConfig {
  static constexpr int8_t kPanelControlPin = 38;
  static constexpr bool kPanelControlLevel = false;
};

}  // namespace board
}  // namespace hal