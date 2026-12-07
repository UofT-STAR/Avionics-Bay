#include "Telemetry.h"

#include "FlightConfig.h"

namespace flight {

bool Telemetry::begin() {
  // TODO: start the radio.
  return false;
}

void Telemetry::update(uint32_t nowMs, FlightState state, const SensorReading &reading,
                       const FlightEstimate &est) {
  // TODO: if it's time, build a packet and send it.
  (void)nowMs;
  (void)state;
  (void)reading;
  (void)est;
}

}  // namespace flight
