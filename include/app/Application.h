#pragma once

#include "hal/board/BoardService.h"
#include "services/goodwe/GoodweClient.h"
#include "services/network/WifiService.h"
#include "services/time/ClockService.h"
#include "ui/DashboardRenderer.h"

namespace app {

class Application {
 public:
  void begin();
  void update();

 private:
  hal::board::BoardService board_service_;
  services::network::WifiService wifi_service_;
  services::goodwe::GoodweClient goodwe_client_;
  services::time::ClockService clock_service_;
  ui::DashboardRenderer dashboard_renderer_;
};

}  // namespace app