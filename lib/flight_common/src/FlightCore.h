// FlightCore.h — everything both stages do every loop, in one place.
//
// Both stage programs create one FlightCore and call begin() / tick(). A stage's
// main.cpp only contains what is different about that stage: its state machine.
//
// Every loop (March rates, FlightConfig.h):
//   pyro timers → sensors → filter → SD log → telemetry → status LED/buzzer
//
// If code starts being copy-pasted between src/top and src/bottom, move it here
// (or into another lib/flight_common module) instead.
#pragma once

#include "Board.h"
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

  // Startup in a safe order:
  //   igniters LOW → serial/I2C/SPI → barometer, IMU → SD → ground calibration
  //   → PreLaunch.
  // TODO: decide what a failed critical sensor should do (Fault? refuse to arm?).
  //       March carried on regardless, and so does this for now.
  void begin();

  // Shared per-loop work. Returns true when a new sample was taken (every
  // config::kSampleIntervalMs); the stage runs its state machine only then.
  bool tick();

  // Changes state and logs "OLD->NEW". Stages change state only through this.
  void setState(FlightState next);

  // Logs an event line and prints it.
  void event(const char *name);

  // Flight steps both stages share (March logic). A stage calls the ones that
  // fit its current state; each changes state itself when its event happens.
  void checkLaunch();          // PreLaunch: launch -> arm pyros, Boost1
  void checkApogeeRecovery();  // climbing: apogee -> recovery sequence, Descent
  void checkLanding();         // Descent: landed -> Landed
  void whileLanded();          // Landed: disarm once the recovery sequence is over

  FlightState state() const { return state_; }
  StageId stage() const { return stage_; }
  uint32_t now() const { return nowMs_; }
  uint32_t stateEnteredMs() const { return stateEnteredMs_; }
  const SensorReading &reading() const { return reading_; }
  const FlightEstimate &estimate() const { return filter_.estimate(); }

  // Shared modules, so stage code can use them directly.
  Board board;
  Pyro pyro;
  Sensors sensors;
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
  void logIfDue();

  StageId stage_;
  FlightState state_ = FlightState::Startup;
  uint32_t nowMs_ = 0;
  uint32_t stateEnteredMs_ = 0;
  uint32_t lastSampleMs_ = 0;
  uint32_t lastLogMs_ = 0;
  bool sensorsOk_ = false;

  AltitudeFilter filter_;
  SensorReading reading_;
};

}  // namespace flight
