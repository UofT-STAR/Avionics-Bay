// Top stage (sustainer) flight computer.
//
// Job: ride the booster, separate, light the sustainer motor, reach apogee,
// recover the upper stage. Everything both stages share is in lib/flight_common
// (see FlightCore.h). This file only holds the sustainer's own state machine.
//
// State diagram (TODO: confirm with the team and the sim):
//
//   Startup → PreLaunch ──launch──▶ Boost1 ──booster burnout──▶ Staging
//                                                                 │ separated + delay
//                                                                 │ + ignition checks OK
//                                                                 ▼
//   Landed ◀── MainDeployed ◀── Descent ◀──apogee── Coast ◀──burnout── Boost2
//
// Open questions (TODO):
//   - How do we know separation happened? Breakwire, StageLink message, accel signature?
//   - Sustainer ignition safety checks: tilt, speed, altitude, time since launch.
//     If any fails, skip ignition and go straight to Coast. (Check competition rules.)
//   - Dual deployment: drogue at apogee, main at config::kMainDeployAltitudeM?

#include <Arduino.h>

#include <FlightConfig.h>
#include <FlightCore.h>

using namespace flight;

namespace {

FlightCore core(StageId::Top);

// Returns true if it is safe to light the sustainer now.
// TODO: check core.estimate().tiltDeg ≤ config::top::kMaxIgnitionTiltDeg,
//       verticalSpeedMps ≥ config::top::kMinIgnitionSpeedMps, still climbing,
//       pyros armed, ignition channel has continuity. Log which check failed.
__attribute__((unused)) bool sustainerIgnitionAllowed() {
  return false;
}

// One handler per state. Each checks its exit condition and calls
// core.setState(...) to move on. Handlers must not block (no delay()).

void handlePreLaunch() {
  // TODO: arm pyros here or on a physical switch? (see Pyro.h)
  // TODO: if core.launch.update(core.estimate()) → core.setState(FlightState::Boost1)
}

void handleBoost1() {
  // TODO: detect booster burnout: own core.burnout detector and/or
  //       StageMessage::BurnoutDetected from the bottom stage → Staging.
}

void handleStaging() {
  // TODO: confirm separation (breakwire / StageMessage::SeparationFired / link lost).
  // TODO: wait config::top::kSeparationToIgnitionDelayMs after separation.
  // TODO: if sustainerIgnitionAllowed() → core.pyro.fire(PyroChannel::SustainerIgnition),
  //       core.burnout.reset(), → Boost2. Otherwise core.event("IGNITION INHIBITED"), → Coast.
  // TODO: timeout: if separation never confirmed, → Coast without igniting.
}

void handleBoost2() {
  // TODO: if core.burnout.update(core.estimate()) → Coast
}

void handleCoast() {
  // TODO: if core.apogee.update(core.estimate()) → fire Drogue, → Descent
  // TODO: backup timer from launch in case apogee detection fails.
}

void handleDescent() {
  // TODO: if core.mainDeploy.update(core.estimate()) → fire Main, → MainDeployed
}

void handleMainDeployed() {
  // TODO: if core.landing.update(core.estimate(), millis()) → Landed
}

void handleLanded() {
  // TODO: core.pyro.disarm(); core.logger.close(); keep sending GPS for recovery.
}

void handleFault() {
  // TODO: decide safe behaviour: disarm, never light the sustainer, keep logging.
}

}  // namespace

void setup() {
  core.begin();
}

void loop() {
  if (!core.tick()) {
    return;  // no new sample yet
  }

  switch (core.state()) {
    case FlightState::Startup:      break;  // handled in core.begin()
    case FlightState::PreLaunch:    handlePreLaunch(); break;
    case FlightState::Boost1:       handleBoost1(); break;
    case FlightState::Staging:      handleStaging(); break;
    case FlightState::Boost2:       handleBoost2(); break;
    case FlightState::Coast:        handleCoast(); break;
    case FlightState::Descent:      handleDescent(); break;
    case FlightState::MainDeployed: handleMainDeployed(); break;
    case FlightState::Landed:       handleLanded(); break;
    case FlightState::Fault:        handleFault(); break;
  }
}
