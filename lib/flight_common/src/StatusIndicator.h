// StatusIndicator.h — LED and buzzer so the pad crew can tell the state without a laptop.
//
// TODO: agree on beep codes (e.g. 1 beep = ready, 2 = sensor fault, continuous = armed)
//       and list them in docs/ for the launch checklist.
// TODO: beep pattern after landing to help find the rocket.
// TODO(GPS): distinct pattern on the pad until Gps::hasRecentFix(), so the
//            crew knows to wait for a fix before launch.
#pragma once

#include "FlightState.h"

namespace flight {

class StatusIndicator {
 public:
  void begin();

  // Call every loop. Non-blocking.
  void update(uint32_t nowMs, FlightState state, bool pyrosArmed, bool sensorsOk);
};

}  // namespace flight
