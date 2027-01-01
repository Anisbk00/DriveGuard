# DriveGuard
[![DriveGuard CI](https://github.com/Anisbk00/DriveGuard/actions/workflows/ci.yaml/badge.svg)](https://github.com/Anisbk00/DriveGuard/actions/workflows/ci.yaml)

Motor drive simulation, fault detection and automated software validation in C++17 and Python.

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus)
![Python](https://img.shields.io/badge/Python-3-3776AB?logo=python&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.20+-064F8C?logo=cmake)
![Testing](https://img.shields.io/badge/Testing-GoogleTest-4285F4)
![Streamlit](https://img.shields.io/badge/Dashboard-Streamlit-FF4B4B?logo=streamlit&logoColor=white)

Developed by [Anis BEN KHALIFA](https://github.com/Anisbk00).

I started DriveGuard to better understand how industrial motor drive
software handles faults and how that behaviour can be tested without
access to physical equipment.

The first version was a simple C++ motor simulation. As I added fault
detection, I needed a way to reproduce the same operating conditions
after modifying the code. This led me to implement CSV scenario replay,
automated regression tests and a Python validation framework.

I also developed an interactive dashboard to inspect individual
measurements, investigate fault conditions and compare execution
performance between software revisions.

I later integrated the validation process into GitHub Actions
and deliberately introduced a threshold regression to verify
that the pipeline could detect it before the change reached
the main branch.

[See the regression experiment](#testing-the-regression-detection)

The project follows a Software-in-the-Loop (SIL) approach.

![DriveGuard dashboard](docs/images/dashboard.png)

[Getting started](#getting-started) ·
[Live demonstration](#live-demonstration) ·
[Software architecture](#software-architecture) ·
[Quick commands](#quick-command-reference)

## What DriveGuard does

- Simulates motor speed, current and temperature.
- Manages drive operating states and fault recovery.
- Detects overcurrent and overtemperature conditions.
- Records fault events with their associated measurements.
- Replays operating scenarios from CSV files.
- Processes telemetry using a multithreaded producer-consumer model.
- Runs automated unit and regression tests.
- Measures execution time and detects performance regressions.
- Generates JSON validation reports and visualizes the results.

## Getting started

I developed and tested DriveGuard on Windows using GCC through
MSYS2 UCRT64, CMake and Ninja.

### Requirements

| Tool | Purpose |
|---|---|
| C++17 compiler | Simulation and control logic |
| CMake 3.20+ | Build configuration |
| Ninja | Build execution |
| GoogleTest | Automated testing |
| Python 3 | Validation and reporting |
| Streamlit, Pandas, Plotly | Dashboard |

### 1. Clone the repository

```cmd
git clone https://github.com/Anisbk00/DriveGuard.git
cd DriveGuard
```

### 2. Install the C++ dependencies

If you are using MSYS2, run the following command from the
UCRT64 terminal.

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-gtest
```

Make sure `C:\msys64\ucrt64\bin` is available in your Windows PATH
when using Command Prompt.

### 3. Build the project

Run the following commands from the repository root.

```cmd
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

Configure a separate Release build for performance measurements.

```cmd
cmake -S . -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
```

### 4. Run the automated tests

```cmd
ctest --test-dir build --output-on-failure --timeout 15
```

Expected result:

```text
100% tests passed, 0 tests failed out of 23
```

### 5. Set up the Python environment

```cmd
py -m venv .venv
.venv\Scripts\activate
python -m pip install -r dashboard/requirements.txt
```

## Live demonstration

After [setting up both builds and Python](#getting-started), open Windows Command Prompt in the repository root. Run each block separately.

### 1. Replay normal operation and an overcurrent fault

Each tick, `DriveRuntime` reads one sample from the simulator or a CSV replay.
`FaultDetector` checks the thresholds, `FaultManager` records new events,
and the controller enters `Faulted` if a fault is active.

```cmd
.\build\driveguard.exe scenarios\normal.csv
.\build\driveguard.exe scenarios\overcurrent.csv
ctest --test-dir build -R DG_002 --output-on-failure
```

The first run ends with zero events. The second prints
`FAULT,3,Overcurrent,45,60,1500`. Current drops to zero at tick 4.
The runner shows the measurements, while [DG_002](tests/RegressionTests.cpp)
verifies that the drive still ends in `Faulted`. Recovery requires a reset followed by a separate start command.

### 2. Inject a fault at the exact threshold

Keep temperature and speed constant. Raise the current from 49 A to 50 A
in a temporary CSV, then drop it to zero.

```cmd
set "DG_DEMO=%TEMP%\driveguard-%RANDOM%-%RANDOM%.csv"
> "%DG_DEMO%" echo temperatureC,currentA,speedRpm
>> "%DG_DEMO%" echo 45,49,1500
>> "%DG_DEMO%" echo 45,50,1500
>> "%DG_DEMO%" echo 45,0,1500
.\build\driveguard.exe "%DG_DEMO%"
del "%DG_DEMO%"
```

Expect exactly one event, `FAULT,2,Overcurrent,45,50,1500`.
Changing `>=` to `>` would miss this fault even though the 60 A scenario would still pass.

### 3. Replay the same overcurrent scenario on two threads

```cmd
.\build\driveguard_threaded.exe scenarios\overcurrent.csv
```

Look for ticks 1–5 in order and one fault. The producer runs the drive
logic and pushes samples into a 64-slot FIFO. A mutex protects the queue.
Condition variables let the consumer wait for data and the producer wait
for space. Closing the queue wakes waiting threads so the consumer can
drain the remaining samples before exiting.

### 4. Measure execution time

```cmd
.\build-release\driveguard_benchmark.exe
```

The benchmark times `runtime.step()` across 500 simulated runs of 20 steps.
Compare the average with the maximum and count the cycles over 10 µs.
Host scheduling affects the results, and the timed section excludes queue
transfer and hardware I/O. The largest observed value cannot establish a
worst-case execution time on a real drive.

### 5. Inspect the event visually

```cmd
.venv\Scripts\activate
python tools\validate.py
python -m streamlit run dashboard\app.py
```

In [Overview](http://localhost:8501), choose `overcurrent.csv` and **Current**.
Move from tick 2 to tick 3 to show the jump from 20 A to 60 A.
Open **Validation** for test results and **Performance** for timing data.

**Moving to hardware.** I would implement `ItelemetrySource` for timestamped
sensor readings, check for stale or invalid samples and prevent a full logging
queue from blocking the control loop. On a hardware-in-the-loop bench,
I would replay the same faults and measure the delay from sensor input
to protection output on the target.

### 6. Show a regression caught by CI

Open [PR #1](https://github.com/Anisbk00/DriveGuard/pull/1) and compare the
[failed run](https://github.com/Anisbk00/DriveGuard/actions/runs/52977571289)
with the [passing run](https://github.com/Anisbk00/DriveGuard/actions/runs/52977960871).
Changing `>=` to `>` delayed the temperature fault from tick 4 (75 °C)
to tick 5 (85 °C). Checking the exact tick caught a bug that counting
faults alone would have missed.

## Reproducing an overcurrent fault

The easiest way to understand the project is to run the overcurrent
scenario.

```cmd
.\build\driveguard.exe scenarios\overcurrent.csv
```

The [scenario file](scenarios/overcurrent.csv) contains five
measurements.

| Tick | Temperature | Current | Speed | Drive state |
|---:|---:|---:|---:|---|
| 1 | 35 °C | 20 A | 1500 RPM | Running |
| 2 | 40 °C | 20 A | 1500 RPM | Running |
| 3 | 45 °C | 60 A | 1500 RPM | Faulted |
| 4 | 40 °C | 0 A | 1200 RPM | Faulted |
| 5 | 35 °C | 0 A | 900 RPM | Faulted |

At tick 3, the current reaches 60 A, exceeding the configured
50 A threshold.

The drive enters the faulted state and records the measurements
associated with the event.

```text
DriveGuard - Scenario Runner

Loaded measurements: 5

Tick: 1 | RPM: 1500 | Current: 20 | Temp: 35
Tick: 2 | RPM: 1500 | Current: 20 | Temp: 40
Tick: 3 | RPM: 1500 | Current: 60 | Temp: 45
Tick: 4 | RPM: 1200 | Current: 0 | Temp: 40
Tick: 5 | RPM: 900 | Current: 0 | Temp: 35

Scenario execution completed
Recorded fault events: 1
FAULT,3,Overcurrent,45,60,1500
```

An important part of the implementation is what happens afterwards.
Even when the current returns to zero, the drive remains faulted.

I designed the recovery mechanism to require an explicit reset
followed by a separate start command. Clearing the abnormal
measurement alone cannot restart the drive.

The corresponding regression test can be executed independently.

```cmd
ctest --test-dir build -R DG_002 --output-on-failure
```

It verifies the fault type, the number of recorded events, the exact
detection tick and the final drive state.

### Other operating scenarios

```cmd
.\build\driveguard.exe scenarios\normal.csv
.\build\driveguard.exe scenarios\overtemperature.csv
```

| Scenario | Expected fault events | Detection tick |
|---|---:|---:|
| [Normal operation](scenarios/normal.csv) | 0 | — |
| [Overcurrent](scenarios/overcurrent.csv) | 1 | 3 |
| [Overtemperature](scenarios/overtemperature.csv) | 1 | 4 |

## Running the complete validation workflow

Once the build directories and Python environment have been
configured, the complete validation process can be executed from
the terminal.

### Generate a validation report

```cmd
python tools/validate.py
```

The script performs four operations:

1. Builds the C++ project.
2. Executes the automated test suite.
3. Runs every available CSV scenario.
4. Builds and executes the Release benchmark.

The results are collected in a JSON report containing execution
output, return codes, errors and a UTC timestamp.

### Save a reference baseline

After a successful validation, save the current results as a
reference.

```cmd
python tools/compare.py --save-baseline
```

This operation only needs to be performed when establishing a
baseline. The script refuses to overwrite an existing reference.

### Compare a new execution

After modifying the implementation, run:

```cmd
python tools/validate.py
python tools/compare.py
```

The generated reports are stored locally.

```text
reports/
├── baseline.json
├── validation_report.json
└── comparison.json
```

| File | Content |
|---|---|
| `baseline.json` | Saved reference execution |
| `validation_report.json` | Latest validation results |
| `comparison.json` | Functional and performance differences |

### Launch the dashboard

```cmd
python -m streamlit run dashboard/app.py
```

Open [localhost:8501](http://localhost:8501).

To inspect the overcurrent event:

1. Open the **Overview** tab.
2. Select `overcurrent.csv`.
3. Select **Current**.
4. Move the measurement slider to tick 3.

The dashboard should display a motor speed of 1500 RPM, a current
of 60 A, a temperature of 45 °C and one recorded fault event.

The **Validation** and **Performance** tabs provide the results
of the latest automated execution.

## Software architecture

One of my main design decisions was to keep the drive logic
independent of where its measurements come from.

The runtime accepts a telemetry source through a common interface.
This allows me to switch between generated motor measurements and
recorded CSV scenarios without modifying the controller.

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
    H --> I[Consumer Thread]

    D --> J[Performance Monitor]

    K[Python Validation] --> L[JSON Reports]
    L --> M[Streamlit Dashboard]
```

### Main components

| Component | Responsibility |
|---|---|
| [DriveController](src/DriveController.cpp) | Drive states and operating commands |
| [DriveRuntime](src/DriveRuntime.cpp) | Coordination of each execution cycle |
| [MotorSimulator](src/MotorSimulator.cpp) | Simulated motor measurements |
| [ScenarioLoader](src/ScenarioLoader.cpp) | CSV parsing and input validation |
| [ScenarioSource](src/ScenarioSource.cpp) | Replaying recorded measurements |
| [FaultDetector](src/FaultDetector.cpp) | Evaluation of protection thresholds |
| [FaultManager](src/FaultManager.cpp) | Active faults, event history and reset conditions |
| [TelemetryQueue](src/TelemetryQueue.cpp) | Thread-safe measurement transfer |
| [PerformanceMonitor](src/PerformanceMonitor.cpp) | Execution time statistics |

The C++ implementation uses runtime polymorphism, dependency
injection, smart pointers, move semantics and RAII.

### Drive state machine

```mermaid
stateDiagram-v2
    [*] --> Stopped
    Stopped --> Running : Start
    Running --> Stopped : Stop
    Running --> Faulted : Fault detected
    Faulted --> Stopped : Reset when permitted
```

The controller rejects invalid transitions, including repeated
start commands and attempts to start a faulted drive.

### Fault detection

The current implementation uses two experimental protection
thresholds.

| Fault | Detection condition |
|---|---|
| Overcurrent | Current ≥ 50 A |
| Overtemperature | Temperature ≥ 75 °C |

Each recorded fault includes its type, detection tick, temperature,
current and motor speed.

The thresholds are defined in
[FaultDetector.h](include/FaultDetector.h).

## Multithreaded telemetry

Initially, the simulation and console output were executed
sequentially. I later separated them to investigate how telemetry
could be processed independently of the simulation.

The threaded application uses a producer-consumer model.

```mermaid
flowchart LR
    A[Producer Thread] -->|Push| B[Telemetry Queue]
    B -->|Pop| C[Consumer Thread]
    C --> D[Telemetry Output]
```

The producer advances the simulation and publishes measurements.
The consumer waits for available data and processes it independently.

The queue uses:

- `std::mutex` to protect shared resources.
- `std::lock_guard` for scoped locking.
- `std::unique_lock` and `std::condition_variable` to wait for data
  without busy waiting.

I also implemented a shutdown mechanism that allows the consumer
to process pending measurements before both threads terminate.

Run the multithreaded version:

```cmd
.\build\driveguard_threaded.exe scenarios\overcurrent.csv
```

[Threaded application](threaded_main.cpp) ·
[Queue implementation](src/TelemetryQueue.cpp)

## Testing and verification

The project currently includes 23 automated tests using GoogleTest
and CTest.

| Test suite | Tests | Coverage |
|---|---:|---|
| Drive controller | 7 | State transitions and invalid commands |
| Scenario regression | 3 | Fault type, detection tick and final state |
| Telemetry queue | 6 | FIFO ordering, concurrent transfer and shutdown |
| Performance monitor | 7 | Timing statistics and input validation |

The scenario regression tests execute complete operating sequences
through the runtime.

| Test ID | Expected behaviour |
|---|---|
| DG_001 | Normal operation without recorded faults |
| DG_002 | Overcurrent detected at tick 3 |
| DG_003 | Overtemperature detected at tick 4 |

I kept the regression tests separate from the scenario runner
because a scenario can execute successfully while still producing
an incorrect result.

The regression tests verify the expected behaviour explicitly.

[Browse the test suite](tests)

![Validation dashboard](docs/images/validation.png)

## Continuous integration

I configured GitHub Actions to build and test DriveGuard on
Ubuntu 24.04 whenever changes are pushed to `main` or a pull
request is opened or updated against it.

Since I originally developed the project on Windows, running
the build on Linux also helped me identify portability issues,
including case-sensitive header names and compiler differences.

The workflow runs two independent jobs.

| Job | Checks |
|---|---|
| `build-and-test` | Debug and Release builds, GoogleTest, CSV scenarios and performance benchmark |
| `python-checks` | Python 3.12 environment, dependency installation, syntax checks and dashboard imports |

The workflow also collects diagnostic files, including when
validation fails, so I can investigate the results afterwards.

- `validation_report.json` — Complete validation results.
- `test_results.xml` — JUnit test results.
- `LastTest.log` — CTest execution logs.

These artifacts are retained for 14 days.

[View workflow](.github/workflows/ci.yaml) ·
[Browse CI executions](https://github.com/Anisbk00/DriveGuard/actions)

### Testing the regression detection

To check whether the automated tests could catch an actual
behavioural change, I deliberately introduced a small defect
on a temporary development branch.

I changed the overtemperature detection condition in
[FaultDetector.cpp](src/FaultDetector.cpp).

```diff
- if (telemtry.temperatureC >= FaultDetector::MAX_TEMP)
+ if (telemtry.temperatureC > FaultDetector::MAX_TEMP)
```

The application still compiled successfully. However, the change
delayed fault detection by one simulation cycle.

| Tick | Temperature | Original behaviour | Modified behaviour |
|---:|---:|---|---|
| 3 | 65 °C | Running | Running |
| 4 | 75 °C | Fault detected | Running |
| 5 | 85 °C | Faulted | Fault detected |

The existing regression test checks that the overtemperature
fault occurs at tick 4.

```cpp
EXPECT_EQ(history[0].telemetry.tick, 4u);
```

The CI validation failed after introducing the defect and passed
again after restoring the original comparison.

| Execution | Result |
|---|---|
| [Deliberately introduced regression](https://github.com/Anisbk00/DriveGuard/actions/runs/52977571289) | ❌ Failed |
| [Restored threshold detection](https://github.com/Anisbk00/DriveGuard/actions/runs/52977960871) | ✅ Passed |

I kept the pull request as a record of the experiment and
closed it without merging the defective implementation.

[View regression demonstration — PR #1](https://github.com/Anisbk00/DriveGuard/pull/1)

## Performance measurement

I added a benchmark to investigate how long a single runtime cycle
takes to execute and how this changes as the implementation evolves.

The benchmark performs 10,000 measurements in a Release build,
using `std::chrono::steady_clock`.

```cmd
.\build-release\driveguard_benchmark.exe
```

The performance monitor records:

- Minimum execution duration.
- Maximum execution duration.
- Average execution duration.
- Total number of measured cycles.
- Number of execution budget overruns.

I currently use a 10 µs execution budget as an experimental reference.

The measurements depend on the host machine, operating system,
compiler optimizations and timer resolution. They are intended
for comparing implementations and do not establish hard real-time
guarantees.

[Benchmark implementation](benchmark_main.cpp) ·
[Performance monitor](src/PerformanceMonitor.cpp)

![Performance dashboard](docs/images/performance.png)

## Regression analysis

A software change can introduce performance degradation even when
all functional tests continue to pass.

I developed [compare.py](tools/compare.py) to compare the latest
validation report against a previously saved baseline.

The functional comparison identifies:

- Previously successful scenarios that now fail.
- Missing and newly added scenarios.
- GoogleTest suite regressions.

The performance comparison calculates changes in average and maximum
execution duration, as well as differences in budget overruns.

It also verifies that both benchmarks use the same execution budget
and number of cycles before comparing them.

| Status | Meaning |
|---|---|
| PASSED | Validation succeeded without a performance warning |
| WARNING | Average execution duration increased by more than 20% without a functional failure |
| FAILED | Validation failed or a functional regression was detected |

The 20% threshold is an experimental warning level that I use
during development.

The scripts return a nonzero exit code when validation fails,
allowing them to be integrated into automated build pipelines.

## Dashboard and telemetry integration

The dashboard is implemented using Streamlit, Pandas and Plotly.

| View | Functionality |
|---|---|
| Overview | Interactive telemetry charts, measurement selection and CSV export |
| Validation | Build status, test results, scenario execution and regressions |
| Performance | Execution durations, budget utilization and baseline comparison |

I kept the data acquisition layer separate from the visualization
so I could reuse the same dashboard with different measurement
sources.

The source is configured at the beginning of
[app.py](dashboard/app.py).

```python
SOURCE = "simulation"
```

Three input modes are available.

| Source | Description |
|---|---|
| `simulation` | Measurements recorded by the C++ scenario runner |
| `csv` | Measurements read directly from CSV scenarios |
| `hardware` | Measurements imported from an external hardware CSV export |

### Using external measurements

To display measurements exported from another system, configure
the hardware source.

```python
SOURCE = "hardware"

HARDWARE_FILE = ROOT / "data/telemetry.csv"
```

The dashboard expects the following measurement format.

```csv
tick,speedRpm,currentA,temperatureC
1,1500,20.0,35.0
2,1500,20.0,40.0
3,1500,60.0,45.0
```

External column names can also be mapped to the internal format.

```python
COLUMN_MAP = {
    "sample": "tick",
    "motor_speed": "speedRpm",
    "motor_current": "currentA",
    "motor_temperature": "temperatureC"
}
```

The current hardware adapter supports read-only CSV imports.
A different acquisition method can be implemented in
`load_hardware()` without changing the visualization code.

## Creating a custom scenario

Additional operating conditions can be tested without recompiling
the application.

Create a file inside the `scenarios` directory, for example
`custom.csv`.

```csv
temperatureC,currentA,speedRpm
30.0,10.0,500
35.0,20.0,1000
40.0,30.0,1500
45.0,55.0,1500
40.0,0.0,1200
```

Run the new scenario:

```cmd
.\build\driveguard.exe scenarios\custom.csv
```

In this example, the current reaches 55 A at tick 4 and should
trigger an overcurrent event.

The Python validation script automatically discovers CSV files
inside the scenarios directory. A dedicated regression test can
then be added to verify the expected behaviour.

## Repository structure

```text
DriveGuard/
├── .github/
│   └── workflows/
│       └── ci.yaml             Continuous integration
├── .streamlit/                 Dashboard configuration
├── include/                    C++ headers and interfaces
├── src/                        C++ implementation
├── tests/                      GoogleTest test suites
├── scenarios/                  CSV operating scenarios
├── tools/
│   ├── validate.py             Automated validation
│   └── compare.py              Baseline comparison
├── dashboard/
│   ├── app.py                  Monitoring dashboard
│   └── requirements.txt        Python dependencies
├── docs/
│   └── images/                 Dashboard screenshots
├── reports/                    Locally generated reports
├── main.cpp                    Scenario runner
├── threaded_main.cpp           Multithreaded application
├── benchmark_main.cpp          Performance benchmark
└── CMakeLists.txt              Build configuration
```

The build directories and validation reports are generated locally.

## Quick command reference

The following commands assume the project has already been
configured and are intended to be run from the repository root.

### Build and test

```cmd
cmake --build build
ctest --test-dir build --output-on-failure
```

### Run the simulation

```cmd
.\build\driveguard.exe scenarios\normal.csv
.\build\driveguard.exe scenarios\overcurrent.csv
.\build\driveguard.exe scenarios\overtemperature.csv
```

### Run the threaded application and benchmark

```cmd
.\build\driveguard_threaded.exe scenarios\overcurrent.csv
cmake --build build-release
.\build-release\driveguard_benchmark.exe
```

### Run validation and launch the dashboard

With an existing baseline:

```cmd
.venv\Scripts\activate
python tools/validate.py
python tools/compare.py
python -m streamlit run dashboard/app.py
```

## Related projects

- [Industrial Railway PLC Integration](https://github.com/Anisbk00/Industrial-Railway-PLC-Integration)
  — Arduino C++ firmware communicating with an industrial PLC
  through Modbus TCP.

- [ESP32 Industrial Energy Monitoring](https://github.com/Anisbk00/ESP32-Industrial-Energy-Monitoring)
  — Embedded firmware for energy monitoring, MQTT communication,
  buffering and data recovery after network interruptions.

---

**Anis BEN KHALIFA**  
Embedded Systems & Autonomous Systems Engineering Student

[GitHub](https://github.com/Anisbk00) ·
[LinkedIn](https://www.linkedin.com/in/anisbenkhalifa/)
