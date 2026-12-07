// FlightState.h — flight phases shared by both stages.
//
// Each stage uses only the phases that apply to it (see the diagram in each
// stage's main.cpp). Values are written to the log, so never renumber them.
#pragma once

#include <stdint.h>

namespace flight {

enum class FlightState : uint8_t {
  Startup = 0,     // power on, initialising hardware
  PreLaunch = 1,   // on the pad, calibrated, waiting for launch
  Boost1 = 2,      // first-stage motor burning (both stages, still joined)
  Staging = 3,     // first-stage burnout → separation
  Boost2 = 4,      // top only: sustainer motor burning
  Coast = 5,       // no motor burning, still climbing
  Descent = 6,     // after apogee, drogue out
  MainDeployed = 7,// main chute out
  Landed = 8,
  Fault = 9,       // TODO: define what puts us here and what we do (safe pyros, keep logging)
};

// Short name for serial output and logs.
// TODO: implement (switch on state, return a string literal).
const char *stateName(FlightState state);

}  // namespace flight
