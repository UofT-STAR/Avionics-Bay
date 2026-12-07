// Bottom stage (booster) flight computer.
//
// Job: lift the full stack, detect burnout, separate, recover the booster.
// Everything both stages share is in lib/flight_common (see FlightCore.h).
// This file only holds the booster's own state machine.
//
// State diagram (TODO: confirm with the team and the sim):
//
//   Startup → PreLaunch ──launch──▶ Boost1 ──burnout──▶ Staging
//                                                        │ separation fired
//                                                        ▼
//                Landed ◀──landing── MainDeployed ◀── Descent ◀──apogee── Coast
//
// Open questions (TODO):
//   - Does the booster fire the separation charge, or is separation passive (drag)?
//   - Does the booster tell the top stage about burnout/separation (StageLink)?
//   - Does the booster need its own apogee detection, or deploy on a timer after separation?
//   - Single deployment (one chute) or dual (drogue + main) for the booster?

#include <Arduino.h>

#include <FlightConfig.h>
#include <FlightCore.h>

using namespace flight;

namespace {

FlightCore core(StageId::Bottom);

// One handler per state. Each checks its exit condition and calls
// core.setState(...) to move on. Handlers must not block (no delay()).

void handlePreLaunch() {
  // TODO: arm pyros here or on a physical switch? (see Pyro.h)
  // TODO: if core.launch.update(core.estimate()) → core.setState(FlightState::Boost1)
  // TODO: send StageMessage::LaunchDetected to the top stage?
}

void handleBoost1() {
  // TODO: if core.burnout.update(core.estimate()) → core.setState(FlightState::Staging)
  // TODO: tell the top stage: core.link.send(StageMessage::BurnoutDetected)?
}

void handleStaging() {
  // TODO: wait config::bottom::kBurnoutToSeparationDelayMs after entering this state
  //       (use core.stateEnteredMs()), then core.pyro.fire(PyroChannel::Separation)
  //       if the booster owns separation.
  // TODO: send StageMessage::SeparationFired, then → Coast.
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
  // TODO: core.pyro.disarm(); core.logger.close(); locator beeps via StatusIndicator.
}

void handleFault() {
  // TODO: decide safe behaviour: disarm, keep logging, signal on buzzer.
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
    case FlightState::Coast:        handleCoast(); break;
    case FlightState::Descent:      handleDescent(); break;
    case FlightState::MainDeployed: handleMainDeployed(); break;
    case FlightState::Landed:       handleLanded(); break;
    case FlightState::Fault:        handleFault(); break;
    case FlightState::Boost2:       break;  // top stage only
  }
}
