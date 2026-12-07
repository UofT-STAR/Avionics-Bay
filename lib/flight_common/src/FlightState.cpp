#include "FlightState.h"

namespace flight {

const char *stateName(FlightState state) {
  switch (state) {
    case FlightState::Startup:      return "STARTUP";
    case FlightState::PreLaunch:    return "PRE_LAUNCH";
    case FlightState::Boost1:       return "BOOST_1";
    case FlightState::Staging:      return "STAGING";
    case FlightState::Boost2:       return "BOOST_2";
    case FlightState::Coast:        return "COAST";
    case FlightState::Descent:      return "DESCENT";
    case FlightState::MainDeployed: return "MAIN_DEPLOYED";
    case FlightState::Landed:       return "LANDED";
    case FlightState::Fault:        return "FAULT";
  }
  return "UNKNOWN";
}

}  // namespace flight
