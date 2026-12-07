#include "Filters.h"

namespace flight {

float medianInPlace(float *values, size_t count) {
  // TODO: sort the buffer, return the middle value (average the two middle
  //       values when count is even). Handle count == 0.
  (void)values;
  (void)count;
  return 0.0f;
}

void AltitudeFilter::reset() {
  // TODO: clear the estimate and lastTimeMs_.
}

void AltitudeFilter::update(const SensorReading &reading) {
  // TODO: dt = reading.timeMs - lastTimeMs_
  // TODO: update altitudeM, verticalSpeedMps, verticalAccelG, tiltDeg
  // TODO: track maxAltitudeM
  (void)reading;
}

}  // namespace flight
