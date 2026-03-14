#pragma once

#include "domain/NetworkSnapshot.h"
#include "domain/TelemetrySnapshot.h"
#include "hal/display/DisplayService.h"

namespace ui {

class DashboardRenderer {
 public:
  void begin();
  void setDisplayEnabled(bool enabled);
  bool isDisplayEnabled() const;
  void renderNetworkStatus(const domain::NetworkSnapshot& snapshot);
  void renderTelemetry(const domain::TelemetrySnapshot& snapshot);

 private:
    void drawLeftPanel(LovyanGFX& canvas,
                       const domain::TelemetrySnapshot& snapshot,
                       int32_t x,
                       int32_t y,
                       int32_t w,
                       int32_t h);
    void drawFlowPanel(LovyanGFX& canvas,
                       const domain::TelemetrySnapshot& snapshot,
                       int32_t flow_center_x,
                       float& soc_out,
                       uint16_t& soc_color_out);
    void drawRightPanel(LovyanGFX& canvas,
                        const domain::TelemetrySnapshot& snapshot,
                        int32_t x,
                        int32_t y,
                        int32_t w,
                        int32_t h,
                        float soc,
                        uint16_t soc_color);
    void drawStatusBanner(LovyanGFX& canvas, const domain::TelemetrySnapshot& snapshot, int32_t screen_width);

  hal::display::DisplayService display_service_;
  lgfx::LGFX_Sprite buf_;
  bool display_enabled_ = true;
};

}  // namespace ui