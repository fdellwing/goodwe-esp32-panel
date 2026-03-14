#include "services/network/WifiService.h"

#include <Arduino.h>
#include <WiFi.h>

#include "services/network/WifiConfig.h"

namespace services {
namespace network {

void WifiService::begin() {
  WiFi.mode(WIFI_STA);
  WiFi.persistent(false);
  WiFi.setSleep(false);
  WiFi.setAutoReconnect(true);
  WiFi.setHostname(WifiConfig::kHostname);

  snapshot_.ssid = WifiConfig::kSsid;
  connected_ = false;
  connecting_ = false;
  connect_started_at_ms_ = 0;
  last_attempt_at_ms_ = 0;

  beginConnectionAttempt();
}

void WifiService::update() {
  const wl_status_t status = WiFi.status();
  connected_ = status == WL_CONNECTED;

  if (connected_) {
    connecting_ = false;
    refreshSnapshot();
    return;
  }

  const uint32_t now = millis();
  const bool timed_out = connecting_ && (now - connect_started_at_ms_ >= WifiConfig::kConnectTimeoutMs);
  const bool retry_due = !connecting_ && (last_attempt_at_ms_ == 0 || now - last_attempt_at_ms_ >= WifiConfig::kReconnectIntervalMs);

  if (timed_out) {
    Serial.println("WiFi connect timeout, retrying");
    connecting_ = false;
  }

  if (retry_due || !connecting_) {
    beginConnectionAttempt();
  }

  refreshSnapshot();
}

bool WifiService::isConnected() const {
  return connected_;
}

domain::NetworkSnapshot WifiService::snapshot() const {
  return snapshot_;
}

void WifiService::refreshSnapshot() {
  snapshot_.ssid = WifiConfig::kSsid;
  snapshot_.connected = connected_;
  snapshot_.connecting = connecting_;
  snapshot_.updated_at_ms = millis();

  if (!connected_) {
    snapshot_.ip = IPAddress();
    snapshot_.subnet = IPAddress();
    snapshot_.gateway = IPAddress();
    snapshot_.dns1 = IPAddress();
    snapshot_.dns2 = IPAddress();
    snapshot_.rssi_dbm = 0;
    snapshot_.channel = 0;
    return;
  }

  snapshot_.ip = WiFi.localIP();
  snapshot_.subnet = WiFi.subnetMask();
  snapshot_.gateway = WiFi.gatewayIP();
  snapshot_.dns1 = WiFi.dnsIP(0);
  snapshot_.dns2 = WiFi.dnsIP(1);
  snapshot_.rssi_dbm = WiFi.RSSI();
  snapshot_.channel = WiFi.channel();
}

void WifiService::beginConnectionAttempt() {
  Serial.printf("Connecting to WiFi SSID '%s'\n", WifiConfig::kSsid);
  WiFi.disconnect(false, false);
  WiFi.begin(WifiConfig::kSsid, WifiConfig::kPassword);

  connecting_ = true;
  connected_ = false;
  connect_started_at_ms_ = millis();
  last_attempt_at_ms_ = connect_started_at_ms_;
  refreshSnapshot();
}

}  // namespace network
}  // namespace services