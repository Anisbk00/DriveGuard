#include <iostream>
#include <cassert>
#include "ScenarioSource.h"

int main() {
    std::vector<ScenarioStep> scenario = {
        {35.0, 20.0, 1500},
        {45.0, 60.0, 1500},
        {85.0, 20.0, 1200}
    };

    ScenarioSource source(scenario);

    // Test 1: Initial state
    assert(source.hasNext());
    assert(source.getTelemetry().tick == 0);

    // Test 2: First measurement
    source.step(DriveState::Running);

    auto data = source.getTelemetry();

    assert(data.temperatureC == 35.0);
    assert(data.currentA == 20.0);
    assert(data.tick == 1);

    // Test 3: Second measurement
    source.step(DriveState::Running);

    data = source.getTelemetry();

    assert(data.currentA == 60.0);
    assert(data.tick == 2);

    // Test 4: Last measurement
    source.step(DriveState::Faulted);

    data = source.getTelemetry();

    assert(data.temperatureC == 85.0);
    assert(data.speedRpm == 1200);
    assert(!source.hasNext());

    // Test 5: Reset and replay
    source.reset();

    assert(source.hasNext());
    assert(source.getTelemetry().tick == 0);

    source.step(DriveState::Running);

    assert(source.getTelemetry().temperatureC == 35.0);

    std::cout << "All scenario tests passed!\n";
}