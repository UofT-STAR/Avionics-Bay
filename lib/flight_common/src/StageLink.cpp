#include "StageLink.h"

namespace flight {

bool StageLink::begin() {
  // TODO: start the link hardware.
  return false;
}

void StageLink::send(StageMessage message) {
  // TODO: frame the message (start byte, type, checksum) and send it.
  (void)message;
}

bool StageLink::receive(StageMessage &out) {
  // TODO: read and validate incoming bytes; update lastHeartbeatMs_ on Heartbeat.
  out = StageMessage::None;
  return false;
}

bool StageLink::isConnected(uint32_t nowMs) const {
  // TODO: compare nowMs with lastHeartbeatMs_ against a timeout.
  (void)nowMs;
  return false;
}

}  // namespace flight
