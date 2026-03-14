#pragma once

#include <IPAddress.h>
#include <stdint.h>

namespace domain {

struct NetworkSnapshot {
  bool connected = false;
  bool connecting = false;
  const char* ssid = "";
  IPAddress ip{};
  IPAddress subnet{};
  IPAddress gateway{};
  IPAddress dns1{};
  IPAddress dns2{};
  int32_t rssi_dbm = 0;
  uint8_t channel = 0;
  uint32_t updated_at_ms = 0;
};

}  // namespace domain