#include "StatusIndicator.h"

#include "FlightConfig.h"

namespace flight {

void StatusIndicator::begin() {
  // TODO: pinMode for the status LED and buzzer pins (add them to BoardConfig.h).
  //       The Nano ESP32 has an RGB LED (LED_RED/LED_GREEN/LED_BLUE); LED_BUILTIN
  //       is D13, which is the SPI clock, so don't use it.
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
