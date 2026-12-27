# DriveGuard

A C++17 project for simulating and validating industrial motor drive behaviour.

The project focuses on drive state management, fault
detection, telemetry processing and scenario-based testing.

## Current implementation

- Motor simulation with speed, current and temperature measurements.
- Drive state management.
- Fault detection and diagnostic event history.
- Telemetry source abstraction and dependency injection.
- CSV scenario loading with input validation.
- Scenario execution through command-line arguments.
- Exception handling for invalid scenario files.

## Architecture

The project separates telemetry acquisition, drive control
and fault management into independent components.

| Component | Responsibility |
|---|---|
| DriveController | Drive state management |
| MotorSimulation | Motor telemetry simulation |
| ItelemetrySource | Common telemetry interface |
| ScenarioLoader | CSV parsing and validation |
| ScenarioSource | Recorded scenario replay |
| FaultDetector | Fault detection |
| FaultManager | Fault management and history |
| DriveRuntime | Component coordination |

## Running a scenario

After compilation, provide the scenario filename
as a command-line argument:

```bash
driveguard.exe scenarios/normal.csv
driveguard.exe scenarios/overcurrent.csv
driveguard.exe scenarios/overtemperature.csv
```

The application processes each measurement and displays
the corresponding telemetry and recorded fault events.

## Next steps

- Automated unit, integration and system tests.
- Python-based test reporting.
- Continuous integration with GitHub Actions.
- Interactive monitoring and diagnostics dashboard.
- Hardware integration.

## Technologies

C++17, STL, Git, VS Code.
