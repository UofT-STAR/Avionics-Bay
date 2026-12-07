// Sensors.h — owns every sensor on the flight computer.
//
// TODO(hardware): confirm which sensors are on each stage's board. If a stage
//                 lacks one (e.g. GPS), read() must leave that part invalid.
// TODO: choose libraries for the ADXL375 and the GPS, add them to platformio.ini.
#pragma once

#include "SensorTypes.h"

namespace flight {

class Sensors {
 public:
  // Starts the buses and every sensor.
  // Returns false if a flight-critical sensor failed.
  // TODO: decide which sensors are flight-critical (barometer? IMU?) and what
  //       the stage does when one fails (refuse to arm? go to Fault?).
  bool begin();

  // Averages/medians barometer readings on the pad to set ground level.
  // TODO: also record the IMU's "1 g down" vector here to find the up axis.
  void calibrateGround();

  // Reads every sensor once into `out`. Sets the *Valid flags.
  // TODO: must not block for long — check each library's read time.
  void read(SensorReading &out);

  // Prints each sensor's status to Serial. For bench checks before flight.
  void printStatus();

  float groundAltitudeM() const { return groundAltitudeM_; }

 private:
  bool beginBarometer();   // TODO: MS5611
  bool beginImu();         // TODO: ICM-20948
  bool beginHighG();       // TODO: ADXL375
  bool beginGps();         // TODO

  float groundAltitudeM_ = 0.0f;
};

}  // namespace flight
