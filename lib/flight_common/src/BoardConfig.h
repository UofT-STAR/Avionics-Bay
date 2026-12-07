// BoardConfig.h — pins and buses for the Arduino Nano ESP32 (both stages).
//
// Pins use the board's printed labels (D6, D10, A4, ...). The Nano ESP32 core maps
// these to the right ESP32-S3 GPIO, so always use the label constants, never raw
// GPIO numbers.
//
// The Nano ESP32 has the same header layout as the old Nano, so March's wiring
// keeps the same pin positions: I2C on A4/A5, SPI on D11/D12/D13, SD CS on D10,
// igniters on D6 (drogue) and D8 (main).
//
// HARDWARE WARNINGS (TODO(hardware): check each one on the new board):
//   - The ESP32 runs at 3.3 V. Igniter MOSFETs must be logic-level and fully on
//     at Vgs = 3.3 V; a MOSFET that worked from the old 5 V Nano may not.
//   - Pins float during boot, until Pyro::begin() runs. Every MOSFET gate needs
//     a pull-down resistor so an igniter can't fire at power-on.
//   - SD modules built for 5 V may need 5 V power (VBUS) even with 3.3 V signals.
//   - D13 is both SPI clock and the built-in LED; don't use LED_BUILTIN for status.
#pragma once

#include <Arduino.h>

namespace flight {
namespace board {

constexpr int kNotConnected = -1;

// Igniter MOSFET gates (March wiring)
constexpr int kPyroDroguePin = D6;              // March "MOSFET_PIN2", small/side chute
constexpr int kPyroMainPin = D8;                // March "MOSFET_PIN1", main chute
constexpr int kPyroSeparationPin = kNotConnected;  // TODO(hardware): separation charge, if used
constexpr int kPyroSustainerPin = kNotConnected;   // TODO(hardware): top stage sustainer igniter

// SD card (SPI on D11 MOSI / D12 MISO / D13 SCK)
constexpr int kSdChipSelectPin = D10;
constexpr uint32_t kSdSpiHz = 4000000;          // TODO: raise if the card/wiring is reliable

// I2C (A4 SDA / A5 SCL) for MS5611 and ICM-20948
constexpr int kI2cSdaPin = A4;
constexpr int kI2cSclPin = A5;
// TODO(march): 100 kHz is the slowest I2C speed. Both sensors support 400 kHz;
//   raising it shortens every read. Test with the real wiring first.
constexpr uint32_t kI2cClockHz = 100000;        // March: 100 kHz
constexpr uint8_t kImuI2cAddress = 0x68;        // ICM-20948 with AD0 low (March)

// Serial over the USB-C port
constexpr uint32_t kSerialBaud = 115200;

// GPS on hardware UART Serial1 (see Gps.h).
// TODO(hardware): confirm pins and baud for the chosen module, then use these
//                 in Gps::begin().
constexpr int kGpsRxPin = D0;      // board RX <- GPS TX
constexpr int kGpsTxPin = D1;      // board TX -> GPS RX
constexpr uint32_t kGpsBaud = 9600;  // most modules' default; raise after configuring

// TODO(hardware): ADXL375 high-g accelerometer bus/address, radio pins,
//                 stage-link pins, status LED/buzzer pins.

}  // namespace board
}  // namespace flight
