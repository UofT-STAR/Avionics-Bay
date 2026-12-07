// Gps.h — GPS receiver on a hardware UART. Write all GPS code here.
//
// Who uses it:
//   Sensors::read()        copies the latest fix into SensorReading::gps
//   DataLogger             writes lat/lon/alt/sats columns          (TODO there)
//   Telemetry              sends position, most important after landing (TODO there)
//   StatusIndicator        beep pattern for "no fix" on the pad     (TODO there)
//   FlightCore::whileLanded keeps logging/sending position for recovery (TODO there)
//
// TODO(hardware): which GPS module (u-blox NEO-M8N / M9N / M10?), 3.3 V power,
//                 antenna placement (not inside a carbon fibre or metal section).
// TODO(hardware): UART pins in BoardConfig.h (kGpsRxPin / kGpsTxPin). The Nano
//                 ESP32's D0/D1 are free (USB serial is separate) — confirm.
// TODO: choose a parser library (e.g. mikalhart/TinyGPSPlus) and add it to
//       platformio.ini lib_deps.
// TODO: configure the module at startup: baud rate, update rate (5–10 Hz),
//       and "airborne" dynamic model — the default model stops reporting
//       above a few g or high altitude on many modules.
// TODO: GPS altitude is not good enough to detect apogee. Use it only for
//       logging, telemetry, and finding the rocket.
#pragma once

#include <stdint.h>

#include "SensorTypes.h"

namespace flight {

class Gps {
 public:
  // Starts the UART and configures the module. Returns false if no data
  // arrives within a short timeout.
  // TODO: implement.
  bool begin();

  // Reads whatever bytes are waiting and feeds the parser.
  // Call every loop. Must never block waiting for a full sentence.
  // TODO: implement.
  void update();

  // Latest fix. GpsFix::valid is false until the first good fix.
  const GpsFix &fix() const { return fix_; }

  // True if a fix arrived within `maxAgeMs`.
  // TODO: implement (compare millis() with the time of the last valid fix).
  bool hasRecentFix(uint32_t maxAgeMs) const;

 private:
  GpsFix fix_;
  uint32_t lastFixMs_ = 0;
};

}  // namespace flight
