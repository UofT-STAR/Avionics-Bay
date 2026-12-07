#include "Sensors.h"

#include <Arduino.h>

#include "FlightConfig.h"

namespace flight {

bool Sensors::begin() {
  // TODO: Wire.begin(); Wire.setClock(config::kI2cClockHz);
  // TODO: call each begin*() and print which ones failed.
  // TODO: return false if a flight-critical sensor failed.
  return beginBarometer() && beginImu() && beginHighG() && beginGps();
}

bool Sensors::beginBarometer() {
  // TODO: start the MS5611, check it responds.
  return true;
}

bool Sensors::beginImu() {
  // TODO: start the ICM-20948, set accel range (max ±16 g) and gyro range.
  return true;
}

bool Sensors::beginHighG() {
  // TODO: start the ADXL375 (±200 g).
  return true;
}

bool Sensors::beginGps() {
  // TODO: start the GPS UART, set update rate.
  return true;
}

void Sensors::calibrateGround() {
  // TODO: take config::kGroundSamples barometer readings,
  //       store the median in groundAltitudeM_ (see medianInPlace in Filters.h).
}

void Sensors::read(SensorReading &out) {
  out.timeMs = millis();
  // TODO: read barometer → pressure, temperature, altitude - groundAltitudeM_
  // TODO: read IMU → accel, gyro
  // TODO: read high-g accelerometer
  // TODO: read GPS if a new fix is available (don't block waiting for one)
  // TODO: set each *Valid flag
}

void Sensors::printStatus() {
  // TODO: print one line per sensor: OK / FAILED and a sample value.
}

}  // namespace flight
