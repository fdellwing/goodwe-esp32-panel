#pragma once

#include <stdint.h>

namespace services {
namespace time {

class ClockService {
 public:
  void begin();
  void update(bool wifi_connected, uint32_t now_ms);
  bool isTimeValid() const;
  bool displayEnabledBySchedule() const;

 private:
  bool shouldDisplaySleepNow() const;
  bool ntp_initialized_ = false;
  uint32_t last_eval_ms_ = 0;
  bool display_enabled_by_schedule_ = true;
};

}  // namespace time
}  // namespace services
