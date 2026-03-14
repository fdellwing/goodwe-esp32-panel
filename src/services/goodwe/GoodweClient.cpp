#include "services/goodwe/GoodweClient.h"

#include <Arduino.h>
#include <WiFiClient.h>

#include "services/goodwe/GoodweConfig.h"
#include "services/goodwe/GoodweTelemetryParser.h"

namespace services {
namespace goodwe {

namespace {

constexpr uint8_t kUnitId = 0xF7;
constexpr uint16_t kPvBaseRegister = 35105;
constexpr uint16_t kPvRegisterCount = 16;
constexpr uint16_t kEnergyRegister = 35191;
constexpr uint16_t kEnergyRegisterCount = 4;
constexpr uint16_t kActivePowerRegister = 35140;
constexpr uint16_t kActivePowerCount = 1;
constexpr uint16_t kBatteryPowerRegister = 35182;
constexpr uint16_t kBatteryPowerCount = 2;
constexpr uint16_t kBatterySocRegister = 37007;
constexpr uint16_t kBatterySocCount = 1;

bool isZeroIp(const IPAddress& ip) {
  return ip == IPAddress(0, 0, 0, 0);
}

}  // namespace

void GoodweClient::begin() {
  snapshot_ = {};
  snapshot_.inverter_model = GoodweConfig::kModel;
  snapshot_.inverter_port = GoodweConfig::kModbusPort;
  snapshot_.inverter_ip = GoodweConfig::inverterIp();
  snapshot_.inverter_reachable = false;
  snapshot_.inverter_checking = false;

  last_probe_ms_ = 0;
  transaction_id_ = 1;
}

void GoodweClient::update(bool wifi_connected) {
  const uint32_t now = millis();

  if (!wifi_connected) {
    snapshot_.inverter_checking = false;
    snapshot_.inverter_reachable = false;
    snapshot_.updated_at_ms = now;
    return;
  }

  const bool probe_due = last_probe_ms_ == 0 || (now - last_probe_ms_ >= GoodweConfig::kProbeIntervalMs);
  if (!probe_due) {
    return;
  }

  snapshot_.inverter_checking = true;
  snapshot_.inverter_reachable = probeAndReadTelemetry();
  snapshot_.inverter_checking = false;
  last_probe_ms_ = now;

  snapshot_.updated_at_ms = now;
}

domain::TelemetrySnapshot GoodweClient::latestSnapshot() const {
  return snapshot_;
}

bool GoodweClient::probeAndReadTelemetry() {
  if (!isValidInverterIp(snapshot_.inverter_ip)) {
    return false;
  }

  WiFiClient client;
  client.setTimeout(GoodweConfig::kProbeTimeoutMs);

  const bool connected =
      client.connect(snapshot_.inverter_ip, snapshot_.inverter_port, GoodweConfig::kProbeTimeoutMs);
  if (connected) {
    const bool data_ok = readTelemetryRegisters(client);
    client.stop();
    return data_ok;
  }

  return false;
}

bool GoodweClient::readHoldingRegisters(WiFiClient& client,
                                        uint16_t start_register,
                                        uint16_t count,
                                        uint16_t* out_registers) {
  if (count == 0 || out_registers == nullptr) {
    return false;
  }

  const uint16_t tx_id = transaction_id_++;
  uint8_t request[12] = {0};
  request[0] = static_cast<uint8_t>((tx_id >> 8) & 0xFF);
  request[1] = static_cast<uint8_t>(tx_id & 0xFF);
  request[2] = 0x00;
  request[3] = 0x00;
  request[4] = 0x00;
  request[5] = 0x06;
  request[6] = kUnitId;
  request[7] = 0x03;
  request[8] = static_cast<uint8_t>((start_register >> 8) & 0xFF);
  request[9] = static_cast<uint8_t>(start_register & 0xFF);
  request[10] = static_cast<uint8_t>((count >> 8) & 0xFF);
  request[11] = static_cast<uint8_t>(count & 0xFF);

  if (client.write(request, sizeof(request)) != sizeof(request)) {
    return false;
  }

  uint8_t header[7] = {0};
  if (client.readBytes(header, sizeof(header)) != sizeof(header)) {
    return false;
  }

  const uint16_t rx_tx_id = (static_cast<uint16_t>(header[0]) << 8) | header[1];
  if (rx_tx_id != tx_id) {
    return false;
  }

  uint8_t function_code = 0;
  if (client.readBytes(&function_code, 1) != 1) {
    return false;
  }

  if (function_code != 0x03) {
    uint8_t exception_code = 0;
    client.readBytes(&exception_code, 1);
    (void)exception_code;
    return false;
  }

  uint8_t byte_count = 0;
  if (client.readBytes(&byte_count, 1) != 1) {
    return false;
  }

  if (byte_count != static_cast<uint8_t>(count * 2)) {
    return false;
  }

  uint8_t data[128] = {0};
  if (byte_count > sizeof(data)) {
    return false;
  }
  if (client.readBytes(data, byte_count) != byte_count) {
    return false;
  }

  for (uint16_t i = 0; i < count; ++i) {
    out_registers[i] = (static_cast<uint16_t>(data[i * 2]) << 8) | data[i * 2 + 1];
  }

  return true;
}

bool GoodweClient::readTelemetryRegisters(WiFiClient& client) {
  uint16_t pv_regs[kPvRegisterCount] = {0};
  uint16_t energy_regs[kEnergyRegisterCount] = {0};
  uint16_t active_power_regs[kActivePowerCount] = {0};
  uint16_t battery_power_regs[kBatteryPowerCount] = {0};
  uint16_t battery_regs[kBatterySocCount] = {0};

  if (!readHoldingRegisters(client, kPvBaseRegister, kPvRegisterCount, pv_regs)) {
    return false;
  }
  if (!readHoldingRegisters(client, kEnergyRegister, kEnergyRegisterCount, energy_regs)) {
    return false;
  }
  if (!readHoldingRegisters(client, kActivePowerRegister, kActivePowerCount, active_power_regs)) {
    return false;
  }
  if (!readHoldingRegisters(client, kBatteryPowerRegister, kBatteryPowerCount, battery_power_regs)) {
    return false;
  }
  if (!readHoldingRegisters(client, kBatterySocRegister, kBatterySocCount, battery_regs)) {
    return false;
  }

  applyTelemetryRegisters(
      pv_regs,
      energy_regs,
      active_power_regs,
      battery_power_regs,
      battery_regs,
      snapshot_);

  return true;
}

bool GoodweClient::isValidInverterIp(const IPAddress& ip) const {
  return !isZeroIp(ip);
}

}  // namespace goodwe
}  // namespace services