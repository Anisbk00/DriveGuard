# DriveGuard

A C++17 project for simulating and validating industrial
motor drive behaviour.

The application processes motor telemetry, detects abnormal
operating conditions and verifies drive responses through
automated testing.

## Features

- Motor simulation and telemetry processing.
- Drive state management.
- Fault detection and diagnostic event history.
- Telemetry source abstraction and dependency injection.
- CSV scenario loading and replay.
- Input validation and exception handling.
- Automated unit and regression tests.
- CMake build configuration.

## Architecture

| Component | Responsibility |
|---|---|
| DriveController | Drive state management |
| MotorSimulator | Motor telemetry simulation |
| ItelemetrySource | Common telemetry interface |
| ScenarioLoader | CSV parsing and validation |
| ScenarioSource | Scenario replay |
| FaultDetector | Fault detection |
| FaultManager | Fault management and history |
| DriveRuntime | Component coordination |

## Build

Requirements: C++17 compiler, CMake 3.20 or later,
Ninja and GoogleTest.

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

## Running scenarios

```bash
.\build\driveguard.exe scenarios/normal.csv
.\build\driveguard.exe scenarios/overcurrent.csv
.\build\driveguard.exe scenarios/overtemperature.csv
```

The application displays telemetry at each simulation step
and the number of recorded fault events.

## Automated testing

The test suite uses GoogleTest and CTest.

```bash
ctest --test-dir build --output-on-failure
```

### Unit tests

Seven tests cover drive initialization, startup, shutdown,
invalid state transitions, fault reporting and reset behaviour.

### Regression tests

| Test ID | Scenario | Expected behaviour |
|---|---|---|
| DG_001 | Normal operation | No faults, drive remains running |
| DG_002 | Overcurrent | Fault detected at tick 3 |
| DG_003 | Overtemperature | Fault detected at tick 4 |

Latest local test result: 10/10 tests passed.

## Next steps

- Extend automated test coverage.
- Python-based test reporting.
- Continuous integration with GitHub Actions.
- Interactive telemetry and diagnostics dashboard.
- Hardware integration.

## Technologies

C++17, STL, CMake, GoogleTest, CTest, Git.

## Project scope

DriveGuard is a software simulation and validation prototype.
It is not intended to control real industrial equipment.
