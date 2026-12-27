#include <cassert>
#include <iostream>
#include "FaultManager.h"

int main() {
    FaultManager manager;
    FaultDetector detector;
    telemetry data;

    // Test 1: No measurements received
    assert(!manager.canReset());

    // Test 2: Normal telemetry
    manager.update(data, detector.detect(data));

    assert(!manager.hasActiveFaults());
    assert(manager.canReset());

    // Test 3: First fault
    data.tick = 1;
    data.temperatureC = 80.0;

    manager.update(data, detector.detect(data));

    assert(manager.hasActiveFaults());
    assert(!manager.canReset());
    assert(manager.getHistory().size() == 1);

    // Test 4: Same fault persists
    data.tick = 2;
    data.temperatureC = 85.0;

    manager.update(data, detector.detect(data));

    assert(manager.getHistory().size() == 1);

    // Test 5: Additional fault appears
    data.tick = 3;
    data.currentA = 60.0;

    manager.update(data, detector.detect(data));

    assert(manager.getHistory().size() == 2);

    // Test 6: All faults disappear
    data.tick = 4;
    data.temperatureC = 35.0;
    data.currentA = 20.0;

    manager.update(data, detector.detect(data));

    assert(!manager.hasActiveFaults());
    assert(manager.canReset());
    assert(manager.getHistory().size() == 2);

    // Test 7: Temperature fault reappears
    data.tick = 5;
    data.temperatureC = 90.0;

    manager.update(data, detector.detect(data));

    auto history = manager.getHistory();

    assert(history.size() == 3);

    // Test 8: Original snapshot preserved
    assert(history[0].telemetry.tick == 1);
    assert(history[0].telemetry.temperatureC == 80.0);
    assert(history[0].code == FaultCode::OverTemprature);

    std::cout << "All fault manager tests passed!\n";
}