#include "FlightCore.h"

#include <Arduino.h>

#include "FlightConfig.h"

namespace flight {

void FlightCore::begin() {
  pyro.begin();  // SAFETY: igniter pins LOW before anything else.
  Serial.begin(config::kSerialBaud);
  // TODO: print which stage this is (stage_) and the firmware version / git hash.
  // TODO: status.begin(), sensors_.begin(), logger.begin(), link.begin(), telemetry.begin()
  // TODO: sensors_.calibrateGround(); filter_.reset();
  // TODO: setState(FlightState::PreLaunch) — or Fault if a critical part failed.
}

bool FlightCore::tick() {
  // TODO: return false until config::kSampleIntervalMs has passed since lastSampleMs_.
  // TODO: sensors_.read(reading_); filter_.update(reading_);
  // TODO: logger.logSample(...) at the pad or flight log rate depending on state_.
  // TODO: telemetry.update(...); pyro.update(now); status.update(...);
  return false;
}

void FlightCore::setState(FlightState next) {
  // TODO: ignore if next == state_; log "OLD->NEW"; print to Serial;
  //       stateEnteredMs_ = millis(); maybe link.send(...).
  state_ = next;
}

void FlightCore::event(const char *name) {
  // TODO: logger.logEvent(millis(), name); Serial.println(name);
  (void)name;
}

}  // namespace flight
