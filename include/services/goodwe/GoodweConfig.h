#pragma once

#include "config/UserConfig.h"

#include <IPAddress.h>
#include <stdint.h>

namespace services {
namespace goodwe {

struct GoodweConfig {
  static constexpr const char* kModel = config::UserConfig::Inverter::kModel;
  static constexpr uint16_t kModbusPort = config::UserConfig::Inverter::kModbusPort;
  static constexpr uint32_t kProbeIntervalMs = config::UserConfig::Inverter::kProbeIntervalMs;
  static constexpr uint16_t kProbeTimeoutMs = config::UserConfig::Inverter::kProbeTimeoutMs;

  static IPAddress inverterIp() {
    return IPAddress(
      config::UserConfig::Inverter::kIpA,
      config::UserConfig::Inverter::kIpB,
      config::UserConfig::Inverter::kIpC,
      config::UserConfig::Inverter::kIpD);
  }
};

}  // namespace goodwe
}  // namespace services