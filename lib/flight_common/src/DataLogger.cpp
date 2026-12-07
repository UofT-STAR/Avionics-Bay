#include "DataLogger.h"

#include <Arduino.h>
#include <SD.h>
#include <SPI.h>

#include "BoardConfig.h"
#include "FlightConfig.h"

namespace flight {

bool DataLogger::begin() {
  Serial.print(F("Init SD..."));
  ready_ = SD.begin(board::kSdChipSelectPin, SPI, board::kSdSpiHz);
  Serial.println(ready_ ? F("SD OK") : F("SD failed"));
  return ready_;
}

void DataLogger::logSample(FlightState state, const SensorReading &reading) {
  if (!ready_) {
    return;
  }
  // ESP32: FILE_APPEND adds to the file. FILE_WRITE would erase it every time.
  File file = SD.open(config::kLogFilePath, FILE_APPEND);
  if (!file) {
    Serial.println(F("Datalog error"));
    return;
  }
  file.print(static_cast<uint8_t>(state));
  file.print(',');
  file.print(static_cast<int32_t>(reading.altitudeM * 100.0f));
  file.print(',');
  file.print(static_cast<int32_t>(reading.accelG.z * 100.0f));
  file.print(',');
  file.println(static_cast<int32_t>(reading.temperatureC * 100.0f));
  file.close();
}

void DataLogger::logEvent(const char *event) {
  if (!ready_) {
    return;
  }
  File file = SD.open(config::kLogFilePath, FILE_APPEND);
  if (!file) {
    Serial.println(F("Datalog error"));
    return;
  }
  file.print(event);
  file.println(F(",,,"));
  file.close();
}

}  // namespace flight
