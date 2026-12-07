// Bottom stage (booster) flight computer — Arduino Nano ESP32.
//
// Job: lift the full stack, detect burnout, separate, recover the booster.
// Everything both stages share is in lib/flight_common (see FlightCore.h).
// This file only holds the booster's own state machine.
//
// WORKS NOW (March flight logic):
//   Startup → PreLaunch ──launch──▶ Boost1 ──apogee──▶ Descent ──landing──▶ Landed
//   At apogee the March recovery sequence fires the drogue, then the main.
//
// TARGET (TODO: confirm with the team and the sim):
//   PreLaunch → Boost1 ──burnout──▶ Staging ──separated──▶ Coast ──apogee──▶ Descent
//             → MainDeployed → Landed
//
// Open questions (TODO):
//   - Does the booster fire the separation charge, or is separation passive (drag)?
//   - Does the booster tell the top stage about burnout/separation (StageLink)?
//   - Single deployment (one chute) or dual (drogue + main) for the booster?

#include <Arduino.h>

#include <FlightConfig.h>
#include <FlightCore.h>

using namespace flight;

namespace {

FlightCore core(StageId::Bottom);

// One handler per state. Handlers must not block (no delay()).

void handleBoost1() {
  // Working: March apogee detection and recovery.
  core.checkApogeeRecovery();
  // TODO: when burnout detection exists, go to Staging instead:
  //       if (core.burnout.update(core.estimate())) core.setState(FlightState::Staging);
}

void handleStaging() {
  // TODO: wait config::bottom::kBurnoutToSeparationDelayMs after entering this state
  //       (core.stateEnteredMs()), fire PyroChannel::Separation if the booster owns
  //       separation, send StageMessage::SeparationFired, then → Coast.
}

void handleCoast() {
  core.checkApogeeRecovery();
}

void handleMainDeployed() {
  // TODO: dual deploy. Unused while the March sequence fires both chutes at apogee.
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
    case FlightState::PreLaunch:    core.checkLaunch(); break;
    case FlightState::Boost1:       handleBoost1(); break;
    case FlightState::Staging:      handleStaging(); break;
    case FlightState::Coast:        handleCoast(); break;
    case FlightState::Descent:      core.checkLanding(); break;
    case FlightState::MainDeployed: handleMainDeployed(); break;
    case FlightState::Landed:       core.whileLanded(); break;
    case FlightState::Fault:        handleFault(); break;
    case FlightState::Boost2:       break;  // top stage only
  }
}
