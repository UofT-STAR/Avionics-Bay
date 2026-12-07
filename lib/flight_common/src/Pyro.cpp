#include "Pyro.h"

#include <Arduino.h>

#include "BoardConfig.h"
#include "DataLogger.h"
#include "FlightConfig.h"

namespace flight {

namespace {
int pinFor(PyroChannel channel) {
  switch (channel) {
    case PyroChannel::Drogue:            return board::kPyroDroguePin;
    case PyroChannel::Main:              return board::kPyroMainPin;
    case PyroChannel::Separation:        return board::kPyroSeparationPin;
    case PyroChannel::SustainerIgnition: return board::kPyroSustainerPin;
  }
  return board::kNotConnected;
}

const char *nameFor(PyroChannel channel) {
  switch (channel) {
    case PyroChannel::Drogue:            return "DROGUE";
    case PyroChannel::Main:              return "MAIN";
    case PyroChannel::Separation:        return "SEPARATION";
    case PyroChannel::SustainerIgnition: return "SUSTAINER";
  }
  return "?";
}

// Recovery sequence steps.
enum : uint8_t { kIdle = 0, kDrogueOn, kWaitMain, kMainOn };
}  // namespace

void Pyro::begin(DataLogger *log) {
  log_ = log;
  armed_ = false;
  for (uint8_t i = 0; i < kChannels; i++) {
    const int pin = pinFor(static_cast<PyroChannel>(i));
    if (pin != board::kNotConnected) {
      digitalWrite(pin, LOW);  // set the level before enabling the output
      pinMode(pin, OUTPUT);
      digitalWrite(pin, LOW);
    }
    on_[i] = false;
  }
}

void Pyro::arm() {
  if (!armed_) {
    armed_ = true;
    logEvent("PYRO ARMED");
  }
}

void Pyro::disarm() {
  for (uint8_t i = 0; i < kChannels; i++) {
    setChannel(static_cast<PyroChannel>(i), false);
  }
  recoveryStep_ = kIdle;
  if (armed_) {
    armed_ = false;
    logEvent("PYRO DISARMED");
  }
}

bool Pyro::hasContinuity(PyroChannel channel) {
  // TODO: read the channel's continuity sense input.
  (void)channel;
  return false;
}

bool Pyro::fire(PyroChannel channel, uint32_t durationMs, uint32_t nowMs) {
  if (!armed_ || pinFor(channel) == board::kNotConnected) {
    return false;
  }
  setChannel(channel, true);
  offAtMs_[static_cast<uint8_t>(channel)] = nowMs + durationMs;
  return true;
}

// TODO(march): March fires the drogue AND the main within 6 s of apogee. At a
//   high apogee the rocket then drifts a long way under the main. For dual
//   deploy, fire only the drogue here and the main at
//   config::kMainDeployAltitudeM (MainDeployDetector).
// TODO(march): no check that the igniter actually lit (continuity before/after).
void Pyro::startRecoverySequence(uint32_t nowMs) {
  recoveryStartMs_ = nowMs;
  recoveryStep_ = kDrogueOn;
  fire(PyroChannel::Drogue, config::kDrogueOffMs, nowMs);
}

void Pyro::update(uint32_t nowMs) {
  // End finished pulses.
  for (uint8_t i = 0; i < kChannels; i++) {
    if (on_[i] && static_cast<int32_t>(nowMs - offAtMs_[i]) >= 0) {
      setChannel(static_cast<PyroChannel>(i), false);
    }
  }

  // March recovery timeline.
  const uint32_t elapsed = nowMs - recoveryStartMs_;
  switch (recoveryStep_) {
    case kDrogueOn:
      if (elapsed >= config::kDrogueOffMs) {
        recoveryStep_ = kWaitMain;
      }
      break;
    case kWaitMain:
      if (elapsed >= config::kMainOnMs) {
        fire(PyroChannel::Main, config::kMainOffMs - config::kMainOnMs, nowMs);
        recoveryStep_ = kMainOn;
      }
      break;
    case kMainOn:
      if (elapsed >= config::kMainOffMs) {
        recoveryStep_ = kIdle;
      }
      break;
    default:
      break;
  }
}

void Pyro::setChannel(PyroChannel channel, bool on) {
  const uint8_t i = static_cast<uint8_t>(channel);
  const int pin = pinFor(channel);
  if (pin == board::kNotConnected || on_[i] == on) {
    return;
  }
  digitalWrite(pin, on ? HIGH : LOW);
  on_[i] = on;

  char event[24];
  snprintf(event, sizeof(event), "%s %s", on ? "FIRE" : "OFF", nameFor(channel));
  logEvent(event);
}

void Pyro::logEvent(const char *event) {
  Serial.println(event);
  if (log_) {
    log_->logEvent(event);
  }
}

}  // namespace flight
