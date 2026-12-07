# Development, debugging, and testing

## Understand the code

The code is a **skeleton**: every function has a signature and `TODO` comments, but no working logic yet. Pick a `TODO`, agree on it with Tymon, and implement it.

### What goes where

- **`lib/flight_common/src/`**: anything both stages do. If you are about to copy code from one stage to the other, put it here instead.
- **`src/top/main.cpp`** and **`src/bottom/main.cpp`**: only that stage's state machine and decisions. Each file starts with a state diagram and the open questions for that stage.

### Shared modules

| Module | Job |
| --- | --- |
| `FlightCore` | Runs the shared work every loop (sensors → filter → log → telemetry → igniter timers → LED/buzzer) and owns the modules below. Each stage creates one `FlightCore` and calls `begin()` and `tick()`. |
| `FlightConfig.h` | Every pin, timing, and threshold. No magic numbers in stage code. |
| `FlightState` | Flight phases and their names. |
| `SensorTypes.h` | Plain data: one sensor reading and the filtered estimate. |
| `Sensors` | MS5611 barometer, ICM-20948 IMU, ADXL375 high-g accelerometer, GPS. |
| `Filters` | Turns noisy readings into altitude, vertical speed, and acceleration. |
| `EventDetectors` | Launch, burnout, apogee, main-deploy, and landing detection. |
| `Pyro` | Arming and non-blocking igniter firing. The only code allowed to drive igniter pins. |
| `DataLogger` | CSV flight log on the SD card. |
| `StageLink` | Messages between the top and bottom computers, if the stages communicate. |
| `Telemetry` | Radio downlink to the ground station. |
| `StatusIndicator` | LED and buzzer codes for the pad crew. |

`SensorTypes.h`, `Filters`, and `EventDetectors` contain no Arduino code on purpose, so they can be unit-tested on a computer once a PlatformIO `native` test environment is set up.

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
| `pio` is not recognized | Follow the [PowerShell PATH instructions](../README.md#if-powershell-cannot-find-pio), or open a PlatformIO terminal in VS Code. |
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

Last year's Nano code (tag `nano-2025`) had these problems. Avoid repeating them:

- **Log overflow:** altitude was stored in centimetres as `int16_t`, which overflows above about 327 m.
- **Silent sensor failures:** failed sensors printed an error and the program carried on.
- **Counters that never reset:** some checks counted matching readings without requiring them in a row.
- **Blocking deployment:** the parachute sequence used blocking loops and `delay()`, so sampling stopped during it.
