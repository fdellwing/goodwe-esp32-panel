#include "services/goodwe/GoodweTelemetryParser.h"

namespace services {
namespace goodwe {

namespace {

int16_t readInt16(const uint16_t* regs, uint8_t index) {
  return static_cast<int16_t>(regs[index]);
}

int32_t readInt32(const uint16_t* regs, uint8_t index) {
  const uint32_t value = (static_cast<uint32_t>(regs[index]) << 16) | static_cast<uint32_t>(regs[index + 1]);
  return static_cast<int32_t>(value);
}

uint32_t readUint32(const uint16_t* regs, uint8_t index) {
  const uint32_t value = (static_cast<uint32_t>(regs[index]) << 16) | static_cast<uint32_t>(regs[index + 1]);
  if (value == 0xFFFFFFFFUL) {
    return 0;
  }
  return value;
}

}  // namespace

void applyTelemetryRegisters(const uint16_t* pv_regs,
                             const uint16_t* energy_regs,
                             const uint16_t* active_power_regs,
                             const uint16_t* battery_power_regs,
                             const uint16_t* battery_soc_regs,
                             domain::TelemetrySnapshot& snapshot) {
  const uint32_t ppv1 = readUint32(pv_regs, 0);   // 35105..35106
  const uint32_t ppv2 = readUint32(pv_regs, 4);   // 35109..35110
  const uint32_t ppv3 = readUint32(pv_regs, 8);   // 35113..35114
  const uint32_t ppv4 = readUint32(pv_regs, 12);  // 35117..35118
  const int16_t active_power = readInt16(active_power_regs, 0);
  const int32_t battery_power = readInt32(battery_power_regs, 0);
  const int32_t house_consumption =
      static_cast<int32_t>(ppv1 + ppv2 + ppv3 + ppv4) + battery_power - active_power;

  snapshot.pv1_power_watts = static_cast<float>(ppv1);
  snapshot.pv2_power_watts = static_cast<float>(ppv2);
  snapshot.pv_power_watts = static_cast<float>(ppv1 + ppv2 + ppv3 + ppv4);
  snapshot.e_total_kwh = static_cast<float>(readUint32(energy_regs, 0)) / 10.0F;
  snapshot.e_day_kwh = static_cast<float>(readUint32(energy_regs, 2)) / 10.0F;
  snapshot.house_consumption_watts = house_consumption < 0 ? 0.0F : static_cast<float>(house_consumption);
  // UI-Konvention: + = Netzbezug, - = Einspeisung.
  // Der WR-Wert liefert hier das inverse Vorzeichen.
  snapshot.grid_power_watts = -static_cast<float>(active_power);
  snapshot.battery_power_watts = static_cast<float>(battery_power);
  snapshot.battery_soc_percent = static_cast<float>(battery_soc_regs[0]);
  snapshot.valid = true;
}

}  // namespace goodwe
}  // namespace services
