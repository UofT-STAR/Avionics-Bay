#include "EventDetectors.h"

#include "FlightConfig.h"

namespace flight {

// TODO(march): launch on "altitude > 40 m" alone means barometer drift or a gust
//   on the pad could arm the pyros. Require acceleration as well, once the IMU
//   range is fixed (it is stuck at ±2 g, see Sensors.cpp).
bool LaunchDetector::update(const FlightEstimate &est) {
  const float alt = est.altitudeM;
  const float acc = est.verticalAccelG;
  const bool looksLaunched =
      alt > config::kLaunchAltitudeM ||
      (alt > config::kLaunchAltitudeWithAccelM && acc > config::kLaunchAccelG) ||
      acc > config::kLaunchHardAccelG;

  count_ = looksLaunched ? count_ + 1 : 0;
  if (count_ >= config::kLaunchConfirmSamples) {
    count_ = 0;
    return true;
  }
  return false;
}

// TODO(march): DANGEROUS FOR TWO STAGES. "accel < -1 g" counts as descending, but
//   right after any motor burns out, drag alone reads below -1 g while the
//   rocket is still climbing fast. With the counter below not requiring
//   readings in a row, this can deploy chutes during coast, at high speed.
//   Fix: base apogee on vertical speed (<= 0) from the filter, keep altitude
//   drop as a backup, and drop the accel condition.
// TODO(march): the counter only resets on a new max altitude, not when a reading
//   stops looking like descent. Require readings in a row.
bool ApogeeDetector::update(const FlightEstimate &est) {
  // New max altitude: still climbing, start counting again.
  if (est.altitudeM > maxAltitudeM_) {
    maxAltitudeM_ = est.altitudeM;
    count_ = 0;
  }

  const bool looksDescending = est.altitudeM < maxAltitudeM_ - config::kApogeeAltitudeDropM ||
                               est.verticalAccelG < config::kApogeeAccelG;
  if (looksDescending) {
    count_++;
  }

  if (count_ >= config::kApogeeConfirmSamples) {
    count_ = 0;
    return true;
  }
  return false;
}

// TODO(march): "altitude <= 10 m" counted (not in a row) is fragile: barometer
//   drift since power-on can keep altitude above 10 m forever, or put it below
//   10 m while still under the main chute. Use "altitude barely changing for N
//   seconds" instead.
bool LandingDetector::update(const FlightEstimate &est) {
  if (est.altitudeM <= config::kLandedAltitudeM) {
    count_++;
  }
  if (count_ >= config::kLandedConfirmSamples) {
    count_ = 0;
    return true;
  }
  return false;
}

bool BurnoutDetector::update(const FlightEstimate &est) {
  // TODO: implement (see header).
  (void)est;
  return false;
}

bool MainDeployDetector::update(const FlightEstimate &est) {
  // TODO: implement (see header).
  (void)est;
  return false;
}

}  // namespace flight
