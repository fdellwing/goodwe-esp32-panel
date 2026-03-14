#pragma once

#include <stdint.h>

namespace config {

struct UserConfig {
  struct Wifi {
    static constexpr const char* kSsid = "YOUR_WIFI_SSID";
    static constexpr const char* kPassword = "YOUR_WIFI_PASSWORD";
    static constexpr const char* kHostname = "goodwe-panel";
    static constexpr uint32_t kReconnectIntervalMs = 10000;
    static constexpr uint32_t kConnectTimeoutMs = 20000;
  };

  struct Inverter {
    static constexpr const char* kModel = "YOUR_INVERTER_MODEL";
    static constexpr uint16_t kModbusPort = 502;
    static constexpr uint32_t kProbeIntervalMs = 60000;
    static constexpr uint16_t kProbeTimeoutMs = 1200;
    static constexpr uint8_t kIpA = 192;
    static constexpr uint8_t kIpB = 168;
    static constexpr uint8_t kIpC = 1;
    static constexpr uint8_t kIpD = 100;
  };

  struct Ui {
    static constexpr const char* kPv1Label = "String 1";
    static constexpr const char* kPv2Label = "String 2";
    static constexpr uint32_t kRefreshIntervalMs = 1200;
  };

  struct DisplaySchedule {
    static constexpr bool kEnabled = true;
    static constexpr uint8_t kOffHour = 22;
    static constexpr uint8_t kOffMinute = 00;
    static constexpr uint8_t kOnHour = 06;
    static constexpr uint8_t kOnMinute = 00;

    static constexpr const char* kTimeZoneId = "Europe/Berlin";
    static constexpr const char* kNtpServer1 = "pool.ntp.org";
    static constexpr const char* kNtpServer2 = "time.nist.gov";
  };
};

}  // namespace config
