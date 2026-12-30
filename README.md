# DriveGuard

### Embedded Motor Drive Simulation & Automated Validation Framework

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus)
![Python](https://img.shields.io/badge/Python-3-3776AB?logo=python&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.20+-064F8C?logo=cmake)
![Testing](https://img.shields.io/badge/Testing-GoogleTest-4285F4)
![CI/CD](https://img.shields.io/badge/CI%2FCD-GitHub%20Actions-2088FF?logo=githubactions&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Desktop%20%7C%20ESP32-555555)

DriveGuard is a C++17 software framework for simulating, monitoring and
validating industrial motor drive behaviour under normal and abnormal
operating conditions.

The project combines a portable drive control core, fault detection,
multithreaded telemetry processing, automated regression testing,
execution-time analysis and an interactive engineering dashboard.

It provides a reproducible environment for investigating drive behaviour,
evaluating software changes and validating fault-handling logic before
hardware integration.

The C++ runtime remains the central component of the architecture.
Python automation, visualization and continuous integration extend its
validation and diagnostic capabilities.

---

## Table of contents

- [Project objectives](#project-objectives)
- [Key capabilities](#key-capabilities)
- [System architecture](#system-architecture)
- [Drive control](#drive-control)
- [Fault detection and diagnostics](#fault-detection-and-diagnostics)
- [Scenario-based simulation](#scenario-based-simulation)
- [Multithreaded telemetry](#multithreaded-telemetry)
- [Performance analysis](#performance-analysis)
- [Automated testing](#automated-testing)
- [Python validation framework](#python-validation-framework)
- [Regression analysis](#regression-analysis)
- [Engineering dashboard](#engineering-dashboard)
- [Embedded integration](#embedded-integration)
- [Continuous integration and delivery](#continuous-integration-and-delivery)
- [Getting started](#getting-started)
- [Engineering decisions](#engineering-decisions)
- [Technologies](#technologies)
- [Project scope](#project-scope)

---

## Project objectives

Industrial drive software must respond consistently to abnormal operating
conditions while maintaining predictable execution behaviour.

Testing these conditions directly on physical equipment can require
specialized hardware and controlled laboratory environments.

DriveGuard provides a software-based validation environment designed to:

- Reproduce normal and abnormal motor operating conditions.
- Verify drive state transitions and fault responses.
- Detect unexpected behavioural changes after software modifications.
- Investigate faults through recorded telemetry.
- Evaluate execution-time characteristics.
- Automate software validation and reporting.
- Support the reuse of control logic across desktop and embedded targets.

The project follows a Software-in-the-Loop (SIL) approach, complemented
by embedded target integration.

---

## Key capabilities

| Area | Capabilities |
|---|---|
| Drive control | State machine, startup, shutdown and fault recovery |
| Motor simulation | Simulated speed, current and temperature |
| Protection logic | Overcurrent and overtemperature detection |
| Diagnostics | Fault history and telemetry snapshots |
| Scenario replay | Reproducible CSV-based test scenarios |
| Concurrency | Producer-consumer telemetry processing |
| Performance | Execution-time monitoring and budget analysis |
| Verification | Unit, integration and regression testing |
| Automation | Python-based validation and JSON reporting |
| Regression analysis | Baseline comparison and change detection |
| Visualization | Interactive telemetry and diagnostic dashboard |
| Embedded systems | Shared C++ control logic and ESP32 integration |
| CI/CD | Automated builds, tests and validation artifacts |

---

## System architecture

DriveGuard separates control logic, telemetry acquisition, diagnostics
and validation into independent components.

This allows the same drive runtime to operate with different telemetry
sources while preserving its control and fault-handling behaviour.

```mermaid
flowchart TD
    A[Motor Simulator] --> D[Telemetry Interface]
    B[CSV Scenario Replay] --> D
    C[Embedded Telemetry] --> D

    D --> E[Drive Runtime]

    E --> F[Drive Controller]
    E --> G[Fault Detector]
    G --> H[Fault Manager]
    H --> F

    E --> I[Telemetry Queue]
    E --> J[Performance Monitor]

    I --> K[Engineering Dashboard]
    H --> K
    J --> K

    E --> L[Automated Tests]
    L --> M[Python Validation]
    J --> M

    M --> N[Validation Reports]
    N --> K
    M --> O[GitHub Actions]
```

### Core components

| Component | Responsibility |
|---|---|
| [DriveController](src/DriveController.cpp) | Drive state transitions and command handling |
| [DriveRuntime](src/DriveRuntime.cpp) | Coordination of the simulation and control cycle |
| [MotorSimulator](src/MotorSimulator.cpp) | Generation of simulated motor telemetry |
| `ItelemetrySource` | Common interface for telemetry providers |
| [ScenarioLoader](src/ScenarioLoader.cpp) | CSV parsing and input validation |
| [ScenarioSource](src/ScenarioSource.cpp) | Sequential replay of recorded measurements |
| [FaultDetector](src/FaultDetector.cpp) | Evaluation of protection thresholds |
| [FaultManager](src/FaultManager.cpp) | Active fault tracking and diagnostic history |
| [TelemetryQueue](src/TelemetryQueue.cpp) | Thread-safe telemetry exchange |
| [PerformanceMonitor](src/PerformanceMonitor.cpp) | Execution-time statistics and budget monitoring |
| [Validation Runner](tools/validate.py) | Automated build, testing and reporting |

### Runtime execution cycle

Each simulation step performs the following operations:

1. Read the current drive state.
2. Advance the selected telemetry source.
3. Acquire the latest motor measurements.
4. Evaluate protection conditions.
5. Update active faults and diagnostic history.
6. Apply the corresponding drive state transition.
7. Make telemetry available for monitoring and analysis.

The runtime uses dependency injection to allow telemetry sources to be
replaced without modifying the control logic.

---

## Drive control

The drive controller implements a finite-state machine with three
operating states.

| State | Description |
|---|---|
| `Stopped` | Drive is inactive and available for startup |
| `Running` | Drive is operating normally |
| `Faulted` | A fault has interrupted normal operation |

### State machine

```mermaid
stateDiagram-v2
    [*] --> Stopped

    Stopped --> Running : Start
    Running --> Stopped : Stop

    Running --> Faulted : Fault detected
    Stopped --> Faulted : Fault reported

    Faulted --> Stopped : Valid reset
```

### Control rules

- A drive can start only from the stopped state.
- Repeated startup commands are rejected.
- A running drive can be stopped through a valid stop command.
- An active fault forces the drive into the faulted state.
- Startup is rejected while the drive is faulted.
- Reset requires valid telemetry and cleared fault conditions.
- A successful reset returns the drive to the stopped state.
- Restart requires a separate explicit command.

These rules prevent automatic restart immediately after a fault clears.

---

## Fault detection and diagnostics

DriveGuard evaluates incoming telemetry against predefined protection
thresholds during every runtime cycle.

### Protection thresholds

| Fault | Trigger condition | Response |
|---|---|---|
| Overcurrent | Current ≥ 50 A | Transition to `Faulted` |
| Overtemperature | Temperature ≥ 75 °C | Transition to `Faulted` |

Threshold values are defined in
[FaultDetector.h](include/FaultDetector.h).

Both conditions are evaluated independently, allowing multiple
simultaneous faults to be detected.

### Fault management

The fault manager maintains two separate collections:

- **Active faults** — conditions currently affecting the drive.
- **Fault history** — previously detected fault events.

Each newly detected fault records a telemetry snapshot containing:

- Fault code.
- Simulation tick.
- Motor temperature.
- Motor current.
- Motor speed.

Persistent faults are recorded once when they become active.
A fault that clears and subsequently reappears generates a new event.

### Example overcurrent event

| Parameter | Value |
|---|---:|
| Simulation tick | 3 |
| Temperature | 45 °C |
| Motor current | 60 A |
| Current threshold | 50 A |
| Motor speed | 1500 RPM |
| Detected fault | Overcurrent |
| Resulting state | Faulted |

The diagnostic history preserves the operating conditions that triggered
the protection logic, allowing the event to be investigated after
execution.

---

## Scenario-based simulation

DriveGuard supports reproducible testing through CSV-based telemetry
scenarios.

Each row represents one simulation step.

### Available scenarios

| Test ID | Scenario | Expected behaviour |
|---|---|---|
| DG_001 | [Normal operation](scenarios/normal.csv) | Drive remains running |
| DG_002 | [Overcurrent](scenarios/overcurrent.csv) | Fault detected at tick 3 |
| DG_003 | [Overtemperature](scenarios/overtemperature.csv) | Fault detected at tick 4 |

### CSV format

```csv
temperatureC,currentA,speedRpm
35.0,20.0,1500
40.0,20.0,1500
45.0,60.0,1500
40.0,0.0,1200
35.0,0.0,900
```

### Overcurrent scenario breakdown

| Tick | Temperature | Current | Speed | Drive state |
|---:|---:|---:|---:|---|
| 1 | 35 °C | 20 A | 1500 RPM | Running |
| 2 | 40 °C | 20 A | 1500 RPM | Running |
| 3 | 45 °C | 60 A | 1500 RPM | Faulted |
| 4 | 40 °C | 0 A | 1200 RPM | Faulted |
| 5 | 35 °C | 0 A | 900 RPM | Faulted |

At tick 3, the measured current exceeds the configured protection
threshold.

The runtime records the fault and transitions the drive into the
faulted state.

Although the current returns below the threshold at tick 4, the drive
remains faulted until an explicit reset is performed.

This scenario verifies both fault detection and latched fault behaviour.

### Custom scenarios

Additional operating conditions can be evaluated by creating CSV files
using the same column structure.

The scenario loader is responsible for parsing and validating the input
before execution.

New scenarios can be introduced without modifying the C++ control logic.

---

## Multithreaded telemetry

DriveGuard includes a producer-consumer architecture that separates
simulation execution from telemetry consumption.

```mermaid
flowchart LR
    A[Producer Thread] --> B[Telemetry Queue]
    B --> C[Consumer Thread]
    C --> D[Monitoring and Logging]
```

### Producer thread

- Executes the drive runtime.
- Acquires telemetry samples.
- Pushes measurements into the shared queue.
- Closes the queue when execution finishes.

### Consumer thread

- Waits for available measurements.
- Retrieves samples in FIFO order.
- Processes telemetry independently.
- Drains remaining samples before termination.

### Synchronization mechanisms

| C++ mechanism | Purpose |
|---|---|
| `std::thread` | Concurrent execution |
| `std::mutex` | Protection of shared data |
| `std::lock_guard` | Scoped synchronization |
| `std::unique_lock` | Lock management during blocking waits |
| `std::condition_variable` | Event-driven thread synchronization |
| `std::queue` | FIFO telemetry storage |

The queue uses condition variables to avoid continuous polling.

Its shutdown mechanism rejects new measurements after closure while
allowing pending measurements to be consumed.

Both worker threads are joined before application termination.

Implementation:

- [TelemetryQueue.cpp](src/TelemetryQueue.cpp)
- [threaded_main.cpp](threaded_main.cpp)
- [TelemetryQueueTests.cpp](tests/TelemetryQueueTests.cpp)

---

## Performance analysis

Execution-time monitoring provides insight into the computational
behaviour of the drive runtime.

DriveGuard measures individual runtime cycles using
`std::chrono::steady_clock`.

### Benchmark configuration

| Parameter | Configuration |
|---|---:|
| Build configuration | Release |
| Runtime instances measured | 500 |
| Steps per instance | 20 |
| Total measured cycles | 10,000 |
| Execution budget | 10 µs |
| Measurement unit | Microseconds |

### Recorded metrics

- Total number of measured cycles.
- Minimum execution duration.
- Maximum execution duration.
- Average execution duration.
- Configured execution budget.
- Number of budget overruns.

### Running the benchmark

```bash
cmake -S . -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
```

Windows:

```powershell
.\build-release\driveguard_benchmark.exe
```

Linux:

```bash
./build-release/driveguard_benchmark
```

Performance measurements can be used to investigate the impact of
software changes and identify unexpected increases in execution time.

The execution budget is an experimental reference for comparative
analysis. Desktop measurements depend on the processor, compiler,
operating system and system workload.

They do not establish hard real-time guarantees or worst-case execution
time bounds.

Implementation:

- [PerformanceMonitor.cpp](src/PerformanceMonitor.cpp)
- [benchmark_main.cpp](benchmark_main.cpp)
- [PerformanceTests.cpp](tests/PerformanceTests.cpp)

---

## Automated testing

DriveGuard uses GoogleTest and CTest to verify control behaviour,
fault handling, concurrent data exchange and performance monitoring.

The core test suite contains 23 automated test cases.

### Test coverage

| Test suite | Tests | Verification scope |
|---|---:|---|
| Drive controller | 7 | State transitions and command validation |
| Scenario regression | 3 | End-to-end drive behaviour |
| Telemetry queue | 6 | Synchronization and queue lifecycle |
| Performance monitor | 7 | Timing statistics and budget handling |
| **Total** | **23** | |

### Drive controller tests

- Initial stopped state.
- Valid startup.
- Rejection of repeated startup.
- Normal shutdown.
- Fault reporting.
- Startup rejection while faulted.
- Reset to the stopped state.

### Regression tests

Regression tests execute complete telemetry scenarios through the drive
runtime and verify their resulting behaviour.

| Test ID | Expected fault events | Expected final state |
|---|---:|---|
| DG_001 | 0 | Running |
| DG_002 | 1 | Faulted |
| DG_003 | 1 | Faulted |

Fault scenarios additionally verify the exact detection tick and fault
type.

### Concurrency tests

- Basic producer-consumer operation.
- FIFO ordering.
- Rejection of writes after closure.
- Closed and empty queue behaviour.
- Processing of pending measurements during shutdown.
- Concurrent data transfer.

### Performance monitor tests

- Initial statistics.
- Minimum, maximum and average calculations.
- Execution budget overrun detection.
- Reset behaviour.
- Exact budget boundary.
- Invalid budget rejection.
- Invalid duration rejection.

### Running all tests

```bash
ctest --test-dir build --output-on-failure
```

### Running a specific regression test

```bash
ctest --test-dir build -R DG_002 --output-on-failure
```

### Test implementation

- [DriveControllerTests.cpp](tests/DriveControllerTests.cpp)
- [RegressionTests.cpp](tests/RegressionTests.cpp)
- [TelemetryQueueTests.cpp](tests/TelemetryQueueTests.cpp)
- [PerformanceTests.cpp](tests/PerformanceTests.cpp)

---

## Python validation framework

A Python automation layer coordinates the complete software validation
workflow.

It executes the native C++ applications, collects process results and
generates a machine-readable validation report.

```mermaid
flowchart TD
    A[Start Validation] --> B[Build C++ Project]
    B --> C[Execute GoogleTest and CTest]
    C --> D[Run CSV Scenarios]
    D --> E[Build Release Configuration]
    E --> F[Execute Performance Benchmark]
    F --> G[Generate JSON Report]
    G --> H[Regression Analysis]
    H --> I[Validation Summary]
```

### Automated workflow

1. Build the C++ project.
2. Execute the automated test suite.
3. Discover CSV scenarios.
4. Execute each scenario independently.
5. Build the Release configuration.
6. Run the performance benchmark.
7. Collect execution results and diagnostics.
8. Generate a timestamped JSON report.
9. Return a process exit code for CI integration.

The automation captures standard output, standard error, return codes
and command timeouts.

### Running validation

After configuring the standard and Release build directories:

```bash
python tools/validate.py
```

### Generated report

```text
reports/validation_report.json
```

The report contains:

| Field | Description |
|---|---|
| `timestamp` | UTC validation timestamp |
| `build` | Compilation results and diagnostics |
| `tests` | Automated test execution results |
| `scenarios` | Individual scenario execution results |
| `benchmark` | Performance benchmark output |
| `success` | Overall validation status |

The JSON format supports automated processing, historical analysis,
dashboard integration and CI artifact storage.

Implementation:

- [validate.py](tools/validate.py)

---

## Regression analysis

DriveGuard supports comparison between a reference validation run and
subsequent executions.

The objective is to identify functional changes and performance
degradation introduced by software modifications.

### Functional regression analysis

The comparison evaluates:

- Automated test results.
- Scenario execution status.
- Expected fault responses.
- Changes in diagnostic behaviour.
- Missing or newly introduced scenarios.

### Performance regression analysis

Performance comparison evaluates:

- Average execution duration.
- Maximum observed execution duration.
- Execution budget overruns.
- Relative changes against the reference run.

### Creating a reference baseline

```bash
python tools/compare.py --save-baseline
```

### Comparing a new execution

```bash
python tools/validate.py
python tools/compare.py
```

### Generated comparison report

```text
reports/comparison.json
```

Performance comparisons are most meaningful when executed with
equivalent hardware, compiler settings and system conditions.

Functional failures and performance variations are reported separately
to help distinguish behavioural regressions from timing variability.

---

## Engineering dashboard

The engineering dashboard provides an interactive interface for
monitoring drive behaviour, investigating faults and reviewing
validation results.

It connects runtime telemetry, diagnostic information and automated
validation reports in a single environment.

### Live telemetry

The monitoring view displays:

- Motor speed in RPM.
- Motor current in amperes.
- Motor temperature in degrees Celsius.
- Current drive state.
- Simulation tick.
- Active fault conditions.
- Telemetry source status.

Time-series charts allow operating conditions to be examined throughout
a simulation.

### Drive control

The control panel provides access to:

- Start.
- Stop.
- Fault reset.
- Scenario selection.
- Simulation execution.
- Playback controls.

Control commands follow the same state-transition rules as the C++
runtime.

### Fault injection

The simulation environment allows abnormal operating conditions to be
introduced in a controlled manner.

Supported experiments include:

- Overcurrent conditions.
- Overtemperature conditions.
- Simultaneous protection violations.
- Persistent fault conditions.
- Recovery after fault clearance.

These experiments make it possible to observe the relationship between
telemetry changes, protection thresholds and drive responses.

### Event history and diagnostics

The diagnostic view records fault events together with their associated
operating conditions.

Selecting an event allows the corresponding telemetry sample to be
inspected.

Available information includes:

| Diagnostic field | Description |
|---|---|
| Tick | Position in the simulation |
| Fault code | Detected protection condition |
| Current | Current at the time of detection |
| Temperature | Temperature at the time of detection |
| Speed | Motor speed at the time of detection |
| Drive state | Associated controller state |

### Scenario replay

Recorded scenarios can be replayed to investigate the sequence leading
to a fault.

The replay interface supports:

- CSV scenario import.
- Recorded telemetry inspection.
- Playback and pause.
- Step-by-step navigation.
- Timeline navigation.
- Fault event highlighting.
- Comparison of measurements against protection thresholds.

### Validation dashboard

The validation view summarizes:

- Build status.
- Automated test results.
- Scenario execution results.
- Benchmark statistics.
- Execution budget overruns.
- Regression comparison results.
- Validation history.

This provides a visual representation of the software validation
process and its evolution across different executions.

---

## Embedded integration

DriveGuard separates platform-independent drive logic from hardware-
specific communication and measurement acquisition.

The architecture supports deployment of shared C++ control components
to an ESP32-based experimental target.

```mermaid
flowchart TD
    A[Shared C++ Control Core] --> B[Desktop Target]
    A --> C[ESP32 Target]

    B --> D[Motor Simulation]
    B --> E[CSV Replay]

    C --> F[Hardware Abstraction Layer]
    F --> G[Embedded Telemetry]

    D --> H[Engineering Dashboard]
    E --> H
    G --> H
```

### Shared software components

- Drive state machine.
- Fault detection logic.
- Fault management.
- Telemetry data structures.
- Diagnostic event handling.

### Platform-specific responsibilities

| Desktop environment | Embedded environment |
|---|---|
| CSV scenario loading | Measurement acquisition |
| Software motor simulation | Hardware interface |
| Automated testing | Periodic execution |
| Performance benchmarking | Embedded timing measurements |
| Local validation reports | Telemetry communication |

The embedded target provides an environment for studying portability,
resource constraints and the behaviour of control software outside
desktop simulation.

Hardware experiments use simulated or low-voltage test inputs.

---

## Continuous integration and delivery

DriveGuard uses GitHub Actions to automate software verification and
produce validation artifacts.

The continuous integration workflow executes on repository changes and
pull requests.

```mermaid
flowchart TD
    A[Push or Pull Request] --> B[Configure Build Environment]
    B --> C[Compile C++ Targets]
    C --> D[Run Automated Tests]
    D --> E[Execute Validation Scenarios]
    E --> F[Run Release Benchmark]
    F --> G[Generate Validation Reports]
    G --> H[Publish Artifacts]
```

### Continuous integration

The pipeline performs:

- Dependency installation.
- CMake configuration.
- Debug and Release compilation.
- GoogleTest and CTest execution.
- CSV scenario validation.
- Performance benchmark execution.
- JSON report generation.
- Validation artifact collection.

### Continuous delivery

Validated builds can be packaged together with their associated
validation evidence.

Release artifacts include:

- Compiled simulation executable.
- Multithreaded telemetry executable.
- Performance benchmark executable.
- Reference CSV scenarios.
- Automated test results.
- JSON validation reports.

Delivery is limited to software artifacts. Deployment to physical
industrial equipment is outside the automated workflow.

---

## Getting started

### Requirements

| Dependency | Requirement |
|---|---|
| C++ compiler | C++17 compatible |
| CMake | 3.20 or newer |
| Ninja | Build generator |
| GoogleTest | Automated testing |
| Python | Python 3 |
| Git | Repository management |

GoogleTest must be discoverable by CMake.

### 1. Clone the repository

```bash
git clone https://github.com/Anisbk00/DriveGuard.git
cd DriveGuard
```

### 2. Configure the development build

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
```

### 3. Compile

```bash
cmake --build build
```

### 4. Configure and compile the Release build

```bash
cmake -S . -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
```

### 5. Run the simulation

Windows:

```powershell
.\build\driveguard.exe scenarios/normal.csv
.\build\driveguard.exe scenarios/overcurrent.csv
.\build\driveguard.exe scenarios/overtemperature.csv
```

Linux:

```bash
./build/driveguard scenarios/normal.csv
./build/driveguard scenarios/overcurrent.csv
./build/driveguard scenarios/overtemperature.csv
```

### 6. Run multithreaded telemetry processing

Windows:

```powershell
.\build\driveguard_threaded.exe scenarios/overcurrent.csv
```

Linux:

```bash
./build/driveguard_threaded scenarios/overcurrent.csv
```

### 7. Execute automated tests

```bash
ctest --test-dir build --output-on-failure
```

### 8. Run the complete validation workflow

```bash
python tools/validate.py
```

### 9. Execute regression analysis

```bash
python tools/compare.py --save-baseline
```

After introducing software changes:

```bash
python tools/validate.py
python tools/compare.py
```

---

## Engineering decisions

### Why C++17?

The control core uses C++17 to provide explicit resource management,
strong typing, efficient execution and support for portable software
architecture.

The implementation applies:

- Object-oriented design.
- Interfaces and runtime polymorphism.
- Dependency injection.
- RAII.
- Smart pointers and explicit ownership.
- Move semantics.
- Standard Template Library containers.
- Exception handling.
- Multithreading and synchronization.
- High-resolution duration measurement.

### Why separate telemetry acquisition from control logic?

The drive runtime depends on a telemetry interface.

Different implementations can provide simulated, recorded or embedded
measurements without requiring changes to the drive controller.

This improves testability and allows identical protection logic to be
evaluated under multiple operating conditions.

### Why separate fault detection from fault management?

Fault detection determines which operating conditions violate protection
thresholds.

Fault management handles active conditions, event history and reset
eligibility.

Separating these responsibilities allows detection rules to evolve
independently of diagnostic storage and recovery behaviour.

### Why use a producer-consumer architecture?

Telemetry processing and output operations can introduce additional
execution latency.

A synchronized queue allows telemetry consumption to execute
independently of the simulation producer.

This also makes concurrency behaviour independently testable.

### Why combine C++ and Python?

C++ implements the drive runtime, control logic and performance-sensitive
components.

Python coordinates builds, test execution, report generation and
regression analysis.

This separation allows automation and reporting capabilities to evolve
without increasing the complexity of the control core.

### Why use scenario-based regression testing?

Recorded scenarios provide repeatable inputs and explicit expected
outcomes.

When a software change modifies the detection tick, fault type or final
drive state, regression tests can identify the behavioural difference.

This supports reproducible debugging and traceable software validation.

---

## Technologies

| Category | Technologies and concepts |
|---|---|
| Core development | C++17, STL, OOP, RAII |
| Memory management | Smart pointers, ownership, move semantics |
| Concurrency | Threads, mutexes, condition variables |
| Build system | CMake, Ninja |
| Testing | GoogleTest, CTest |
| Automation | Python, subprocess, pathlib |
| Data exchange | CSV, JSON |
| Performance | std::chrono, execution-time profiling |
| Embedded systems | ESP32, hardware abstraction |
| Visualization | Interactive telemetry and diagnostic dashboard |
| CI/CD | GitHub Actions |
| Version control | Git, GitHub |

---

## Verification and validation traceability

DriveGuard associates functional requirements with automated
verification activities.

| Requirement ID | Requirement | Verification method |
|---|---|---|
| REQ-001 | Drive initializes in the stopped state | Controller unit test |
| REQ-002 | Repeated startup commands are rejected | Controller unit test |
| REQ-003 | Normal operation produces no faults | DG_001 |
| REQ-004 | Overcurrent triggers a drive fault | DG_002 |
| REQ-005 | Overtemperature triggers a drive fault | DG_003 |
| REQ-006 | Startup is rejected while faulted | Controller unit test |
| REQ-007 | Reset returns the drive to stopped | Controller unit test |
| REQ-008 | Telemetry preserves FIFO ordering | Queue unit test |
| REQ-009 | Closed queues reject new measurements | Queue unit test |
| REQ-010 | Pending telemetry is drained during shutdown | Queue unit test |
| REQ-011 | Execution budget overruns are detected | Performance unit test |
| REQ-012 | Invalid execution durations are rejected | Performance unit test |

This traceability provides a direct relationship between expected
software behaviour and its verification.

---

## Project scope

DriveGuard is an independent engineering project developed to explore
embedded software architecture, industrial drive behaviour, fault
diagnostics and automated software verification.

The motor model is intentionally simplified to support reproducible
software testing and fault-handling experiments.

The project does not implement a complete electromagnetic motor model,
production inverter control, field-oriented control or certified
functional safety mechanisms.

Protection thresholds are experimental values selected for simulation.

DriveGuard is intended for educational, development and software
validation purposes. It must not be used to control or protect real
industrial machinery.

---

## Related projects

- [Industrial Railway PLC Integration](https://github.com/Anisbk00/Industrial-Railway-PLC-Integration)
  — Industrial PLC communication, Modbus TCP, Arduino C++ firmware,
  locomotive control and emergency-stop handling.

- [ESP32 Industrial Energy Monitoring](https://github.com/Anisbk00/ESP32-Industrial-Energy-Monitoring)
  — Embedded energy monitoring, MQTT communication, telemetry buffering
  and network recovery.

- [FPGA 2D Radar System](https://github.com/Anisbk00/FPGA-2D-Radar-System)
  — FPGA-based digital system development and hardware integration.

---

## Author

**Anis BEN KHALIFA**

Embedded Systems & Autonomous Systems Engineering Student

Interests in industrial automation, embedded C++, real-time systems,
motor drive software and software verification and validation.

[GitHub](https://github.com/Anisbk00) ·
[LinkedIn](https://www.linkedin.com/in/anisbenkhalifa/)
