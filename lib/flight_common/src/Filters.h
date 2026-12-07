// Filters.h — turns noisy readings into an altitude / speed / acceleration estimate.
// No Arduino code here, so it can be unit-tested on a computer.
//
// TODO: pick an approach. Start simple (moving average + finite difference for
//       speed), move to a Kalman filter (baro + accel) once logs show it's needed.
// TODO: unit-test with recorded or simulated flight data.
#pragma once

#include <stddef.h>

#include "SensorTypes.h"

namespace flight {

// Median of `count` values. May reorder the buffer.
float medianInPlace(float *values, size_t count);

class AltitudeFilter {
 public:
  void reset();

  // Feed one reading; updates the estimate.
  // TODO: choose accel source — high-g during boost, IMU otherwise?
  // TODO: reject bad baro samples (transonic pressure spikes, ejection charge pressure).
  void update(const SensorReading &reading);

  const FlightEstimate &estimate() const { return estimate_; }

 private:
  FlightEstimate estimate_;
  uint32_t lastTimeMs_ = 0;
};

}  // namespace flight
