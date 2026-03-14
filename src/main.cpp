#include <Arduino.h>

#include "app/Application.h"

namespace {
app::Application application;
}

void setup() {
  application.begin();
}

void loop() {
  application.update();
  delay(50);
}