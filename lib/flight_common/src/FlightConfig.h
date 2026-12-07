// FlightConfig.h — every tunable number for both stages, in one place.
//
// Rule: no magic numbers in the stage programs. If a value might change between
// test flights, it belongs here with a comment saying where it came from.
//
// TODO(hardware): fill in pins from the new flight computer's schematic.
// TODO(sim): set every threshold from OpenRocket/RASAero simulation data and
//            write the source (sim file + date) next to each value.
// TODO: if a value differs between stages, add it under the stage namespaces below
//       instead of using #ifdef in shared code.
#pragma once

#include <stdint.h>

namespace flight {
namespace config {

// ---------------------------------------------------------------------------
// Pins — TODO(hardware): all placeholders until the pinout is final.
// ---------------------------------------------------------------------------
constexpr uint8_t kSdChipSelectPin = 0;      // TODO: SD card CS pin
constexpr uint8_t kPyroDroguePin = 0;        // TODO: drogue igniter MOSFET gate
constexpr uint8_t kPyroMainPin = 0;          // TODO: main chute igniter MOSFET gate
constexpr uint8_t kPyroSeparationPin = 0;    // TODO: stage separation charge (bottom stage?)
constexpr uint8_t kPyroSustainerPin = 0;     // TODO: sustainer motor igniter (top stage)
constexpr uint8_t kPyroArmSwitchPin = 0;     // TODO: physical arming switch input, if any
constexpr uint8_t kStatusLedPin = 0;         // TODO
constexpr uint8_t kBuzzerPin = 0;            // TODO

// ---------------------------------------------------------------------------
// Buses and addresses
// ---------------------------------------------------------------------------
constexpr uint32_t kSerialBaud = 115200;
constexpr uint32_t kI2cClockHz = 400000;     // TODO: confirm all I2C sensors support 400 kHz
constexpr uint8_t kImuI2cAddress = 0x68;     // ICM-20948 (0x69 if AD0 is high) — TODO: confirm
constexpr uint8_t kHighGI2cAddress = 0x53;   // ADXL375 — TODO: confirm, or use SPI
// TODO: barometer address/bus, GPS UART, radio pins, stage-link pins.

// ---------------------------------------------------------------------------
// Timing (ms)
// ---------------------------------------------------------------------------
constexpr unsigned long kSampleIntervalMs = 0;        // TODO: sensor loop rate (e.g. 10–20 ms)
constexpr unsigned long kLogIntervalFlightMs = 0;     // TODO: log rate in flight
constexpr unsigned long kLogIntervalPadMs = 0;        // TODO: log rate on the pad
constexpr unsigned long kTelemetryIntervalMs = 0;     // TODO: radio downlink rate

// ---------------------------------------------------------------------------
// Event detection — TODO(sim): every value here.
// ---------------------------------------------------------------------------
constexpr float kLaunchAccelG = 0.0f;           // TODO: accel that means "motor lit"
constexpr uint8_t kLaunchConfirmSamples = 0;    // TODO: consecutive samples required
constexpr float kBurnoutAccelG = 0.0f;          // TODO: accel below this = motor burned out
constexpr uint8_t kBurnoutConfirmSamples = 0;   // TODO
constexpr float kApogeeVelocityMps = 0.0f;      // TODO: vertical speed at/below this = apogee
constexpr uint8_t kApogeeConfirmSamples = 0;    // TODO
constexpr float kLandedSpeedMps = 0.0f;         // TODO: |vertical speed| below this = landed
constexpr unsigned long kLandedConfirmMs = 0;   // TODO: how long it must stay still

// ---------------------------------------------------------------------------
// Recovery
// ---------------------------------------------------------------------------
constexpr float kMainDeployAltitudeM = 0.0f;    // TODO: main chute deploy altitude AGL
constexpr unsigned long kPyroFireMs = 0;        // TODO: igniter on-time (check igniter datasheet)

// ---------------------------------------------------------------------------
// Ground calibration
// ---------------------------------------------------------------------------
constexpr uint8_t kGroundSamples = 20;          // TODO: confirm
constexpr unsigned long kGroundSampleDelayMs = 50;

// ---------------------------------------------------------------------------
// Logging
// ---------------------------------------------------------------------------
constexpr const char *kLogFilePrefix = "FLT";   // TODO: naming scheme, e.g. FLT001.CSV, never overwrite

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
