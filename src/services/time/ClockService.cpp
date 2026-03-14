#include "services/time/ClockService.h"

#include "services/time/TimeZoneMap.h"
#include "config/UserConfig.h"

#include <Arduino.h>
#include <string.h>
#include <time.h>

namespace services {
namespace time {

namespace {

int toMinutes(uint8_t hour, uint8_t minute) {
  return static_cast<int>(hour) * 60 + static_cast<int>(minute);
}

const char* resolvePosixTimeZone(const char* tz_id) {
  if (tz_id == nullptr || tz_id[0] == '\0') {
    return "UTC0";
  }

  const char* mapped = config::tzmap::findPosixTimeZone(tz_id);
  if (mapped != nullptr) {
    return mapped;
  }

  if (strchr(tz_id, '/') != nullptr) {
    return "UTC0";
  }

  if (strcmp(tz_id, "UTC") == 0) {
    return "UTC0";
  }

  return tz_id;
}

}  // namespace

void ClockService::begin() {
  ntp_initialized_ = false;
  last_eval_ms_ = 0;
  display_enabled_by_schedule_ = true;
}

void ClockService::update(bool wifi_connected, uint32_t now_ms) {
  if (!config::UserConfig::DisplaySchedule::kEnabled) {
    display_enabled_by_schedule_ = true;
    return;
  }

  if (wifi_connected && !ntp_initialized_) {
    configTzTime(
        resolvePosixTimeZone(config::UserConfig::DisplaySchedule::kTimeZoneId),
        config::UserConfig::DisplaySchedule::kNtpServer1,
        config::UserConfig::DisplaySchedule::kNtpServer2);
    ntp_initialized_ = true;
  }

  if (static_cast<int32_t>(now_ms - last_eval_ms_) < 0) {
    last_eval_ms_ = now_ms;
  }
  if (now_ms - last_eval_ms_ < 1000) {
    return;
  }
  last_eval_ms_ = now_ms;

  if (!isTimeValid()) {
    return;
  }

  display_enabled_by_schedule_ = !shouldDisplaySleepNow();
}

bool ClockService::isTimeValid() const {
  const time_t now = ::time(nullptr);
  return now > 1700000000;
}

bool ClockService::displayEnabledBySchedule() const {
  if (!config::UserConfig::DisplaySchedule::kEnabled) {
    return true;
  }
  return display_enabled_by_schedule_;
}

bool ClockService::shouldDisplaySleepNow() const {
  struct tm local_time = {};
  time_t now = ::time(nullptr);
  ::localtime_r(&now, &local_time);

  const int current = local_time.tm_hour * 60 + local_time.tm_min;
  const int off_at = toMinutes(config::UserConfig::DisplaySchedule::kOffHour,
                               config::UserConfig::DisplaySchedule::kOffMinute);
  const int on_at = toMinutes(config::UserConfig::DisplaySchedule::kOnHour,
                              config::UserConfig::DisplaySchedule::kOnMinute);

  if (off_at == on_at) {
    return false;
  }

  if (off_at < on_at) {
    return current >= off_at && current < on_at;
  }

  return current >= off_at || current < on_at;
}

}  // namespace time
}  // namespace services
