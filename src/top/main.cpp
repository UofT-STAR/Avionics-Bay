// Top stage (sustainer) flight computer — Arduino Nano ESP32.
//
// Job: ride the booster, separate, light the sustainer motor, reach apogee,
// recover the upper stage. Everything both stages share is in lib/flight_common
// (see FlightCore.h). This file only holds the sustainer's own state machine.
//
// WORKS NOW (March flight logic, no sustainer ignition):
//   Startup → PreLaunch ──launch──▶ Boost1 ──apogee──▶ Descent ──landing──▶ Landed
//   At apogee the March recovery sequence fires the drogue, then the main.
//
// TARGET (TODO: confirm with the team and the sim):
//   PreLaunch → Boost1 ──booster burnout──▶ Staging ──separated + checks OK──▶ Boost2
//             ──burnout──▶ Coast ──apogee──▶ Descent → MainDeployed → Landed
//
// Open questions (TODO):
//   - How do we know separation happened? Breakwire, StageLink message, accel signature?
//   - Sustainer ignition checks: tilt, speed, altitude, time since launch. If any
//     fails, skip ignition and go straight to Coast. (Check competition rules.)

#include <Arduino.h>

#include <FlightConfig.h>
#include <FlightCore.h>

using namespace flight;

namespace {

FlightCore core(StageId::Top);

// Returns true if it is safe to light the sustainer now.
// TODO: check core.estimate().tiltDeg <= config::top::kMaxIgnitionTiltDeg,
//       verticalSpeedMps >= config::top::kMinIgnitionSpeedMps, still climbing,
//       pyros armed, ignition channel has continuity. Log which check failed.
__attribute__((unused)) bool sustainerIgnitionAllowed() {
  return false;
}

// One handler per state. Handlers must not block (no delay()).

void handleBoost1() {
  // Working: March apogee detection and recovery.
  core.checkApogeeRecovery();
  // TODO: when burnout/separation detection exists, go to Staging instead.
}

void handleStaging() {
  // TODO: confirm separation (breakwire / StageMessage::SeparationFired / link lost).
  // TODO: wait config::top::kSeparationToIgnitionDelayMs after separation.
  // TODO: if sustainerIgnitionAllowed(): fire PyroChannel::SustainerIgnition,
  //       core.burnout.reset(), → Boost2. Otherwise core.event("IGNITION INHIBITED"), → Coast.
  // TODO: timeout: if separation is never confirmed, → Coast without igniting.
}

void handleBoost2() {
  // TODO: if core.burnout.update(core.estimate()) → Coast
}

void handleCoast() {
  core.checkApogeeRecovery();
}

void handleMainDeployed() {
  // TODO: dual deploy. Unused while the March sequence fires both chutes at apogee.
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
    case FlightState::PreLaunch:    core.checkLaunch(); break;
    case FlightState::Boost1:       handleBoost1(); break;
    case FlightState::Staging:      handleStaging(); break;
    case FlightState::Boost2:       handleBoost2(); break;
    case FlightState::Coast:        handleCoast(); break;
    case FlightState::Descent:      core.checkLanding(); break;
    case FlightState::MainDeployed: handleMainDeployed(); break;
    case FlightState::Landed:       core.whileLanded(); break;
    case FlightState::Fault:        handleFault(); break;
  }
}
