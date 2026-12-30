# DriveGuard

### Embedded Motor Drive Simulation & Automated Validation Framework

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus)
![Python](https://img.shields.io/badge/Python-3-3776AB?logo=python&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.20+-064F8C?logo=cmake)
![Testing](https://img.shields.io/badge/Testing-GoogleTest-4285F4)
![CI/CD](https://img.shields.io/badge/CI%2FCD-GitHub%20Actions-2088FF?logo=githubactions&logoColor=white)
![ESP32](https://img.shields.io/badge/Embedded-ESP32-E7352C?logo=espressif)

**developed by [Anis BEN KHALIFA](https://github.com/Anisbk00).**

I developed DriveGuard to explore industrial motor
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

## How it works

The application simulates a motor drive operating under different
conditions. At each simulation step, the runtime reads the motor
current, temperature and speed, checks for faults and updates the
drive state accordingly.

The drive can be in one of three states:

```mermaid
stateDiagram-v2
    [*] --> Stopped
    Stopped --> Running : Start
    Running --> Stopped : Stop
    Running --> Faulted : Fault detected
    Faulted --> Stopped : Reset
```

For example, consider the following measurements from the
[overcurrent scenario](scenarios/overcurrent.csv).

| Tick | Temperature | Current | Speed | State |
|---:|---:|---:|---:|---|
| 1 | 35 °C | 20 A | 1500 RPM | Running |
| 2 | 40 °C | 20 A | 1500 RPM | Running |
| 3 | 45 °C | 60 A | 1500 RPM | Faulted |
| 4 | 40 °C | 0 A | 1200 RPM | Faulted |
| 5 | 35 °C | 0 A | 900 RPM | Faulted |

At tick 3, the current exceeds the configured 50 A threshold.
The drive enters the faulted state and records the measurements
associated with the event.

Even when the current returns to zero, the drive remains faulted.
I wanted recovery to require an explicit reset and a separate
startup command, so clearing a fault cannot automatically restart
the drive.

The same mechanism handles overtemperature conditions, with a
threshold of 75 °C.

## Software architecture

One of my main design decisions was to keep the drive logic
independent of where its measurements come from.

The runtime accepts a telemetry source through a common interface,
which allows me to switch between simulated measurements and
recorded CSV scenarios without changing the controller.

```mermaid
flowchart TD
    A[Motor Simulator] --> C[Telemetry Interface]
    B[CSV Scenario] --> C
    C --> D[Drive Runtime]
    D --> E[Drive Controller]
    D --> F[Fault Detector]
    F --> G[Fault Manager]
    G --> E
    D --> H[Telemetry Queue]
    D --> I[Performance Monitor]
```

The main components are:

- [DriveRuntime](src/DriveRuntime.cpp) — coordinates each execution cycle.
- [DriveController](src/DriveController.cpp) — manages drive states and commands.
- [FaultDetector](src/FaultDetector.cpp) — evaluates protection thresholds.
- [FaultManager](src/FaultManager.cpp) — tracks active faults and event history.
- [MotorSimulator](src/MotorSimulator.cpp) — generates simulated measurements.
- [ScenarioLoader](src/ScenarioLoader.cpp) — reads and validates CSV files.

The implementation uses smart pointers, move semantics, runtime
polymorphism and RAII to manage ownership and component lifetimes.

## Multithreaded telemetry

As the project grew, I wanted to separate simulation execution
from telemetry processing and console output.

I implemented a producer-consumer model using two threads and a
shared thread-safe queue.

The producer executes the simulation and publishes measurements.
The consumer waits for available data and processes it independently.

The queue uses `std::mutex`, `std::unique_lock` and
`std::condition_variable` to synchronize access without busy waiting.

I also added a shutdown mechanism that allows the consumer to
finish processing pending measurements before both threads exit.

[TelemetryQueue.cpp](src/TelemetryQueue.cpp) ·
[threaded_main.cpp](threaded_main.cpp)

## Testing and validation

I wanted to be able to change the implementation without having to
manually check every scenario afterwards.

The project includes 23 automated tests using GoogleTest and CTest.

| Test suite | Tests |
|---|---:|
| Drive controller | 7 |
| Scenario regression | 3 |
| Telemetry queue | 6 |
| Performance monitor | 7 |

The regression tests replay complete scenarios and check the
resulting drive state, fault type and exact detection tick.

| Scenario | Expected behaviour |
|---|---|
| [DG_001 — Normal operation](scenarios/normal.csv) | No faults |
| [DG_002 — Overcurrent](scenarios/overcurrent.csv) | Fault at tick 3 |
| [DG_003 — Overtemperature](scenarios/overtemperature.csv) | Fault at tick 4 |

For the concurrency tests, I also verify FIFO ordering, concurrent
data transfer and queue behaviour during shutdown.

[Browse the test suite](tests)

## Performance measurement

Since I am particularly interested in embedded and real-time
systems, I added a benchmark to measure how long each runtime
cycle takes to execute.

The benchmark runs 10,000 cycles in a Release build using
`std::chrono::steady_clock`.

It records:

- Minimum, maximum and average execution time.
- Number of measured cycles.
- Number of executions exceeding a configurable time budget.

I currently use a 10 µs budget as an experimental reference for
comparing implementations.

These measurements depend on the host machine and operating system.
They are intended for performance analysis and do not establish
hard real-time guarantees.

[Benchmark source code](benchmark_main.cpp)

## Python automation

I wrote a Python script to automate the repetitive parts of the
validation process.

A single command builds the application, runs the test suite,
executes the available CSV scenarios and launches the performance
benchmark.

```bash
python tools/validate.py
```

The results are collected in `reports/validation_report.json`,
including execution output, errors, return codes and a UTC timestamp.

This makes it easier to investigate failures and compare results
after modifying the C++ implementation.

[Validation script](tools/validate.py)

## Engineering dashboard and CI/CD

The next stage of the project focuses on making validation results
easier to investigate and reproduce.

The dashboard is designed around the same telemetry and fault
information produced by the C++ runtime, with interactive charts,
scenario playback, fault history and performance statistics.

I am also extending the Python tooling with baseline comparisons
and a GitHub Actions workflow to automate validation whenever
changes are pushed to the repository.

Another objective is to reuse the control logic on an ESP32 target
and investigate how its execution behaviour differs from the
desktop environment.

## Build and run

The project uses C++17, CMake 3.20+, Ninja, GoogleTest and Python 3.

```bash
git clone https://github.com/Anisbk00/DriveGuard.git
cd DriveGuard

cmake -S . -B build -G Ninja
cmake --build build
```

Configure the Release build for benchmarking:

```bash
cmake -S . -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
```

Run the scenarios on Windows:

```powershell
.\build\driveguard.exe scenarios/normal.csv
.\build\driveguard.exe scenarios/overcurrent.csv
.\build\driveguard.exe scenarios/overtemperature.csv
```

Run the multithreaded application:

```powershell
.\build\driveguard_threaded.exe scenarios/overcurrent.csv
```

Run the automated tests:

```bash
ctest --test-dir build --output-on-failure
```

Run the benchmark:

```powershell
.\build-release\driveguard_benchmark.exe
```

## About the project

DriveGuard is a personal engineering project that brings together
several areas I am interested in, particularly embedded C++,
industrial automation, software testing and real-time systems.

The motor model is deliberately simplified so I can focus on
software behaviour, fault handling and validation. The protection
thresholds are experimental, and the application is not intended
to control real industrial equipment.

### Related projects

- [Industrial Railway PLC Integration](https://github.com/Anisbk00/Industrial-Railway-PLC-Integration)
  — Arduino C++ firmware communicating with an industrial PLC
  through Modbus TCP.

- [ESP32 Industrial Energy Monitoring](https://github.com/Anisbk00/ESP32-Industrial-Energy-Monitoring)
  — Embedded firmware for energy monitoring, MQTT communication
  and data recovery after network interruptions.

---

**Anis BEN KHALIFA**  
Embedded Systems & Autonomous Systems Engineering Student

[GitHub](https://github.com/Anisbk00) ·
[LinkedIn](https://www.linkedin.com/in/anisbenkhalifa/)
[GitHub](https://github.com/Anisbk00) ·
[LinkedIn](https://www.linkedin.com/in/anisbenkhalifa/)
