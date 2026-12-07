// Board.h — brings up the Nano ESP32's buses before any device uses them.
//
// Order matters: igniter pins are made safe by Pyro::begin() first, then
// Board::begin() starts serial, I2C, and SPI. Sensors and the logger only use
// buses that are already running; they never start a bus themselves.
#pragma once

namespace flight {

class Board {
 public:
  // Starts USB serial, I2C (A4/A5), and SPI (D11/D12/D13).
  void begin();

  // Prints every I2C address that answers. Bench check for wiring.
  void scanI2c();
};

}  // namespace flight
