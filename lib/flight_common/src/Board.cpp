#include "Board.h"

#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>

#include "BoardConfig.h"

namespace flight {

void Board::begin() {
  // USB serial. Works only when plugged into a computer; never wait for it,
  // or the flight computer would hang on the pad without a laptop.
  Serial.begin(board::kSerialBaud);

  Wire.begin(board::kI2cSdaPin, board::kI2cSclPin, board::kI2cClockHz);
  SPI.begin();  // default Nano ESP32 SPI pins: D13 SCK, D12 MISO, D11 MOSI

  delay(100);  // March: let sensors power up
}

void Board::scanI2c() {
  Serial.println(F("I2C scan:"));
  for (uint8_t address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      Serial.print(F("  found 0x"));
      Serial.println(address, HEX);
    }
  }
}

}  // namespace flight
