#include "EventDetectors.h"

#include "FlightConfig.h"

namespace flight {

bool ConsecutiveCounter::update(bool condition) {
  // TODO
  (void)condition;
  return false;
}

void ConsecutiveCounter::reset() { count_ = 0; }

bool LaunchDetector::update(const FlightEstimate &est) {
  // TODO
  (void)est;
  return false;
}
void LaunchDetector::reset() {}

bool BurnoutDetector::update(const FlightEstimate &est) {
  // TODO
  (void)est;
  return false;
}
void BurnoutDetector::reset() {}

bool ApogeeDetector::update(const FlightEstimate &est) {
  // TODO
  (void)est;
  return false;
}
void ApogeeDetector::reset() {}

bool MainDeployDetector::update(const FlightEstimate &est) {
  // TODO
  (void)est;
  return false;
}
void MainDeployDetector::reset() {}

bool LandingDetector::update(const FlightEstimate &est, uint32_t nowMs) {
  // TODO
  (void)est;
  (void)nowMs;
  return false;
}
void LandingDetector::reset() {}

}  // namespace flight
