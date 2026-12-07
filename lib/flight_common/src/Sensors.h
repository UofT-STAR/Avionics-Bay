// Sensors.h — owns every sensor on the flight computer.
//
// Working (March code): MS5611 barometer, ICM-20948 accelerometer/gyro.
// TODO: ADXL375 high-g accelerometer (the ICM-20948 saturates during boost).
// GPS code lives in Gps.h; Sensors only starts it and copies its fix.
// Board::begin() must have started I2C before begin() is called.
#pragma once

#include "Gps.h"
#include "SensorTypes.h"

namespace flight {

class Sensors {
 public:
  // Starts every sensor. Prints failures to Serial.
  // Returns false if a flight-critical sensor failed.
  // March behaviour: a failed sensor is reported but the program carries on.
  // TODO: decide what the stage should do instead (refuse to arm? Fault state?).
  bool begin();

  // March: median of config::kGroundSamples barometer readings = ground level.
  // TODO: also record the IMU's "1 g down" vector to find the up axis.
  void calibrateGround();

  // Reads every sensor once into `out` and sets the *Valid flags.
  void read(SensorReading &out);

  // Prints one line per sensor with a sample value. For bench checks.
  void printStatus();

  float groundAltitudeM() const { return groundAltitudeM_; }

  Gps gps;

 private:
  bool beginBarometer();
  bool beginImu();
  bool beginHighG();  // TODO

  bool baroOk_ = false;
  bool imuOk_ = false;
  float groundAltitudeM_ = 0.0f;
};

}  // namespace flight
