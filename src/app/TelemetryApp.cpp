#include "app/TelemetryApp.h"

#include "board/BoardConfig.h"

TelemetryApp::TelemetryApp() : hallSensor(board_config::OH49E_PIN) {}

void TelemetryApp::begin() {
}

void TelemetryApp::loop() {
}
