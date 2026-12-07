// EventDetectors.h — decides when flight events happen.
// No Arduino code here, so every detector can be unit-tested on a computer with
// made-up estimates (TODO: set up a PlatformIO `native` test env in test/).
//
// Feed each detector the latest estimate with update(); it returns true once the
// event is confirmed. Call reset() to rearm. Thresholds are in FlightConfig.h.
//
// Working (March logic): LaunchDetector, ApogeeDetector, LandingDetector.
// TODO: BurnoutDetector, MainDeployDetector (new for two stages / dual deploy).
#pragma once

#include <stdint.h>

#include "SensorTypes.h"

namespace flight {

class LaunchDetector {
 public:
  // March: see FlightConfig.h "Launch detection". Samples must be in a row.
  bool update(const FlightEstimate &est);
  void reset() { count_ = 0; }

 private:
  uint8_t count_ = 0;
};

class ApogeeDetector {
 public:
  // March: see FlightConfig.h "Apogee detection". Tracks its own max altitude.
  // TODO: once the filter gives vertical speed, use speed <= 0 as the main signal.
  bool update(const FlightEstimate &est);
  void reset() { count_ = 0; maxAltitudeM_ = 0.0f; }

 private:
  uint8_t count_ = 0;
  float maxAltitudeM_ = 0.0f;
};

class LandingDetector {
 public:
  // March: see FlightConfig.h "Landing detection".
  // TODO: March counted low samples without requiring them in a row; consider
  //       also requiring near-zero vertical speed.
  bool update(const FlightEstimate &est);
  void reset() { count_ = 0; }

 private:
  uint8_t count_ = 0;
};

class BurnoutDetector {
 public:
  // TODO: burnout = vertical accel below config::kBurnoutAccelG for
  //       config::kBurnoutConfirmSamples in a row. Both stages use it for
  //       Boost1 → Staging; top uses it again for Boost2 → Coast.
  bool update(const FlightEstimate &est);
  void reset() { count_ = 0; }

 private:
  uint8_t count_ = 0;
};

class MainDeployDetector {
 public:
  // TODO: true when descending and altitude <= config::kMainDeployAltitudeM.
  //       Not used while the March timed recovery sequence fires both chutes.
  bool update(const FlightEstimate &est);
  void reset() {}
};

}  // namespace flight
