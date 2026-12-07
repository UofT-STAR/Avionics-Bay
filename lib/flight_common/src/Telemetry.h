// Telemetry.h — radio downlink to the ground station.
//
// TODO(hardware): which radio (LoRa? XBee?), frequency, and is it on both stages?
// TODO: packet format (binary, fixed size, with checksum) — document it for the
//       ground station software.
// TODO: GPS position is the priority after landing, for recovery.
#pragma once

#include "FlightState.h"
#include "SensorTypes.h"

namespace flight {

class Telemetry {
 public:
  bool begin();

  // Sends one packet if config::kTelemetryIntervalMs has passed. Must not block.
  void update(uint32_t nowMs, FlightState state, const SensorReading &reading,
              const FlightEstimate &est);

 private:
  uint32_t lastSendMs_ = 0;
};

}  // namespace flight
