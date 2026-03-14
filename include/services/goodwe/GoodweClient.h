#pragma once

#include <IPAddress.h>

#include "domain/TelemetrySnapshot.h"

class WiFiClient;

namespace services {
namespace goodwe {

class GoodweClient {
 public:
  void begin();
  void update(bool wifi_connected);
  domain::TelemetrySnapshot latestSnapshot() const;

 private:
  bool probeAndReadTelemetry();
  bool readHoldingRegisters(WiFiClient& client, uint16_t start_register, uint16_t count, uint16_t* out_registers);
  bool readTelemetryRegisters(WiFiClient& client);
  bool isValidInverterIp(const IPAddress& ip) const;

  domain::TelemetrySnapshot snapshot_{};
  uint32_t last_probe_ms_ = 0;
  uint16_t transaction_id_ = 1;
};

}  // namespace goodwe
}  // namespace services