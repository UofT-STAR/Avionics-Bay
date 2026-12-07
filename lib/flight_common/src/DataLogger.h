// DataLogger.h — flight log on the SD card (and maybe onboard flash).
//
// TODO: new file per power-on, never overwrite (FLT001.CSV, FLT002.CSV, ...).
// TODO: keep the file open and flush() periodically instead of open/close per line.
// TODO: decide the CSV columns, write a header line, document them in docs/.
// TODO: units: write SI floats or wide integers. (Last year's int16 centimetres
//       overflowed above ~327 m.)
// TODO: consider a RAM ring buffer of pad data so the seconds before launch are kept.
// TODO: back-up storage (onboard flash) in case the SD card dies on landing?
#pragma once

#include "FlightState.h"
#include "SensorTypes.h"

namespace flight {

class DataLogger {
 public:
  // Mounts the card and opens a new log file. Returns false on failure.
  bool begin();

  // One data line: time, state, raw readings, estimate.
  void logSample(FlightState state, const SensorReading &reading, const FlightEstimate &est);

  // One event line, e.g. "LAUNCH", "APOGEE", "FIRE DROGUE".
  void logEvent(uint32_t timeMs, const char *event);

  // Writes buffered data to the card. Call every N samples and after events.
  void flush();

  // Flushes and closes the file (after landing).
  void close();

  bool isReady() const { return ready_; }

 private:
  bool ready_ = false;
};

}  // namespace flight
