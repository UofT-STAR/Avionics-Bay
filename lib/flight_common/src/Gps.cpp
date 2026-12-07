#include "Gps.h"

#include <Arduino.h>

#include "BoardConfig.h"

namespace flight {

bool Gps::begin() {
  // TODO: Serial1.begin(board::kGpsBaud, SERIAL_8N1, board::kGpsRxPin, board::kGpsTxPin);
  // TODO: send configuration commands (update rate, airborne dynamic model).
  // TODO: wait up to ~1 s for any NMEA bytes; return false if nothing arrives.
  Serial.println(F("GPS: TODO"));
  return false;
}

void Gps::update() {
  // TODO: while (Serial1.available()) parser.encode(Serial1.read());
  // TODO: when the parser has a new valid location, fill fix_ (valid, lat, lon,
  //       altitude, satellites) and set lastFixMs_ = millis().
}

bool Gps::hasRecentFix(uint32_t maxAgeMs) const {
  // TODO: return fix_.valid && millis() - lastFixMs_ <= maxAgeMs;
  (void)maxAgeMs;
  return false;
}

}  // namespace flight
