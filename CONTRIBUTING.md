# Contributing

Set up first with the [setup checklist](docs/setup.md#setup-checklist), including [commit signing](docs/signing.md). Coordinate tasks and firmware review with **Tymon** (@ccTymon). Ask **Kai** (@KaiYT1) about GitHub access, signing, or workflow errors.

## 1. Pick a task

March's flight logic is ported and works; most remaining work means implementing a `TODO` for the two-stage parts and new hardware.

1. Find one: use [Where to write code](docs/development.md#where-to-write-code) to find the file for the part you're interested in, then search it for `TODO`. Or ask Tymon. Good first tasks are in the pure-C++ modules (`Filters`, `EventDetectors`), because they need no hardware: for example vertical speed in `AltitudeFilter`, or `BurnoutDetector`.
2. Tell Tymon which `TODO` you are taking, so two people don't do the same one.
3. Keep it small: one module or one function per pull request.

Tags on TODOs:

- `TODO(march)`: code carried over from the March flight that works but is known to be bad, with the reason written next to it. Fixing these is high priority, and the `ApogeeDetector` one is a safety issue.
- `TODO(GPS)`: places that need to use GPS data once `Gps` works.
- `TODO(hardware)` and `TODO(sim)`: blocked on hardware details or simulation data. Check with Tymon before starting one.

## 2. Code rules

- **Where code goes:** both stages → `lib/flight_common/`; one stage → `src/top/` or `src/bottom/`. Never copy code between stages; move it to the shared library instead.
- **No magic numbers:** pins, timings, and thresholds go in `FlightConfig.h`, with a comment saying where the value came from (datasheet, simulation file, test).
- **No blocking:** no `delay()` or waiting loops in flight code. Use `millis()` and timestamps.
- **State changes** only through `core.setState()`, so every transition is logged.
- **Igniters** only through `Pyro`, and only when armed.
- **Keep TODOs accurate:** delete a `TODO` when you finish it. If you leave part of it, rewrite the `TODO` to say what's left.

## 3. Make the change

1. In GitHub Desktop, fetch and update `main`, then create a branch from it. Name it after the work, for example `feature/apogee-detector`, `fix/logger-overflow`, or `docs/setup-typos`. Never work directly on `main`.
2. Make the change, then build both stages if you touched shared code:

   ```sh
   pio run
   ```

3. In **Changes**, check that every file is one you meant to change. Keep build output, credentials, and personal settings (serial ports, `.vscode/settings.json`) out of commits. Don't mix formatting-only changes with behavior changes.
4. Commit with a short title that says what changed, such as `Implement ApogeeDetector`. If needed, add a short description of why. Publish the branch and check that GitHub shows **Verified** on the commit. If Desktop signing isn't working yet, see the [signing guide](docs/signing.md#5-make-your-first-real-signed-commit).

## 4. Open a pull request

Open a PR from your branch into `main` and request review from **UofT-STAR/Avionics**. If that team isn't available in the list, ask Kai. In the description, include:

- **What and why:** which `TODO` or task this covers.
- **Which stage(s):** top, bottom, or shared.
- **How you checked it:** build result, tests, bench observations. Say plainly what you could *not* test. A build alone doesn't prove the code works.
- **For hardware tests:** board and revision, wiring, setup, and what you saw.

### Merge rules for `main`

- Every commit must be **signed** (Verified).
- At least one **approval from the Avionics team**, from someone other than whoever pushed last. One eligible reviewer is enough.
- If you push again after approval, the new push needs approval too.
- Force pushes and deleting `main` are blocked.

Merge only when GitHub shows that all requirements are met. If something is blocking you, ask Kai rather than trying to get around the rules.

## Asking for help

- **Git or GitHub problems:** send Kai your operating system, branch, what you ran or clicked, what you expected, and the error.
- **Code or hardware:** send Tymon your setup and what you observed.

Never share tokens, passwords, or private keys.
