#pragma once

#include <stdint.h>

#include "domain/TelemetrySnapshot.h"

namespace services {
namespace goodwe {

void applyTelemetryRegisters(const uint16_t* pv_regs,
                             const uint16_t* energy_regs,
                             const uint16_t* active_power_regs,
                             const uint16_t* battery_power_regs,
                             const uint16_t* battery_soc_regs,
                             domain::TelemetrySnapshot& snapshot);

}  // namespace goodwe
}  // namespace services
