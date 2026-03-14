#include "app/Application.h"

#include "config/UserConfig.h"

#include <Arduino.h>

namespace app {

void Application::begin() {
  Serial.begin(115200);
  delay(250);

  board_service_.begin();
  wifi_service_.begin();
  goodwe_client_.begin();
  clock_service_.begin();

  dashboard_renderer_.begin();
  dashboard_renderer_.renderNetworkStatus(wifi_service_.snapshot());
  dashboard_renderer_.renderTelemetry(goodwe_client_.latestSnapshot());

  Serial.println("Application started");
}

void Application::update() {
  wifi_service_.update();
  const bool wifi_connected = wifi_service_.isConnected();
  goodwe_client_.update(wifi_connected);

  // Feste UI-Cadence reduziert sichtbares Tearing bei RGB-Panels.
  constexpr uint32_t kUiRefreshMs = config::UserConfig::Ui::kRefreshIntervalMs;
  static uint32_t next_refresh_ms = 0;
  const uint32_t now = millis();

  clock_service_.update(wifi_connected, now);
  dashboard_renderer_.setDisplayEnabled(clock_service_.displayEnabledBySchedule());

  if (next_refresh_ms == 0) {
    next_refresh_ms = now;
  }

  if (static_cast<int32_t>(now - next_refresh_ms) < 0) {
    return;
  }

  do {
    next_refresh_ms += kUiRefreshMs;
  } while (static_cast<int32_t>(now - next_refresh_ms) >= 0);

  if (!dashboard_renderer_.isDisplayEnabled()) {
    return;
  }

  dashboard_renderer_.renderNetworkStatus(wifi_service_.snapshot());
  dashboard_renderer_.renderTelemetry(goodwe_client_.latestSnapshot());
}

}  // namespace app