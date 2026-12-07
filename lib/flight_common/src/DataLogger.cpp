#include "DataLogger.h"

#include "FlightConfig.h"

namespace flight {

bool DataLogger::begin() {
  // TODO: SD.begin(config::kSdChipSelectPin); find next free file name; open it;
  //       write the CSV header.
  ready_ = false;
  return ready_;
}

void DataLogger::logSample(FlightState state, const SensorReading &reading,
                           const FlightEstimate &est) {
  // TODO: write one CSV line.
  (void)state;
  (void)reading;
  (void)est;
}

void DataLogger::logEvent(uint32_t timeMs, const char *event) {
  // TODO: write an event line, then flush() so events survive a crash.
  (void)timeMs;
  (void)event;
}

void DataLogger::flush() {
  // TODO
}

void DataLogger::close() {
  // TODO
  ready_ = false;
}

}  // namespace flight
