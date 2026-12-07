// StageLink.h — messages between the top and bottom flight computers.
//
// TODO: decide with the team whether the stages talk at all. If not, delete this
//       module and have each stage detect events on its own.
// TODO(hardware): physical link — UART over the interstage connector? a single
//       GPIO "separation" line? breakwire? It must fail safe when the wire is cut
//       at separation.
// TODO: never let a message alone fire a pyro; the receiver must confirm with
//       its own sensors.
#pragma once

#include <stdint.h>

namespace flight {

enum class StageMessage : uint8_t {
  None = 0,
  Heartbeat = 1,        // "I'm alive" — TODO: rate
  LaunchDetected = 2,
  BurnoutDetected = 3,  // bottom → top
  SeparationFired = 4,  // bottom → top
  Abort = 5,            // TODO: who can send it, what it does
};

class StageLink {
 public:
  bool begin();

  void send(StageMessage message);

  // Returns true and fills `out` if a message arrived since the last call.
  bool receive(StageMessage &out);

  // False once heartbeats stop (e.g. after separation).
  bool isConnected(uint32_t nowMs) const;

 private:
  uint32_t lastHeartbeatMs_ = 0;
};

}  // namespace flight
