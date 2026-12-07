// FlightConfig.h — every tunable number for both stages, in one place.
//
// Values marked "March" are from the single-stage flight on 2026-03-28
// (git tag nano-2025). They flew, but they were tuned for that rocket.
// TODO(sim): re-check every threshold against this rocket's simulation and write
//            the source (sim file + date) next to each value.
//
// Pins and buses are in BoardConfig.h. This file has no Arduino code, so the
// detectors that use it can be unit-tested on a computer.
#pragma once

#include <stdint.h>

namespace flight {
namespace config {

// ---------------------------------------------------------------------------
// Timing (ms)
// ---------------------------------------------------------------------------
constexpr unsigned long kSampleIntervalMs = 50;         // March: sensors read every 50 ms
constexpr unsigned long kLogIntervalFlightMs = 200;     // March: 5 lines/s in flight
constexpr unsigned long kLogIntervalPadMs = 1000;       // March: 1 line/s on the pad
constexpr unsigned long kTelemetryIntervalMs = 0;       // TODO: radio downlink rate

// ---------------------------------------------------------------------------
// Launch detection (March)
// Launch if, for kLaunchConfirmSamples samples in a row, any of:
//   altitude > kLaunchAltitudeM
//   altitude > kLaunchAltitudeWithAccelM and accel > kLaunchAccelG
//   accel > kLaunchHardAccelG
// ---------------------------------------------------------------------------
constexpr float kLaunchAltitudeM = 40.0f;
constexpr float kLaunchAltitudeWithAccelM = 20.0f;
constexpr float kLaunchAccelG = 4.0f;
constexpr float kLaunchHardAccelG = 5.0f;
constexpr uint8_t kLaunchConfirmSamples = 10;

// ---------------------------------------------------------------------------
// Apogee detection (March)
// A sample "looks like descent" if altitude < max - kApogeeAltitudeDropM or
// accel < kApogeeAccelG. Fires after kApogeeConfirmSamples such samples; the
// count resets only when a new max altitude is reached (not strictly in a row).
// ---------------------------------------------------------------------------
constexpr float kApogeeAltitudeDropM = 10.0f;
constexpr float kApogeeAccelG = -1.0f;
constexpr uint8_t kApogeeConfirmSamples = 10;

// ---------------------------------------------------------------------------
// Landing detection (March)
// Landed after kLandedConfirmSamples samples at or below kLandedAltitudeM
// (accumulated, not in a row).
// ---------------------------------------------------------------------------
constexpr float kLandedAltitudeM = 10.0f;
constexpr uint8_t kLandedConfirmSamples = 20;

// ---------------------------------------------------------------------------
// Not used in March — needed for two stages.
// ---------------------------------------------------------------------------
constexpr float kBurnoutAccelG = 0.0f;           // TODO(sim): accel below this = motor burned out
constexpr uint8_t kBurnoutConfirmSamples = 0;    // TODO(sim)
constexpr float kMainDeployAltitudeM = 0.0f;     // TODO: separate main deploy altitude (dual deploy)

// ---------------------------------------------------------------------------
// Recovery sequence (March), in ms after apogee is detected:
//   drogue igniter on at 0, off at kDrogueOffMs
//   main igniter on at kMainOnMs, off at kMainOffMs
// ---------------------------------------------------------------------------
constexpr unsigned long kDrogueOffMs = 1500;
constexpr unsigned long kMainOnMs = 4500;
constexpr unsigned long kMainOffMs = 6000;

// ---------------------------------------------------------------------------
// Ground calibration (March): median of kGroundSamples barometer readings.
// ---------------------------------------------------------------------------
constexpr uint8_t kGroundSamples = 20;
constexpr unsigned long kGroundSampleDelayMs = 50;

// ---------------------------------------------------------------------------
// GPS
// ---------------------------------------------------------------------------
constexpr uint32_t kGpsFixMaxAgeMs = 2000;  // TODO: older fix = "no fix" (status, telemetry)

// ---------------------------------------------------------------------------
// Logging
// ---------------------------------------------------------------------------
constexpr const char *kLogFilePath = "/DATALOG.TXT";  // March file name. TODO: new file per power-on

// ---------------------------------------------------------------------------
// Stage-specific settings
// ---------------------------------------------------------------------------
namespace top {
constexpr unsigned long kSeparationToIgnitionDelayMs = 0;  // TODO(sim): coast before sustainer ignition
constexpr float kMaxIgnitionTiltDeg = 0.0f;                // TODO: don't light sustainer if tilted more than this
constexpr float kMinIgnitionSpeedMps = 0.0f;               // TODO: don't light sustainer if too slow
}  // namespace top

namespace bottom {
constexpr unsigned long kBurnoutToSeparationDelayMs = 0;   // TODO(sim)
}  // namespace bottom

}  // namespace config
}  // namespace flight
