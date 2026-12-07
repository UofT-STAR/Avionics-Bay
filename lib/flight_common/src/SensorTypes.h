// SensorTypes.h — plain data passed between sensors, detectors, logger and telemetry.
// No Arduino code here, so detectors can be unit-tested on a computer.
#pragma once

#include <stdint.h>

namespace flight {

struct Vector3 {
  float x = 0.0f;
  float y = 0.0f;
  float z = 0.0f;
};

// Filled by Gps (Gps.h).
struct GpsFix {
  bool valid = false;
  float latitudeDeg = 0.0f;   // TODO: float has ~1 m resolution here; use double or
  float longitudeDeg = 0.0f;  //       int32 degrees*1e7 if more precision is needed
  float altitudeM = 0.0f;     // above sea level, NOT above the pad
  uint8_t satellites = 0;
  // TODO: add what the team needs, e.g. ground speed, course, HDOP, UTC time.
};

// One snapshot of every sensor. Filled by Sensors::read().
// TODO: decide units for each field and keep them consistent everywhere (SI preferred).
struct SensorReading {
  uint32_t timeMs = 0;

  // Barometer
  bool baroValid = false;
  float pressurePa = 0.0f;
  float temperatureC = 0.0f;
  float altitudeM = 0.0f;          // above calibrated ground level

  // IMU (ICM-20948)
  bool imuValid = false;
  Vector3 accelG;                  // TODO: confirm axis orientation on the board → "up" axis
  Vector3 gyroDps;
  Vector3 magUt;                   // TODO: needed?

  // High-g accelerometer (ADXL375) — the IMU saturates during boost.
  bool highGValid = false;
  Vector3 highGAccelG;

  // GPS
  GpsFix gps;
};

// Values derived from raw readings by the filter (see Filters.h).
struct FlightEstimate {
  float altitudeM = 0.0f;          // filtered altitude AGL
  float verticalSpeedMps = 0.0f;   // + up
  float verticalAccelG = 0.0f;     // best of IMU / high-g
  float tiltDeg = 0.0f;            // angle from vertical — TODO: needed for sustainer ignition check
  float maxAltitudeM = 0.0f;
};

}  // namespace flight
