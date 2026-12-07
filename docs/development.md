# Development, debugging, and testing

## Where to write code

Find the part you want to work on, open that file, and search it for `TODO`. All shared files are in `lib/flight_common/src/`.

| I want to work on... | Open | Where in the file |
| --- | --- | --- |
| **GPS** | `Gps.h` / `Gps.cpp` | `begin()`, `update()`, `hasRecentFix()`. Pins and baud in `BoardConfig.h`. Then search for `TODO(GPS)` in `DataLogger.h`, `Telemetry.h`, `StatusIndicator.h`, `FlightCore.cpp` |
| Barometer or IMU | `Sensors.cpp` | `beginBarometer()`, `beginImu()`, `read()` |
| High-g accelerometer (ADXL375) | `Sensors.cpp` | `beginHighG()`, `read()`. Address in `BoardConfig.h` |
| Altitude, vertical speed, tilt | `Filters.cpp` | `AltitudeFilter::update()` |
| Launch, apogee, landing detection | `EventDetectors.cpp` | that detector's `update()`. Thresholds in `FlightConfig.h` |
| Burnout or main-chute detection | `EventDetectors.cpp` | `BurnoutDetector::update()`, `MainDeployDetector::update()` |
| Igniters, arming, continuity | `Pyro.cpp` | `arm()`, `fire()`, `hasContinuity()`, `update()` |
| SD log format or file naming | `DataLogger.cpp` | `begin()`, `logSample()`, `logEvent()` |
| Radio to the ground station | `Telemetry.cpp` | `begin()`, `update()` |
| Messages between the two computers | `StageLink.cpp` | `begin()`, `send()`, `receive()` |
| LED and buzzer codes | `StatusIndicator.cpp` | `begin()`, `update()` |
| Pins and buses | `BoardConfig.h`, `Board.cpp` | constants; `Board::begin()` |
| Thresholds and timings | `FlightConfig.h` | the matching constant |
| Startup order or the main loop | `FlightCore.cpp` | `begin()`, `tick()` |
| Separation, sustainer ignition, what one stage does differently | `src/top/main.cpp` or `src/bottom/main.cpp` | the `handle...()` function for that flight state |

If your change doesn't fit a row, ask Tymon before adding a new file.

## Understand the code

Both stages run on an **Arduino Nano ESP32** (ESP32-S3, 3.3 V). The logic that flew in March 2026 is ported into the shared modules, and the newer parts are still `TODO`s. Pick a `TODO`, agree on it with Tymon, and implement it.

### What goes where

- **`lib/flight_common/src/`**: anything both stages do. If you are about to copy code from one stage to the other, put it here instead.
- **`src/top/main.cpp`** and **`src/bottom/main.cpp`**: only that stage's state machine and decisions. Each file starts with what works now, the target state diagram, and the open questions for that stage.

### Shared modules

| Module | Job | Status |
| --- | --- | --- |
| `FlightCore` | Startup order and the shared loop (igniter timers → sensors → filter → log → telemetry → LED/buzzer). Also the shared flight steps `checkLaunch`, `checkApogeeRecovery`, `checkLanding`. | Working |
| `Board`, `BoardConfig.h` | Nano ESP32 pins and buses. Starts serial, I2C, and SPI before any device uses them. | Working |
| `FlightConfig.h` | Every timing and threshold. No magic numbers in stage code. | March values |
| `FlightState` | Flight phases and their names. | Working |
| `SensorTypes.h` | Plain data: one sensor reading and the filtered estimate. | Working |
| `Sensors` | MS5611 barometer and ICM-20948 IMU, ground calibration. Starts `Gps` and copies its fix. | Working; high-g `TODO` |
| `Gps` | GPS receiver on Serial1: parsing, fix, configuration. | `TODO` |
| `Filters` | Median, and the altitude/acceleration estimate. | Pass-through like March; vertical speed `TODO` |
| `EventDetectors` | Launch, apogee, landing (March logic); burnout, main deploy. | Burnout and main deploy `TODO` |
| `Pyro` | Arming, non-blocking firing, and March's recovery sequence. The only code allowed to drive igniter pins. | Working; continuity `TODO` |
| `DataLogger` | March CSV log on the SD card. | Working; new file per flight `TODO` |
| `StageLink` | Messages between the top and bottom computers, if the stages communicate. | `TODO` |
| `Telemetry` | Radio downlink to the ground station. | `TODO` |
| `StatusIndicator` | LED and buzzer codes for the pad crew. | `TODO` |

