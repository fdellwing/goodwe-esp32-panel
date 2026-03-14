#include "ui/DashboardRenderer.h"

#include "config/UserConfig.h"
#include "ui/UiStrings.h"
#include "ui/UiTheme.h"

#include <Arduino.h>
#include <math.h>
#include <time.h>

namespace ui {

namespace {
using namespace ui::theme;
using namespace ui::strings;

String formatPower(float watts) {
  const float abs_w = fabsf(watts);
  if (abs_w >= 1000.0F) {
    return String(watts / 1000.0F, 2) + " kW";
  }
  return String(watts, 0) + " W";
}

const char* gridState(float grid_power_watts) {
  if (grid_power_watts > 80.0F) {
    return kGridStateImport;
  }
  if (grid_power_watts < -80.0F) {
    return kGridStateExport;
  }
  return kGridStateIdle;
}

const char* batteryState(float battery_power_watts) {
  if (battery_power_watts > 80.0F) {
    return kBatteryStateDischarge;
  }
  if (battery_power_watts < -80.0F) {
    return kBatteryStateCharge;
  }
  return kBatteryStateIdle;
}

uint16_t statusColor(bool connected, bool connecting) {
  if (connected) {
    return kGood;
  }
  if (connecting) {
    return kWarn;
  }
  return kBad;
}

String currentTimeLabel() {
  time_t now = time(nullptr);
  if (now <= 1700000000) {
    return kHeaderDateTimeUnavailable;
  }

  struct tm local_time = {};
  localtime_r(&now, &local_time);

  char buf[40];
  snprintf(
    buf,
    sizeof(buf),
    "Datum: %02d.%02d.%04d  Zeit: %02d:%02d",
    local_time.tm_mday,
    local_time.tm_mon + 1,
    local_time.tm_year + 1900,
    local_time.tm_hour,
    local_time.tm_min);
  return String(buf);
}

void drawSunIcon(LovyanGFX& d, int32_t cx, int32_t cy) {
  d.fillCircle(cx, cy, 12, kSolarFill);
  d.drawCircle(cx, cy, 12, kSolarBorder);
  for (int32_t i = 0; i < 8; ++i) {
    const float angle = (PI / 4.0F) * static_cast<float>(i);
    const int32_t x1 = cx + static_cast<int32_t>(cosf(angle) * 17.0F);
    const int32_t y1 = cy + static_cast<int32_t>(sinf(angle) * 17.0F);
    const int32_t x2 = cx + static_cast<int32_t>(cosf(angle) * 25.0F);
    const int32_t y2 = cy + static_cast<int32_t>(sinf(angle) * 25.0F);
    d.drawLine(x1, y1, x2, y2, kSolarBorder);
  }
}

void drawHouseIcon(LovyanGFX& d, int32_t x, int32_t y, uint16_t color) {
  d.drawTriangle(x + 1,  y + 20, x + 20, y + 0, x + 39, y + 20, color);
  d.drawRect(x + 5, y + 20, 30, 32, color);
  d.drawRect(x + 11, y + 36, 12, 16, color);
}

void drawPylonIcon(LovyanGFX& d, int32_t x, int32_t y, uint16_t color) {
  d.drawLine(x + 20, y + 2,  x + 20, y + 64, color);
  d.drawLine(x + 21, y + 2,  x + 21, y + 64, color);
  d.drawLine(x + 5,  y + 16, x + 36, y + 16, color);
  d.drawLine(x + 5,  y + 16, x + 1,  y + 32, color);
  d.drawLine(x + 36, y + 16, x + 40, y + 32, color);
}

void drawBatteryIcon(LovyanGFX& d, int32_t x, int32_t y, int32_t soc_pct, uint16_t color) {
  constexpr int32_t bw = 32;
  constexpr int32_t bh = 54;
  d.fillRect(x + 10, y, 12, 5, color);
  d.drawRect(x, y + 4, bw, bh, color);
  const int32_t fill_h = static_cast<int32_t>((static_cast<float>(soc_pct) / 100.0F) * (bh - 4));
  if (fill_h > 0) {
    d.fillRect(x + 2, y + 4 + (bh - 2) - fill_h, bw - 4, fill_h, color);
  }
  const int32_t text_y = y + 4 + bh / 2;
  const int32_t fill_top_y = y + 4 + (bh - 2) - fill_h;
  const bool text_on_fill = fill_h > 0 && text_y >= fill_top_y;
  d.setTextDatum(middle_center);
  d.setTextColor(text_on_fill ? TFT_BLACK : color, text_on_fill ? color : kCard);
  d.setFont(&fonts::Font0);
  d.drawString(String(soc_pct) + "%", x + bw / 2, text_y);
}

}  // namespace

void DashboardRenderer::begin() {
  display_service_.begin();
  auto& hw = display_service_.device();
  hw.setBrightness(255);
  display_enabled_ = true;
  buf_.setPsram(true);
  buf_.createSprite(hw.width(), hw.height());
  buf_.fillScreen(kBgTop);
}

void DashboardRenderer::setDisplayEnabled(bool enabled) {
  if (display_enabled_ == enabled) {
    return;
  }
  display_enabled_ = enabled;
  auto& hw = display_service_.device();
  hw.setBrightness(enabled ? 255 : 0);
}

bool DashboardRenderer::isDisplayEnabled() const {
  return display_enabled_;
}

void DashboardRenderer::renderNetworkStatus(const domain::NetworkSnapshot& snapshot) {
  auto& hw = display_service_.device();
  auto& canvas = buf_;

  canvas.fillRect(0, 0, hw.width(), 100, kBgBottom);
  canvas.fillRect(0, 0, hw.width(), 5, kTitle);
  canvas.fillRect(0, 95, hw.width(), 5, kCardAlt);

  canvas.setTextDatum(top_left);
  drawSunIcon(canvas, 36, 41);
  canvas.setTextColor(kText, kBgBottom);
  canvas.setFont(&fonts::Font4);
  canvas.drawString(kHeaderTitle, 78, 18);
  canvas.setTextColor(kMuted, kBgBottom);
  canvas.setFont(&fonts::Font0);
  canvas.drawString(kHeaderSubtitle, 80, 60);

  canvas.setTextDatum(top_center);
  canvas.setTextColor(kMuted, kBgBottom);
  canvas.setFont(&fonts::Font0);
  canvas.drawString(currentTimeLabel(), hw.width() / 2, 12);
  canvas.setTextDatum(top_left);

  const uint16_t wifi_col = statusColor(snapshot.connected, snapshot.connecting);
  constexpr int32_t chip_x = 588;
  constexpr int32_t chip_y = 14;
  constexpr int32_t chip_w = 204;
  canvas.fillRoundRect(chip_x, chip_y, chip_w, 72, 12, kCard);
  canvas.drawRoundRect(chip_x, chip_y, chip_w, 72, 12, wifi_col);
  canvas.fillCircle(chip_x + 22, chip_y + 24, 7, wifi_col);
  canvas.setTextColor(wifi_col, kCard);
  canvas.setFont(&fonts::Font2);
  canvas.setTextDatum(middle_left);
  if (snapshot.connected) {
    canvas.drawString(kWifiConnected, chip_x + 38, chip_y + 24);
  } else if (snapshot.connecting) {
    canvas.drawString(kWifiConnecting, chip_x + 38, chip_y + 24);
  } else {
    canvas.drawString(kWifiDisconnected, chip_x + 38, chip_y + 24);
  }
  canvas.setTextDatum(top_left);
  canvas.setTextColor(kMuted, kCard);
  canvas.setFont(&fonts::Font0);
  canvas.drawString(String(kWifiIpPrefix) + snapshot.ip.toString(), chip_x + 38, chip_y + 46);

}
namespace {
void drawNode(LovyanGFX& d, int32_t x, int32_t y, int32_t w, int32_t h,
              uint16_t fill, uint16_t border,
              const char* label, uint16_t label_color,
              const char* value, uint16_t value_color,
              int32_t& cx_out, int32_t& cy_out) {
  d.fillRoundRect(x, y, w, h, 10, fill);
  d.drawRoundRect(x, y, w, h, 10, border);
  cx_out = x + w / 2;
  cy_out = y + h / 2;
  d.setTextDatum(top_center);
  d.setTextColor(label_color, fill);
  d.setFont(&fonts::Font0);
  d.drawString(label, cx_out, y + 6);
  d.setTextColor(value_color, fill);
  d.setFont(&fonts::Font2);
  d.drawString(value, cx_out, y + 20);
}

void drawFlowArrow(LovyanGFX& d, int32_t fx, int32_t fy, int32_t tx, int32_t ty,
                   int direction, uint16_t color) {
  d.drawLine(fx, fy, tx, ty, color);

  const int32_t ax = (direction > 0) ? tx : fx;
  const int32_t ay = (direction > 0) ? ty : fy;
  const int32_t bx = (direction > 0) ? fx : tx;
  const int32_t by = (direction > 0) ? fy : ty;

  const float ddx = static_cast<float>(ax - bx);
  const float ddy = static_cast<float>(ay - by);
  const float len = sqrtf(ddx * ddx + ddy * ddy);
  if (len < 1.0F) return;
  const float ux = ddx / len;
  const float uy = ddy / len;
  const float px = -uy;
  const float py = ux;
  const int32_t head = 9;
  const int32_t wing = 5;
  d.fillTriangle(
    ax, ay,
    static_cast<int32_t>(ax - head * ux + wing * px),
    static_cast<int32_t>(ay - head * uy + wing * py),
    static_cast<int32_t>(ax - head * ux - wing * px),
    static_cast<int32_t>(ay - head * uy - wing * py),
    color);
}

}  // namespace (inner)

void DashboardRenderer::renderTelemetry(const domain::TelemetrySnapshot& snapshot) {
  auto& hw = display_service_.device();
  auto& canvas = buf_;
  canvas.setTextDatum(top_left);
  canvas.fillRect(0, 100, hw.width(), hw.height() - 100, kBgTop);

  constexpr int32_t lx = 8;
  constexpr int32_t ly = 108;
  constexpr int32_t lw = 204;
  constexpr int32_t lh = 348;
  constexpr int32_t rx = 588;
  constexpr int32_t rc_w = 204;
  constexpr int32_t rc_h = 108;
  constexpr int32_t fc_left = lx + lw + 8;
  constexpr int32_t fc_right = rx - 8;
  constexpr int32_t flow_center_x = (fc_left + fc_right) / 2;

  float soc = 0.0F;
  uint16_t soc_color = kGood;

  drawLeftPanel(canvas, snapshot, lx, ly, lw, lh);
  drawFlowPanel(canvas, snapshot, flow_center_x, soc, soc_color);
  drawRightPanel(canvas, snapshot, rx, ly, rc_w, rc_h, soc, soc_color);
  drawStatusBanner(canvas, snapshot, hw.width());

  canvas.pushSprite(&hw, 0, 0);
}

void DashboardRenderer::drawLeftPanel(LovyanGFX& canvas,
                                      const domain::TelemetrySnapshot& snapshot,
                                      int32_t x,
                                      int32_t y,
                                      int32_t w,
                                      int32_t h) {
  canvas.fillRoundRect(x, y, w, h, 14, kCard);
  canvas.drawRoundRect(x, y, w, h, 14, kCardAlt);

  canvas.setTextColor(kMuted, kCard);
  canvas.setFont(&fonts::Font0);
  canvas.drawString(kLabelSolarPower, x + 12, y + 10);

  canvas.setTextColor(kTitle, kCard);
  canvas.setFont(&fonts::Font4);
  canvas.drawString(formatPower(snapshot.pv_power_watts), x + 12, y + 28);

  canvas.setTextColor(kMuted, kCard);
  canvas.setFont(&fonts::Font0);
  canvas.drawString(kLabelEnergyToday, x + 12, y + 78);
  canvas.setTextColor(kText, kCard);
  canvas.setFont(&fonts::Font2);
  canvas.drawString(String(snapshot.e_day_kwh, 1) + " kWh", x + 12, y + 92);

  canvas.drawLine(x + 12, y + 112, x + w - 12, y + 112, kCardAlt);

  canvas.setTextColor(kMuted, kCard);
  canvas.setFont(&fonts::Font0);
  canvas.drawString(kLabelEnergyTotal, x + 12, y + 124);
  canvas.setTextColor(kText, kCard);
  canvas.setFont(&fonts::Font2);
  {
    const float total = snapshot.e_total_kwh;
    const String total_str = (total >= 1000.0F)
        ? (String(total / 1000.0F, 2) + " MWh")
        : (String(total, 1) + " kWh");
    canvas.drawString(total_str, x + 12, y + 138);
  }

  canvas.drawLine(x + 12, y + 158, x + w - 12, y + 158, kCardAlt);

  canvas.setTextColor(kWarn, kCard);
  canvas.setFont(&fonts::Font0);
  canvas.drawString(config::UserConfig::Ui::kPv1Label, x + 12, y + 170);
  canvas.setTextColor(kText, kCard);
  canvas.setFont(&fonts::Font2);
  canvas.drawString(formatPower(snapshot.pv1_power_watts), x + 12, y + 184);

  canvas.drawLine(x + 12, y + 208, x + w - 12, y + 208, kCardAlt);

  canvas.setTextColor(kWarn, kCard);
  canvas.setFont(&fonts::Font0);
  canvas.drawString(config::UserConfig::Ui::kPv2Label, x + 12, y + 220);
  canvas.setTextColor(kText, kCard);
  canvas.setFont(&fonts::Font2);
  canvas.drawString(formatPower(snapshot.pv2_power_watts), x + 12, y + 234);

  canvas.drawLine(x + 12, y + 258, x + w - 12, y + 258, kCardAlt);

  String ts_label;
  if (!snapshot.valid || snapshot.updated_at_ms == 0) {
    ts_label = kLabelNoData;
  } else {
    const uint32_t age_s = (millis() - snapshot.updated_at_ms) / 1000;
    ts_label = (age_s < 60)
        ? String("vor ") + String(age_s) + kLabelAgoSec
        : String("vor ") + String(age_s / 60) + kLabelAgoMin;
  }

  String pv_cover_label;
  if (snapshot.house_consumption_watts > 80.0F) {
    const float cover = (snapshot.pv_power_watts / snapshot.house_consumption_watts) * 100.0F;
    const int32_t cover_pct = static_cast<int32_t>(
        cover < 0.0F ? 0.0F : (cover > 100.0F ? 100.0F : cover) + 0.5F);
    pv_cover_label = String(cover_pct) + " %";
  } else {
    pv_cover_label = snapshot.pv_power_watts > 80.0F ? "100 %" : "0 %";
  }

  canvas.setTextColor(kMuted, kCard);
  canvas.setFont(&fonts::Font0);
  canvas.drawString(kLabelPvCoverage, x + 12, y + 270);
  canvas.setTextColor(kText, kCard);
  canvas.setFont(&fonts::Font2);
  canvas.drawString(pv_cover_label, x + 12, y + 282);
  canvas.drawLine(x + 12, y + 306, x + w - 12, y + 306, kCardAlt);
  canvas.setTextColor(kMuted, kCard);
  canvas.setFont(&fonts::Font0);
  canvas.drawString(kLabelLastUpdate, x + 12, y + 318);
  canvas.setTextColor(kText, kCard);
  canvas.setFont(&fonts::Font0);
  canvas.drawString(ts_label, x + 12, y + 332);
}

void DashboardRenderer::drawFlowPanel(LovyanGFX& canvas,
                                      const domain::TelemetrySnapshot& snapshot,
                                      int32_t flow_center_x,
                                      float& soc_out,
                                      uint16_t& soc_color_out) {
  soc_out = snapshot.battery_soc_percent < 0.0F ? 0.0F
                                                 : (snapshot.battery_soc_percent > 100.0F ? 100.0F : snapshot.battery_soc_percent);
  soc_color_out = (soc_out <= 10.0F) ? kBad : (soc_out <= 30.0F) ? kWarn : kGood;

  constexpr int32_t nd_w = 150;
  constexpr int32_t nd_h = 52;

  const int32_t sun_x = flow_center_x - nd_w / 2;
  const int32_t sun_y = 116;
  const int32_t haus_x = flow_center_x - nd_w / 2;
  const int32_t haus_y = 244;
  const int32_t netz_x = flow_center_x - nd_w - 16;
  const int32_t netz_y = 364;
  const int32_t bat_x = flow_center_x + 16;
  const int32_t bat_y = 364;

  int32_t sun_cx, sun_cy, haus_cx, haus_cy, netz_cx, netz_cy, bat_cx, bat_cy;

  drawNode(canvas, sun_x, sun_y, nd_w, nd_h, kCard, kSolarBorder,
           kNodeSun, kMuted, formatPower(snapshot.pv_power_watts).c_str(), kSolarBorder,
           sun_cx, sun_cy);
  drawNode(canvas, haus_x, haus_y, nd_w, nd_h, kCard, kHouseBorder,
           kNodeHouse, kMuted, formatPower(snapshot.house_consumption_watts).c_str(), kHouseBorder,
           haus_cx, haus_cy);
  drawNode(canvas, netz_x, netz_y, nd_w, nd_h, kCard, kGridBorder,
           kNodeGrid, kMuted, formatPower(fabsf(snapshot.grid_power_watts)).c_str(), kGridBorder,
           netz_cx, netz_cy);

  const String bat_label = String(static_cast<int>(soc_out + 0.5F))
                           + "% | " + formatPower(fabsf(snapshot.battery_power_watts));
  drawNode(canvas, bat_x, bat_y, nd_w, nd_h, kCard, soc_color_out,
           kNodeBattery, kMuted, bat_label.c_str(), soc_color_out,
           bat_cx, bat_cy);

  drawFlowArrow(canvas, sun_cx, sun_y + nd_h, haus_cx, haus_y, +1, kSolarBorder);

  const bool grid_import = snapshot.grid_power_watts > 80.0F;
  drawFlowArrow(canvas, haus_x + 26, haus_y + nd_h, netz_cx, netz_y,
                grid_import ? -1 : +1, kGridBorder);

  const bool bat_discharging = snapshot.battery_power_watts > 80.0F;
  drawFlowArrow(canvas, haus_x + nd_w - 26, haus_y + nd_h, bat_cx, bat_y,
                bat_discharging ? -1 : +1, soc_color_out);
}

void DashboardRenderer::drawRightPanel(LovyanGFX& canvas,
                                       const domain::TelemetrySnapshot& snapshot,
                                       int32_t x,
                                       int32_t y,
                                       int32_t w,
                                       int32_t h,
                                       float soc,
                                       uint16_t soc_color) {
  canvas.fillRoundRect(x, y, w, h, 12, kCard);
  canvas.drawRoundRect(x, y, w, h, 12, kHouseBorder);
  canvas.setTextDatum(top_left);
  canvas.setTextColor(kMuted, kCard);
  canvas.setFont(&fonts::Font0);
  canvas.drawString(kCardHouseConsumption, x + 10, y + 8);
  drawHouseIcon(canvas, x + 156, y + 30, kHouseBorder);
  canvas.setTextColor(kText, kCard);
  canvas.setFont(&fonts::Font4);
  canvas.drawString(formatPower(snapshot.house_consumption_watts), x + 10, y + 30);

  canvas.fillRoundRect(x, y + 120, w, h, 12, kCard);
  canvas.drawRoundRect(x, y + 120, w, h, 12, kGridBorder);
  canvas.setTextColor(kMuted, kCard);
  canvas.setFont(&fonts::Font0);
  canvas.drawString(kCardGrid, x + 10, y + 128);
  drawPylonIcon(canvas, x + 155, y + 138, kGridBorder);
  canvas.setTextColor(kGridBorder, kCard);
  canvas.drawString(gridState(snapshot.grid_power_watts), x + 10, y + 142);
  canvas.setTextColor(kText, kCard);
  canvas.setFont(&fonts::Font4);
  canvas.drawString(formatPower(fabsf(snapshot.grid_power_watts)), x + 10, y + 160);

  canvas.fillRoundRect(x, y + 240, w, h, 12, kCard);
  canvas.drawRoundRect(x, y + 240, w, h, 12, soc_color);
  canvas.setTextColor(kMuted, kCard);
  canvas.setFont(&fonts::Font0);
  canvas.drawString(kCardBattery, x + 10, y + 248);
  canvas.setTextColor(soc_color, kCard);
  canvas.drawString(batteryState(snapshot.battery_power_watts), x + 10, y + 262);
  canvas.setTextColor(kText, kCard);
  canvas.setFont(&fonts::Font4);
  canvas.drawString(formatPower(fabsf(snapshot.battery_power_watts)), x + 10, y + 280);

  drawBatteryIcon(canvas, x + 162, y + 260, static_cast<int32_t>(soc + 0.5F), soc_color);
}

void DashboardRenderer::drawStatusBanner(LovyanGFX& canvas,
                                         const domain::TelemetrySnapshot& snapshot,
                                         int32_t screen_width) {
  if (!(snapshot.inverter_checking || !snapshot.inverter_reachable || !snapshot.valid)) {
    return;
  }

  canvas.fillRoundRect(8, 426, screen_width - 16, 32, 8, kCardAlt);
  canvas.setTextDatum(top_left);
  canvas.setTextColor(kWarn, kCardAlt);
  canvas.setFont(&fonts::Font2);

  if (snapshot.inverter_checking) {
    canvas.drawString(kStatusUpdating, 22, 432);
  } else if (!snapshot.inverter_reachable) {
    canvas.drawString(kStatusDisconnected, 22, 432);
  } else {
    canvas.drawString(kStatusNoValidData, 22, 432);
  }
}

}  // namespace ui