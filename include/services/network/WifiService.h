#pragma once

#include "domain/NetworkSnapshot.h"

namespace services {
namespace network {

class WifiService {
 public:
  void begin();
  void update();
  bool isConnected() const;
  domain::NetworkSnapshot snapshot() const;

 private:
  void refreshSnapshot();
  void beginConnectionAttempt();

  bool connected_ = false;
  bool connecting_ = false;
  uint32_t connect_started_at_ms_ = 0;
  uint32_t last_attempt_at_ms_ = 0;
  domain::NetworkSnapshot snapshot_{};
};

}  // namespace network
}  // namespace services