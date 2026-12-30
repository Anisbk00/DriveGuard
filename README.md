# DriveGuard

### Embedded Motor Drive Simulation & Automated Validation Framework

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus)
![Python](https://img.shields.io/badge/Python-3-3776AB?logo=python&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.20+-064F8C?logo=cmake)
![Testing](https://img.shields.io/badge/Testing-GoogleTest-4285F4)
![CI/CD](https://img.shields.io/badge/CI%2FCD-GitHub%20Actions-2088FF?logo=githubactions&logoColor=white)
![ESP32](https://img.shields.io/badge/Embedded-ESP32-E7352C?logo=espressif)

**Independently designed and developed by [Anis BEN KHALIFA](https://github.com/Anisbk00).**

I developed DriveGuard from the ground up to explore industrial motor
drive software, embedded C++ development and automated software
verification.

My objective was to create a reproducible engineering environment
where I could simulate motor behaviour, introduce electrical and
thermal faults, investigate drive responses and measure the impact
of software changes on performance and reliability.

I designed and implemented the C++17 control core, multithreaded
telemetry architecture, fault management system, Python validation
framework and interactive engineering dashboard.

The project follows a Software-in-the-Loop (SIL) approach, complemented
by embedded target integration.

---

## Engineering contributions

| Area | What I developed |
|---|---|
| C++17 architecture | Modular control core, interfaces and dependency injection |
| Drive control | Finite-state machine, startup, shutdown and fault recovery |
| Fault management | Protection thresholds, active faults and diagnostic history |
| Multithreading | Thread-safe producer-consumer telemetry processing |
| Simulation | Motor telemetry generation and CSV scenario replay |
| Performance | Execution-time profiling and budget overrun detection |
| Automated testing | 23 unit, regression, concurrency and performance tests |
| Python automation | Build orchestration, validation reports and regression analysis |
| Dashboard | Interactive monitoring, fault investigation and scenario replay |
| Embedded integration | Portable control logic and ESP32 telemetry |
| CI/CD | Automated builds, testing and validation artifacts |

---

## System architecture

I separated the control logic from telemetry acquisition, diagnostics
and visualization to make the software easier to test, maintain and
extend across different execution environments.

```mermaid
flowchart TD
    A[Motor Simulator] --> D[Telemetry Interface]
    B[CSV Scenario Replay] --> D
    C[ESP32 Target] --> D

    D --> E[C++ Drive Runtime]

    E --> F[Drive Controller]
    E --> G[Fault Detection]
    G --> H[Fault Management]
    H --> F

    E --> I[Telemetry Queue]
    E --> J[Performance Monitor]

    I --> K[Engineering Dashboard]
    H --> K
    J --> K

    E --> L[GoogleTest and CTest]
    L --> M[Python Validation]
    M --> N[Reports and CI/CD]
```

### Core C++ components

| Component | Responsibility |
|---|---|
| [DriveController](src/DriveController.cpp) | Drive state transitions |
| [DriveRuntime](src/DriveRuntime.cpp) | Runtime coordination |
| [MotorSimulator](src/MotorSimulator.cpp) | Simulated motor measurements |
| [FaultDetector](src/FaultDetector.cpp) | Protection threshold evaluation |
| [FaultManager](src/FaultManager.cpp) | Fault tracking and diagnostic history |
| [ScenarioLoader](src/ScenarioLoader.cpp) | CSV parsing and validation |
| [ScenarioSource](src/ScenarioSource.cpp) | Reproducible telemetry replay |
| [TelemetryQueue](src/TelemetryQueue.cpp) | Thread-safe data exchange |
| [PerformanceMonitor](src/PerformanceMonitor.cpp) | Execution-time analysis |

---

## Drive control and fault management

I implemented a finite-state machine to manage drive operation,
invalid commands and fault recovery.

```mermaid
stateDiagram-v2
    [*] --> Stopped
    Stopped --> Running : Start
    Running --> Stopped : Stop
    Running --> Faulted : Fault detected
    Stopped --> Faulted : Fault reported
    Faulted --> Stopped : Valid reset
```

### Protection logic

| Condition | Threshold | Response |
|---|---:|---|
| Overcurrent | ≥ 50 A | Faulted |
| Overtemperature | ≥ 75 °C | Faulted |

Each newly detected fault records its associated simulation tick,
current, temperature and motor speed.

The drive remains faulted after the abnormal condition disappears.
Recovery requires an explicit reset followed by a separate startup
command.

### Example — Overcurrent scenario

| Tick | Temperature | Current | Speed | State |
|---:|---:|---:|---:|---|
| 1 | 35 °C | 20 A | 1500 RPM | Running |
| 2 | 40 °C | 20 A | 1500 RPM | Running |
| 3 | 45 °C | **60 A** | 1500 RPM | **Faulted** |
| 4 | 40 °C | 0 A | 1200 RPM | Faulted |
| 5 | 35 °C | 0 A | 900 RPM | Faulted |

At tick 3, the current exceeds the configured threshold. The runtime
records the event and transitions the drive into the faulted state.

This behaviour is verified through an automated regression test.

---

## Modern C++ and multithreading

I implemented the runtime using modern C++17 principles, with particular
attention to resource ownership, modularity and thread synchronization.

- Object-oriented design and runtime polymorphism.
- RAII and smart pointers for resource management.
- Move semantics and explicit ownership transfer.
- Dependency injection through interchangeable telemetry sources.
- STL containers and algorithms.
- Exception handling and input validation.

### Concurrent telemetry processing

```mermaid
flowchart LR
    A[Producer Thread] --> B[Thread-Safe Queue]
    B --> C[Consumer Thread]
    C --> D[Monitoring]
```

The producer executes the drive runtime while the consumer processes
telemetry independently.

I implemented synchronization using `std::mutex`, `std::unique_lock`,
`std::lock_guard` and `std::condition_variable`.

The queue preserves FIFO ordering, avoids busy waiting and supports
controlled shutdown without discarding pending measurements.

[View implementation](src/TelemetryQueue.cpp) ·
[View concurrency tests](tests/TelemetryQueueTests.cpp)

---

## Performance analysis

I developed a benchmarking module using `std::chrono::steady_clock`
to investigate execution-time characteristics and identify
performance regressions.

| Benchmark parameter | Value |
|---|---:|
| Measured execution cycles | 10,000 |
| Runtime instances | 500 |
| Steps per instance | 20 |
| Execution budget | 10 µs |
| Build configuration | Release |

The benchmark records minimum, maximum and average execution durations,
together with the number of execution budget overruns.

These measurements support comparative performance analysis.
Desktop execution results do not establish hard real-time guarantees.

[Benchmark implementation](benchmark_main.cpp)

---

## Automated verification and validation

I developed 23 automated test cases using GoogleTest and CTest to
verify drive behaviour, fault detection, concurrency and performance
monitoring.

| Test suite | Tests |
|---|---:|
| [Drive controller](tests/DriveControllerTests.cpp) | 7 |
| [Scenario regression](tests/RegressionTests.cpp) | 3 |
| [Telemetry queue](tests/TelemetryQueueTests.cpp) | 6 |
| [Performance monitor](tests/PerformanceTests.cpp) | 7 |
| **Total** | **23** |

### Reproducible regression scenarios

| Test ID | Scenario | Expected result |
|---|---|---|
| DG_001 | [Normal operation](scenarios/normal.csv) | Running, no faults |
| DG_002 | [Overcurrent](scenarios/overcurrent.csv) | Fault at tick 3 |
| DG_003 | [Overtemperature](scenarios/overtemperature.csv) | Fault at tick 4 |

Each regression test verifies the expected drive state and fault
history. Fault scenarios additionally verify the exact detection
tick and fault type.

New scenarios can be introduced through CSV files without modifying
the C++ control logic.

---

## Python automation and CI/CD

I developed a Python validation framework to automate the complete
build and verification workflow.

```mermaid
flowchart TD
    A[CMake Build] --> B[Automated Tests]
    B --> C[Scenario Execution]
    C --> D[Performance Benchmark]
    D --> E[JSON Validation Report]
    E --> F[Regression Comparison]
    F --> G[CI Artifacts]
```

The framework provides:

- Automated C++ compilation and test execution.
- CSV scenario discovery and execution.
- Process timeout management and error collection.
- Performance benchmark execution.
- Timestamped JSON validation reports.
- Functional and performance baseline comparison.

GitHub Actions automates the validation workflow on pushes and pull
requests, preserving test results and validation reports as artifacts.

[Python validation implementation](tools/validate.py)

---

## Engineering dashboard

I developed an interactive dashboard to visualize drive behaviour
and investigate fault conditions throughout a simulation.

### Monitoring and diagnostics

- Motor current, temperature and speed charts.
- Drive state and active fault indicators.
- Protection threshold visualization.
- Fault history and telemetry snapshots.
- Embedded device connection status.

### Simulation and validation

- Interactive drive controls.
- Controlled fault injection.
- CSV scenario import and playback.
- Step-by-step timeline navigation.
- Automated test results.
- Performance statistics and regression comparison.

The dashboard allows individual fault events to be traced back to
the measurements that triggered them.

---

## Embedded integration

I designed the C++ control core to support reuse across desktop
simulation and ESP32-based embedded environments.

The hardware abstraction layer separates platform-specific measurement
acquisition and communication from the drive control algorithms.

This architecture allows me to investigate software portability,
execution timing and embedded resource constraints while preserving
the same fault-handling logic.

---

## Getting started

### Requirements

- C++17-compatible compiler
- CMake 3.20+
- Ninja
- GoogleTest
- Python 3

### Clone and build

```bash
git clone https://github.com/Anisbk00/DriveGuard.git
cd DriveGuard

cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build

cmake -S . -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
```

### Run simulation scenarios

```powershell
.\build\driveguard.exe scenarios/normal.csv
.\build\driveguard.exe scenarios/overcurrent.csv
.\build\driveguard.exe scenarios/overtemperature.csv
```

### Run multithreaded simulation

```powershell
.\build\driveguard_threaded.exe scenarios/overcurrent.csv
```

### Run automated tests

```bash
ctest --test-dir build --output-on-failure
```

### Run performance benchmark

```powershell
.\build-release\driveguard_benchmark.exe
```

### Execute automated validation

```bash
python tools/validate.py
```

### Compare against a reference baseline

```bash
python tools/compare.py --save-baseline
python tools/compare.py
```

---

## Technologies

**Languages:** C++17, Python

**Software engineering:** OOP, RAII, STL, smart pointers, dependency
injection, multithreading, finite-state machines

**Testing and automation:** GoogleTest, CTest, regression testing,
performance profiling, JSON reporting

**Development tools:** CMake, Ninja, Git, GitHub Actions, VS Code

**Embedded systems:** ESP32, hardware abstraction, telemetry acquisition

---

## Project scope

DriveGuard is an independent engineering project focused on industrial
drive software architecture, diagnostics and automated validation.

The motor model is intentionally simplified for software testing.
Protection thresholds are experimental simulation values.

The project is intended for educational and R&D experimentation.
It is not certified for controlling or protecting industrial equipment.

---

## Related projects

- [Industrial Railway PLC Integration](https://github.com/Anisbk00/Industrial-Railway-PLC-Integration)
  — Arduino C++ firmware, industrial PLC communication, Modbus TCP
  and locomotive control.

- [ESP32 Industrial Energy Monitoring](https://github.com/Anisbk00/ESP32-Industrial-Energy-Monitoring)
  — Embedded C++ firmware, MQTT communication, energy monitoring
  and network recovery.

---

## Author

**Anis BEN KHALIFA**

Embedded Systems & Autonomous Systems Engineering Student

[GitHub](https://github.com/Anisbk00) ·
[LinkedIn](https://www.linkedin.com/in/anisbenkhalifa/)
