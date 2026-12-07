#include "StatusIndicator.h"

#include "FlightConfig.h"

namespace flight {

void StatusIndicator::begin() {
  // TODO: pinMode for config::kStatusLedPin and config::kBuzzerPin.
}

void StatusIndicator::update(uint32_t nowMs, FlightState state, bool pyrosArmed,
                             bool sensorsOk) {
  // TODO: drive LED/buzzer pattern for the current state. No delay().
  (void)nowMs;
  (void)state;
  (void)pyrosArmed;
  (void)sensorsOk;
}

}  // namespace flight
