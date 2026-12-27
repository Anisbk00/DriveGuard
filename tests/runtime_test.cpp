#include <cassert>
#include <iostream>
#include "DriveRuntime.h"

int main() {
    DriveRuntime runtime;

    // Test 1: Initial state
    assert(runtime.getState() == DriveState::Stopped);
    assert(runtime.getTelemetry().tick == 0);

    // Test 2: Start
    bool accepted = runtime.start();

    assert(accepted);
    assert(runtime.getState() == DriveState::Running);

    // Test 3: Normal operation
    for (int i = 0; i < 24; ++i) {
        runtime.step();
    }

    assert(runtime.getState() == DriveState::Running);
    assert(runtime.getTelemetry().temperatureC == 73.0);
    assert(runtime.getFaultHistory().empty());

    // Test 4: Automatic fault detection
    runtime.step();

    assert(runtime.getState() == DriveState::Faulted);
    assert(runtime.hasActiveFaults());

    auto history = runtime.getFaultHistory();

    assert(history.size() == 1);
    assert(history[0].telemetry.tick == 25);
    assert(history[0].code == FaultCode::OverTemprature);

    // Test 5: Reject reset during active fault
    accepted = runtime.reset();
    assert(!accepted);

    // Test 6: Reject start while faulted
    accepted = runtime.start();
    assert(!accepted);

    // Test 7: Simulated cooling
    runtime.step();

    assert(!runtime.hasActiveFaults());
    assert(runtime.getState() == DriveState::Faulted);

    // Test 8: Explicit reset
    accepted = runtime.reset();

    assert(accepted);
    assert(runtime.getState() == DriveState::Stopped);

    // Test 9: Diagnostic history preserved
    assert(runtime.getFaultHistory().size() == 1);

    std::cout << "All runtime integration tests passed!\n";
}