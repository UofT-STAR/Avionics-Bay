#include "Pyro.h"

#include <Arduino.h>

#include "FlightConfig.h"

namespace flight {

void Pyro::begin() {
  // TODO: pinMode(..., OUTPUT) and digitalWrite(..., LOW) for every channel pin
  //       in FlightConfig.h. This must run before anything else in setup().
  armed_ = false;
}

void Pyro::arm() {
  // TODO: check the physical arm switch / continuity before arming? Log it.
  armed_ = true;
}

void Pyro::disarm() {
  // TODO: also force every channel LOW.
  armed_ = false;
}

bool Pyro::hasContinuity(PyroChannel channel) {
  // TODO
  (void)channel;
  return false;
}

bool Pyro::fire(PyroChannel channel) {
  // TODO: if !armed_ return false; set pin HIGH; record start time; log the event.
  (void)channel;
  return false;
}

void Pyro::update(uint32_t nowMs) {
  // TODO: for each channel that is on, turn it off after config::kPyroFireMs.
  (void)nowMs;
}

}  // namespace flight
