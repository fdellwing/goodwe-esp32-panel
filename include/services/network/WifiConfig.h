#pragma once

#include "config/UserConfig.h"

#include <stdint.h>

namespace services {
namespace network {

struct WifiConfig {
  static constexpr const char* kSsid = config::UserConfig::Wifi::kSsid;
  static constexpr const char* kPassword = config::UserConfig::Wifi::kPassword;
  static constexpr const char* kHostname = config::UserConfig::Wifi::kHostname;
  static constexpr uint32_t kReconnectIntervalMs = config::UserConfig::Wifi::kReconnectIntervalMs;
  static constexpr uint32_t kConnectTimeoutMs = config::UserConfig::Wifi::kConnectTimeoutMs;
};

}  // namespace network
}  // namespace services