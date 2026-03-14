#include "hal/board/BoardService.h"

#include <Arduino.h>

#include "hal/board/BoardConfig.h"

namespace hal {
namespace board {

void BoardService::begin() {
  pinMode(BoardConfig::kPanelControlPin, OUTPUT);
  digitalWrite(BoardConfig::kPanelControlPin, BoardConfig::kPanelControlLevel ? HIGH : LOW);
}

}  // namespace board
}  // namespace hal