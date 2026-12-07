#include "FlightCore.h"

#include <Arduino.h>

#include "FlightConfig.h"

namespace flight {

void FlightCore::begin() {
  pyro.begin(&logger);  // SAFETY: igniter pins LOW before anything else.
  board.begin();        // serial, I2C, SPI

  Serial.println(stage_ == StageId::Top ? F("== TOP STAGE ==") : F("== BOTTOM STAGE =="));
  // TODO: also print the firmware version / git hash.

  // Barometer and IMU, then SD, then ground calibration (March did the same steps).
  sensorsOk_ = sensors.begin();
  delay(100);
  logger.begin();
  status.begin();
  link.begin();       // TODO: StageLink not implemented yet
  telemetry.begin();  // TODO: Telemetry not implemented yet

  sensors.calibrateGround();
  filter_.reset();
  launch.reset();
  apogee.reset();
  landing.reset();

  setState(FlightState::PreLaunch);
}

// TODO(march): March never measured how long a loop takes. Track the worst loop
//   time and log it; if it exceeds config::kSampleIntervalMs, samples are being
//   skipped (the SD open/close in DataLogger is the main suspect).
bool FlightCore::tick() {
  nowMs_ = millis();

  // Igniter timers run every loop, not just on samples, so pulses end on time.
  pyro.update(nowMs_);

  if (nowMs_ - lastSampleMs_ < config::kSampleIntervalMs) {
    return false;
  }
  lastSampleMs_ = nowMs_;

  sensors.read(reading_);
  filter_.update(reading_);
  logIfDue();
  telemetry.update(nowMs_, state_, reading_, filter_.estimate());
  status.update(nowMs_, state_, pyro.isArmed(), sensorsOk_);
  return true;
}

void FlightCore::logIfDue() {
  const bool onGround = state_ == FlightState::PreLaunch || state_ == FlightState::Landed;
  const unsigned long interval = onGround ? config::kLogIntervalPadMs : config::kLogIntervalFlightMs;
  if (nowMs_ - lastLogMs_ < interval) {
    return;
  }
  lastLogMs_ = nowMs_;
  logger.logSample(state_, reading_);

  // March printed altitude and acceleration on the pad.
  // TODO(march): Serial printing costs time even with no USB cable plugged in on
  //   some cores. Keep prints out of flight states, or put them behind a
  //   debug flag.
  if (state_ == FlightState::PreLaunch) {
    Serial.print(F("station: alt "));
    Serial.print(reading_.altitudeM);
    Serial.print(F(" m, accZ "));
    Serial.print(reading_.accelG.z);
    Serial.println(F(" g"));
  }
}

void FlightCore::setState(FlightState next) {
  if (next == state_) {
    return;
  }
  char line[40];
  snprintf(line, sizeof(line), "%s->%s", stateName(state_), stateName(next));
  state_ = next;
  stateEnteredMs_ = millis();
  event(line);
  // TODO: tell the other stage, if the stages communicate (StageLink).
}

void FlightCore::checkLaunch() {
  if (launch.update(estimate())) {
    pyro.arm();  // March had no arming; arming at launch keeps the pad safe.
    apogee.reset();
    setState(FlightState::Boost1);
  }
}

void FlightCore::checkApogeeRecovery() {
  if (apogee.update(estimate())) {
    event("APOGEE");
    pyro.startRecoverySequence(nowMs_);  // March: drogue, then main 4.5 s later
    landing.reset();
    setState(FlightState::Descent);
  }
}

void FlightCore::checkLanding() {
  if (landing.update(estimate())) {
    setState(FlightState::Landed);
  }
}

void FlightCore::whileLanded() {
  if (pyro.isArmed() && !pyro.recoverySequenceRunning()) {
    pyro.disarm();
  }
  // TODO: locator beeps (StatusIndicator).
  // TODO(GPS): log the landing position once (sensors.gps.fix()) and keep
  //            Telemetry sending it.
}

void FlightCore::event(const char *name) {
  Serial.println(name);
  logger.logEvent(name);
}

}  // namespace flight
