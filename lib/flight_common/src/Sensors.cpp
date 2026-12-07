#include "Sensors.h"

#include <Arduino.h>
#include <ICM20948_WE.h>
#include <MS5611.h>
#include <Wire.h>

#include "BoardConfig.h"
#include "Filters.h"
#include "FlightConfig.h"

namespace flight {

namespace {
MS5611 barometer;
ICM20948_WE imu(board::kImuI2cAddress);
}  // namespace

// TODO(march): a sensor that fails to start is printed to Serial and then
//   ignored. On the pad nobody is watching Serial, so the rocket can launch
//   blind. Report failures on the status LED/buzzer and refuse to arm.
bool Sensors::begin() {
  baroOk_ = beginBarometer();
  delay(100);  // March
  imuOk_ = beginImu();
  beginHighG();
  gps.begin();  // TODO: decide whether a missing GPS should block arming
  return baroOk_ && imuOk_;
}

bool Sensors::beginBarometer() {
  Serial.println(F("Init MS5611..."));
  if (!barometer.begin()) {
    Serial.println(F("MS5611 failed"));
    return false;
  }
  Serial.println(F("MS5611 OK"));
  return true;
}

bool Sensors::beginImu() {
  Serial.print(F("Init ICM..."));
  if (!imu.init()) {
    Serial.println(F("ICM failed"));
    return false;
  }
  Serial.println(F("ICM OK"));
  // TODO(march): CONFIRMED BUG. ICM20948_WE::init() sets the accelerometer to
  //   ±2 g, and March never changed it. The 4 g / 5 g launch conditions could
  //   never trigger, so launch was detected by altitude alone. Set the range
  //   the detectors need, e.g. imu.setAccRange(ICM20948_ACC_RANGE_16G), and
  //   use the ADXL375 above 16 g.
  return true;
}

bool Sensors::beginHighG() {
  // TODO: start the ADXL375 (±200 g).
  return false;
}

// TODO(march): ground level is measured once at power-on. The rocket can sit on
//   the pad for an hour while air pressure changes with the weather, so
//   "altitude above ground" drifts by metres. Re-calibrate slowly during
//   PreLaunch (e.g. a running median), freezing it at launch.
// TODO(march): bad barometer reads are not checked here.
void Sensors::calibrateGround() {
  float samples[config::kGroundSamples];
  for (uint8_t i = 0; i < config::kGroundSamples; i++) {
    barometer.read();
    samples[i] = barometer.getAltitude();
    delay(config::kGroundSampleDelayMs);
  }
  groundAltitudeM_ = medianInPlace(samples, config::kGroundSamples);

  Serial.print(F("Ground level: "));
  Serial.println(groundAltitudeM_);
}

void Sensors::read(SensorReading &out) {
  out.timeMs = millis();

  // TODO(march): the MS5611 library waits for two ADC conversions inside read()
  //   (several ms each, longer at high oversampling). Measure it; if it eats
  //   too much of the 50 ms loop, use a non-blocking state machine instead.
  out.baroValid = baroOk_ && barometer.read() == MS5611_READ_OK;
  if (out.baroValid) {
    out.pressurePa = barometer.getPressurePascal();
    out.temperatureC = barometer.getTemperature();
    out.altitudeM = barometer.getAltitude() - groundAltitudeM_;
  }

  out.imuValid = imuOk_;
  if (out.imuValid) {
    imu.readSensor();
    xyzFloat g;
    imu.getGValues(&g);
    out.accelG.x = g.x;
    out.accelG.y = g.y;
    // TODO(march): March used raw z as "vertical" with no calibration. Confirm the
    //   board orientation in the new bay, and remove the accelerometer offset
    //   (measure 1 g on the pad).
    out.accelG.z = g.z;
    xyzFloat gyr;
    imu.getGyrValues(&gyr);
    out.gyroDps.x = gyr.x;
    out.gyroDps.y = gyr.y;
    out.gyroDps.z = gyr.z;
  }

  out.highGValid = false;  // TODO: ADXL375
  gps.update();            // non-blocking; see Gps.h
  out.gps = gps.fix();
}

void Sensors::printStatus() {
  SensorReading r;
  read(r);
  Serial.print(F("MS5611: "));
  Serial.print(r.baroValid ? F("OK  alt ") : F("FAILED"));
  if (r.baroValid) Serial.print(r.altitudeM);
  Serial.println();
  Serial.print(F("ICM-20948: "));
  Serial.print(r.imuValid ? F("OK  accZ ") : F("FAILED"));
  if (r.imuValid) Serial.print(r.accelG.z);
  Serial.println();
  Serial.println(F("ADXL375: TODO"));
  Serial.print(F("GPS: "));
  Serial.println(r.gps.valid ? F("fix") : F("no fix (TODO: Gps not implemented)"));
}

}  // namespace flight
