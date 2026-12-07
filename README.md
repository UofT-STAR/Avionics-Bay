# Avionics Bay

Flight software for UofT STAR's two-stage rocket. Each stage has its own flight computer, an **Arduino Nano ESP32**, running its own program. Code both stages need lives in a shared library. Written in Arduino C++ and built with [PlatformIO](https://platformio.org/).

> **Status: March flight logic, ported to the Nano ESP32.** Both stages run the single-stage logic flown on 28 March 2026: barometer and IMU readings, SD logging, launch, apogee and landing detection, and the drogue-then-main recovery sequence. The two-stage parts (burnout, separation, sustainer ignition) and the new hardware (GPS, high-g accelerometer, radio, stage link) are still `TODO`s. Nothing has been tested on the new board yet. March's code worked but has known weaknesses, each marked `TODO(march)` in the code.

## New to the team?

Start with **[docs/start-here.md](docs/start-here.md)**. It covers joining, setup, building, and your first pull request. No hardware is needed.

| Contact | Ask about |
| --- | --- |
| **Tymon Cui** ([@ccTymon](https://github.com/ccTymon)), avionics lead | Tasks, firmware review, hardware sessions. |
| **Kai** ([@KaiYT1](https://github.com/KaiYT1)) | GitHub access, signing, permissions, PR workflow. |

## Build

With PlatformIO installed ([setup guide](docs/setup.md)), from the repository folder:

```sh
pio run                    # build both stages
pio run -e top_stage       # build one stage
pio run -e bottom_stage
```

A successful build does not upload anything or test any hardware. For uploading and bench testing, see [First hardware session](docs/setup.md#first-hardware-session).

## Repository layout

```
platformio.ini          build settings: one environment per stage
src/top/main.cpp        top stage (sustainer) state machine
src/bottom/main.cpp     bottom stage (booster) state machine
lib/flight_common/src/  code both stages share (FlightCore, Board, sensors, pyro, logger, ...)
docs/                   setup, development, and signing guides
```

**Rule of thumb:** code that both stages need goes in `lib/flight_common/`, and code only one stage needs goes in `src/<stage>/`.

**Want to work on a specific part (GPS, igniters, logging, ...)?** [Where to write code](docs/development.md#where-to-write-code) lists the file and function for each one.

## Not decided yet

- **Wiring:** pins in `BoardConfig.h` keep March's positions on the Nano header (I2C A4/A5, SD on D10–D13, igniters D6/D8). Pins for the new parts are not assigned yet.
- **Thresholds:** `FlightConfig.h` holds March's values, which were tuned for last year's rocket. They need checking against this rocket's simulation.
- **What each stage does differently:** separation, second-stage ignition, recovery, and whether the stages talk to each other. Each stage's `main.cpp` lists its open questions.
- **Hardware:** wiring diagram, sensor breakout models, and an approved bench setup. The ESP32 runs at **3.3 V**: see the warnings at the top of `BoardConfig.h` before reusing March's igniter circuit.
- **Process:** reviewer rotation, required checks for merging, and the separate approval process for hardware and flight.

Nothing in this repository establishes flight readiness.

## Documentation

- [Start here](docs/start-here.md): onboarding overview
- [Setup](docs/setup.md): tools, cloning, signing, building, first hardware session
- [Development](docs/development.md): code structure, debugging, testing
- [Signing](docs/signing.md): guided commit-signing setup
- [Contributing](CONTRIBUTING.md): how to pick up work and get it reviewed

## Previous rocket

Last year's single-stage Arduino Nano code, flown on 28 March 2026, is the base for the current logic. The original is kept under the Git tag [`nano-2025`](https://github.com/UofT-STAR/Avionics-Bay/tree/nano-2025).
