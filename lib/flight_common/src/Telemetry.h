// Telemetry.h — radio downlink to the ground station.
//
// TODO(hardware): which radio (LoRa? XBee?), frequency, and is it on both stages?
// TODO: packet format (binary, fixed size, with checksum) — document it for the
//       ground station software.
// TODO(GPS): include reading.gps (lat, lon, satellites) in every packet.
// TODO(GPS): after landing, send position only, at a slower rate, for as long
//            as the battery lasts — this is how the rocket gets found.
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
