// FlightCore.h — everything both stages do every loop, in one place.
//
// Both stage programs create one FlightCore and call begin() / tick(). A stage's
// main.cpp should only contain what is different about that stage: its state
// machine and the decisions it makes (which detector, which pyro, which message).
//
// Shared by top and bottom:
//   sensors → filter → log → telemetry → pyro timers → status LED/buzzer
//
// TODO: if code starts being copy-pasted between src/top and src/bottom, move it here
//       (or into another lib/flight_common module) instead.
#pragma once

#include "DataLogger.h"
#include "EventDetectors.h"
#include "Filters.h"
#include "FlightState.h"
#include "Pyro.h"
#include "SensorTypes.h"
#include "Sensors.h"
#include "StageLink.h"
#include "StatusIndicator.h"
#include "Telemetry.h"

namespace flight {

enum class StageId : uint8_t { Top = 0, Bottom = 1 };

class FlightCore {
 public:
  explicit FlightCore(StageId stage) : stage_(stage) {}

  // Shared startup, in a safe order:
  //   pyro outputs LOW → serial → status → sensors → logger → link → telemetry
  //   → ground calibration → state = PreLaunch.
  // TODO: decide what happens if begin() of a critical part fails (state = Fault?).
  void begin();

  // Shared per-loop work. Returns true when a new sample was taken (at
  // config::kSampleIntervalMs); the stage runs its state machine only then.
  // TODO: read sensors, update filter, log sample, telemetry, pyro.update(), status.
  // TODO: measure loop time and log overruns.
  bool tick();

  // Changes state, logs the transition, tells the other stage if needed.
  // Stages must change state only through this.
  void setState(FlightState next);

  // Logs an event line with the current time.
  void event(const char *name);

  FlightState state() const { return state_; }
  StageId stage() const { return stage_; }
  uint32_t stateEnteredMs() const { return stateEnteredMs_; }
  const SensorReading &reading() const { return reading_; }
  const FlightEstimate &estimate() const { return filter_.estimate(); }

  // Shared modules, so stage code can use them directly.
  Pyro pyro;
  DataLogger logger;
  StageLink link;
  Telemetry telemetry;
  StatusIndicator status;

  // Shared detectors. Stages call the ones that apply to them.
  LaunchDetector launch;
  BurnoutDetector burnout;
  ApogeeDetector apogee;
  MainDeployDetector mainDeploy;
  LandingDetector landing;

 private:
  StageId stage_;
  FlightState state_ = FlightState::Startup;
  uint32_t stateEnteredMs_ = 0;
  uint32_t lastSampleMs_ = 0;

  Sensors sensors_;
  AltitudeFilter filter_;
  SensorReading reading_;
};

}  // namespace flight
