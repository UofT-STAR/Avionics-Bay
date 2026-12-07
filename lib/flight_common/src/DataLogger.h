// DataLogger.h — flight log on the SD card.
//
// Working (March format), one CSV line per sample:
//   state,altitude(cm),accelZ(centi-g),temperature(centi-C)
// and event lines like "FIRE DROGUE,,," so the column count stays the same.
// Values are now written as 32-bit integers: March used 16-bit, which overflowed
// above ~327 m. The text format is unchanged.
// The state column uses FlightState numbers (FlightState.h), which differ from
// March's (0 PRE_LAUNCH, 1 ASCENT, 2 DESCENT, 3 LAND). Update log tools to match.
//
// TODO(march): BIGGEST LOGGER PROBLEM. Every line opens the file, appends, and
//   closes it. Each open/close rewrites FAT and directory sectors on the card,
//   which takes milliseconds to tens of milliseconds and stalls the whole loop
//   (sensors, detectors, igniter timers). Fix: open once in begin(), write lines
//   into the open file (or a RAM buffer), flush() every ~500 ms and right after
//   every event, close only after landing.
// TODO(march): one fixed file name, appended forever: bench tests and flights
//   end up mixed in one file. New file per power-on (FLT001.CSV, FLT002.CSV, ...).
// TODO(march): no timestamp column, so log timing can't be reconstructed.
//   Add millis() as the first column.
// TODO(march): values are scaled to integers (cm, centi-g); floats with fixed
//   decimals are clearer and lose nothing.
// TODO(march): an SD failure at startup silently disables logging for the whole
//   flight. Retry, or show it on the status LED/buzzer so the pad crew notices.
// TODO: header line and more columns (time, gyro, high-g, estimate).
// TODO(GPS): add lat, lon, GPS altitude, satellites columns from reading.gps,
//            and log a "GPS FIX" event the first time a fix arrives.
// TODO: back-up log on the ESP32's internal flash (LittleFS) in case the SD dies.
#pragma once

#include "FlightState.h"
#include "SensorTypes.h"

namespace flight {

class DataLogger {
 public:
  // Mounts the SD card. Board::begin() must have started SPI.
  bool begin();

  void logSample(FlightState state, const SensorReading &reading);
  void logEvent(const char *event);

  bool isReady() const { return ready_; }

 private:
  bool ready_ = false;
};

}  // namespace flight
