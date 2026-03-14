#pragma once

#include <IPAddress.h>
#include <stdint.h>

namespace domain {

struct TelemetrySnapshot {
  float pv_power_watts = 0.0F;
  float pv1_power_watts = 0.0F;
  float pv2_power_watts = 0.0F;
  float e_total_kwh = 0.0F;
  float e_day_kwh = 0.0F;
  float house_consumption_watts = 0.0F;
  float grid_power_watts = 0.0F;
  float battery_power_watts = 0.0F;
  float battery_soc_percent = 0.0F;
  bool inverter_reachable = false;
  bool inverter_checking = false;
  const char* inverter_model = "";
  const char* inverter_mac = "";
  uint16_t inverter_port = 0;
  IPAddress inverter_ip{};
  uint32_t updated_at_ms = 0;
  bool valid = false;
};

}  // namespace domain