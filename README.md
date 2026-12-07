# Avionics Bay

Flight software for UofT STAR's two-stage rocket. Each stage has its own flight computer running its own program. Code both stages need lives in a shared library. Written in Arduino C++ and built with [PlatformIO](https://platformio.org/).

> **Status: skeleton.** Every function has a signature and `TODO` comments but no working logic yet. The code builds but does nothing in flight. Search for `TODO` to find work to pick up.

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
lib/flight_common/src/  code both stages share (FlightCore, sensors, pyro, logger, ...)
docs/                   setup, development, and signing guides
```

**Rule of thumb:** code that both stages need goes in `lib/flight_common/`, and code only one stage needs goes in `src/<stage>/`. [docs/development.md](docs/development.md#understand-the-code) explains each shared module.

## Not decided yet

- **Board:** the new flight computer's chip and pinout are not confirmed. `platformio.ini` uses an ATmega328P placeholder so the code builds. Pins and thresholds in `FlightConfig.h` are `0` placeholders.
- **What each stage does differently:** separation, second-stage ignition, recovery, and whether the stages talk to each other. Each stage's `main.cpp` lists its open questions.
- **Hardware:** wiring diagram, sensor breakout models, voltage levels, and an approved bench setup.
- **Process:** reviewer rotation, required checks for merging, and the separate approval process for hardware and flight.

Nothing in this repository establishes flight readiness.

## Documentation

- [Start here](docs/start-here.md): onboarding overview
- [Setup](docs/setup.md): tools, cloning, signing, building, first hardware session
- [Development](docs/development.md): code structure, debugging, testing
- [Signing](docs/signing.md): guided commit-signing setup
- [Contributing](CONTRIBUTING.md): how to pick up work and get it reviewed

## Previous rocket

Last year's single-stage Arduino Nano code, flown on 28 March 2026, is not on `main`. It is kept under the Git tag [`nano-2025`](https://github.com/UofT-STAR/Avionics-Bay/tree/nano-2025).
