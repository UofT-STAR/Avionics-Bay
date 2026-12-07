// Pyro.h — igniter / ejection charge outputs.
//
// SAFETY: this is the only module allowed to drive igniter pins.
// TODO: decide the arming scheme with the team (physical switch, software arm
//       after PreLaunch, both?). Nothing fires unless armed.
// TODO: continuity sensing on each channel, if the hardware supports it.
// TODO: firing must be non-blocking: fire() starts the pulse, update() ends it.
#pragma once

#include <stdint.h>

namespace flight {

enum class PyroChannel : uint8_t {
  Drogue = 0,
  Main = 1,
  Separation = 2,       // TODO: which stage owns the separation charge?
  SustainerIgnition = 3 // top stage only
};

class Pyro {
 public:
  // Sets every channel's pin as output and LOW. Call first in setup().
  void begin();

  void arm();
  void disarm();
  bool isArmed() const { return armed_; }

  // TODO: read continuity for a channel. Return false if unsupported.
  bool hasContinuity(PyroChannel channel);

  // Starts firing a channel for config::kPyroFireMs. Ignored if not armed.
  // Returns true if the channel was fired.
  bool fire(PyroChannel channel);

  // Call every loop: turns channels off when their pulse time is over.
  void update(uint32_t nowMs);

 private:
  bool armed_ = false;
  // TODO: per-channel "on since" timestamps.
};

}  // namespace flight
