#include "Filters.h"

namespace flight {

float medianInPlace(float *values, size_t count) {
  if (count == 0) {
    return 0.0f;
  }

  // March: simple selection sort. Fine for ~20 samples.
  for (size_t i = 0; i + 1 < count; i++) {
    for (size_t j = i + 1; j < count; j++) {
      if (values[j] < values[i]) {
        float temp = values[i];
        values[i] = values[j];
        values[j] = temp;
      }
    }
  }

  if (count % 2 == 1) {
    return values[count / 2];
  }
  // Even count: average of the two middle values.
  return (values[count / 2 - 1] + values[count / 2]) / 2.0f;
}

void AltitudeFilter::reset() {
  estimate_ = FlightEstimate();
  lastTimeMs_ = 0;
}

void AltitudeFilter::update(const SensorReading &reading) {
  // TODO(march): March used raw readings with no filtering at all. Barometer
  //   noise, wind gusts on the pad, and pressure spikes near Mach 1 or from an
  //   ejection charge all go straight into the detectors. Smooth altitude
  //   (moving average or Kalman filter) before anything uses it.
  // March used the raw readings directly, so this is a pass-through for now.
  if (reading.baroValid) {
    estimate_.altitudeM = reading.altitudeM;
    if (reading.altitudeM > estimate_.maxAltitudeM) {
      estimate_.maxAltitudeM = reading.altitudeM;
    }
  }
  if (reading.imuValid) {
    estimate_.verticalAccelG = reading.accelG.z;
  }

  // TODO: vertical speed (finite difference of filtered altitude, or Kalman filter).
  // TODO: smoothing; reject baro spikes (transonic, ejection charge pressure).
  // TODO: use the high-g accelerometer when the IMU saturates.
  // TODO: tiltDeg from the gyro (needed for sustainer ignition checks).
  lastTimeMs_ = reading.timeMs;
}

}  // namespace flight