`SensorTypes.h`, `FlightConfig.h`, `Filters`, and `EventDetectors` contain no Arduino code on purpose, so they can be unit-tested on a computer once a PlatformIO `native` test environment is set up.

### What changed from the March code

- **Recovery sequence is non-blocking.** The timeline is the same (drogue 0–1.5 s, main 4.5–6 s after apogee), but sampling and logging keep running during it.
- **Igniters are armed at launch detection.** March had no arming, so nothing could stop a misfire on the pad.
- **Log values are 32-bit**, so altitude no longer overflows above about 327 m. The text format is the same, but the state numbers follow `FlightState.h`.
- **The log appends.** On the ESP32, `FILE_WRITE` would erase the file each time, so the logger uses `FILE_APPEND`.
- **Pins use the board labels** (`D6`, `D10`, `A4`), which the Nano ESP32 core maps to the right ESP32-S3 GPIO.

### Rules for implementing

- **No blocking:** never use `delay()` in flight code. Use timestamps (`core.stateEnteredMs()`, `millis()`).
- **Change state only through `core.setState()`**, so every transition is logged.
- **Igniters only through `Pyro`**, and only when armed.

## Build and inspect

From the repository root in a PlatformIO terminal:

```sh
pio run
```

For more compiler detail:

```sh
pio run -e top_stage -v
```

If you suspect stale build output, clean and rebuild:

```sh
pio run -t clean
pio run
```

Read the first meaningful compiler error before the later errors it causes. Check the file being compiled, selected environment, and dependency versions. The configuration contains a mix of version constraints and an unversioned `SD` dependency, so do not assume every fresh installation resolves identically.

## Diagnose a bench problem

| Symptom | First checks |
| --- | --- |
| `pio` is not recognized | Follow the [PowerShell PATH instructions](setup.md#if-powershell-cannot-find-pio), or open a PlatformIO terminal in VS Code. |
| Library or platform installation fails | Read the download error and check network access; retain the error output. |
| Upload fails or port cannot be opened | Confirm board and bootloader, detected port, data cable, and that no other monitor owns the port. |
| Serial output is unreadable | Confirm monitor speed is 115200 baud. |
| Stage program prints nothing | Confirm the correct program was uploaded, then inspect sensor initialization, power, I2C wiring, address configuration, and data-ready status with a teammate. |
| Edits appear to have no effect | Check you edited the right stage (`src/top` or `src/bottom`) and built that environment. Changes in `lib/flight_common` affect both. |

Add small, clearly labeled serial diagnostics around the failing operation. Avoid printing so much that it changes the timing you are trying to inspect. Record enough context to reproduce the issue before changing several things at once.

No hardware debugger configuration is checked in. Serial diagnostics are the documented starting point; breakpoint debugging needs confirmation of board, probe, wiring, and tooling support.

## Testing and evidence

There is currently no checked-in automated test suite or CI workflow. A successful compile verifies only the selected program's build, not sensor correctness, timing, or flight behavior.

Use these levels as a proposed testing progression:

1. **Build:** compile the affected program and report the environment and result.
2. **Sensor-only bench check:** on an approved setup, verify initialization and plausible readings, including a controlled orientation change. Save representative serial output.
3. **Logic tests:** as testable modules are introduced, use synthetic readings to check state transitions, counters, invalid data, and boundary cases without actuating hardware. This infrastructure still needs to be built.
4. **Integration review:** agree on a hardware test procedure and acceptance criteria with the team before testing the larger avionics program.

For every test, record source revision, environment, hardware/setup if applicable, input or action, expected result, actual result, and pass/fail. If a check was not run, say so.

## Lessons from last year's code

Last year's Nano code (tag `nano-2025`) had these problems:

- **Log overflow** (fixed in the port): altitude was stored in centimetres as `int16_t`, which overflows above about 327 m.
- **Blocking deployment** (fixed in the port): the parachute sequence used blocking loops and `delay()`, so sampling stopped during it.
- **Silent sensor failures** (still open): failed sensors print an error and the program carries on.
- **Counters that don't need readings in a row** (still open): apogee and landing count matching readings without requiring them to be consecutive.
- **IMU range** (still open, confirmed): the ICM-20948 library defaults to ±2 g and March never changed it, so the 4 g and 5 g launch conditions could never trigger. Launch was detected by altitude only.
- **Apogee on acceleration** (still open, dangerous for two stages): any reading below −1 g counts towards apogee, and drag after burnout produces exactly that while the rocket is still climbing.
- **Logger opens and closes the file for every line** (still open): this stalls the loop on every write.

Every one of these is marked `TODO(march)` in the code. Search for it to find them all.
