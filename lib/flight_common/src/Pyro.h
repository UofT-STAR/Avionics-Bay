// Pyro.h — igniter outputs.
//
// SAFETY: this is the only module allowed to drive igniter pins.
//   - begin() must be the very first call in setup(): it drives every gate LOW.
//   - Nothing fires unless armed. FlightCore arms automatically at launch
//     detection (March had no arming at all).
//     TODO: decide on a physical arming switch with the team.
//   - Everything is non-blocking: call update() every loop.
//
// Working (March): the recovery sequence on the drogue (D6) and main (D8) channels.
// TODO: separation and sustainer channels (pins not assigned yet).
// TODO: continuity sensing, if the hardware supports it.
#pragma once

#include <stdint.h>

namespace flight {

class DataLogger;

enum class PyroChannel : uint8_t {
  Drogue = 0,
  Main = 1,
  Separation = 2,        // TODO: which stage owns the separation charge?
  SustainerIgnition = 3, // top stage only
};

class Pyro {
 public:
  // Sets every connected channel's pin to OUTPUT, LOW. `log` may be null.
  void begin(DataLogger *log);

  void arm();
  void disarm();  // also forces every channel off
  bool isArmed() const { return armed_; }

  // TODO: read continuity for a channel. Returns false if unsupported.
  bool hasContinuity(PyroChannel channel);

  // Turns one channel on for `durationMs`. Ignored if not armed or not connected.
  bool fire(PyroChannel channel, uint32_t durationMs, uint32_t nowMs);

  // March recovery timeline (FlightConfig.h): drogue on, off, then main on, off.
  void startRecoverySequence(uint32_t nowMs);
  bool recoverySequenceRunning() const { return recoveryStep_ != 0; }

  // Call every loop: advances the recovery sequence and ends finished pulses.
  void update(uint32_t nowMs);

 private:
  static constexpr uint8_t kChannels = 4;

  void setChannel(PyroChannel channel, bool on);
  void logEvent(const char *event);

  DataLogger *log_ = nullptr;
  bool armed_ = false;
  bool on_[kChannels] = {};
  uint32_t offAtMs_[kChannels] = {};
  uint8_t recoveryStep_ = 0;  // 0 = idle
  uint32_t recoveryStartMs_ = 0;
};

}  // namespace flight
