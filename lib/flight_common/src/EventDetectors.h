// EventDetectors.h — decides when flight events happen.
// No Arduino code here, so every detector can be unit-tested on a computer with
// made-up estimates (test/ folder — TODO: set up a PlatformIO `native` test env).
//
// Each detector: feed it the latest estimate with update(); it returns true once
// the event is confirmed (several samples in a row). Call reset() to rearm.
// Thresholds come from FlightConfig.h.
#pragma once

#include <stdint.h>

#include "SensorTypes.h"

namespace flight {

// Counts consecutive samples where a condition holds. Shared by all detectors.
class ConsecutiveCounter {
 public:
  explicit ConsecutiveCounter(uint8_t required) : required_(required) {}
  // Returns true once `condition` has been true `required` times in a row.
  // TODO: implement (increment on true, reset to 0 on false).
  bool update(bool condition);
  void reset();

 private:
  uint8_t required_;
  uint8_t count_ = 0;
};

class LaunchDetector {
 public:
  // TODO: launch = vertical accel above config::kLaunchAccelG for N samples.
  //       Consider also requiring altitude gain, to ignore a bump on the pad.
  bool update(const FlightEstimate &est);
  void reset();
};

class BurnoutDetector {
 public:
  // TODO: burnout = vertical accel drops below config::kBurnoutAccelG for N samples.
  //       Used by both stages for Boost1 → Staging, and by top for Boost2 → Coast.
  bool update(const FlightEstimate &est);
  void reset();
};

class ApogeeDetector {
 public:
  // TODO: apogee = vertical speed ≤ config::kApogeeVelocityMps for N samples.
  //       Add a backup: altitude below max by some margin.
  bool update(const FlightEstimate &est);
  void reset();
};

class MainDeployDetector {
 public:
  // TODO: true when descending and altitude ≤ config::kMainDeployAltitudeM.
  bool update(const FlightEstimate &est);
  void reset();
};

class LandingDetector {
 public:
  // TODO: landed = |vertical speed| < config::kLandedSpeedMps for config::kLandedConfirmMs.
  bool update(const FlightEstimate &est, uint32_t nowMs);
  void reset();
};

}  // namespace flight
