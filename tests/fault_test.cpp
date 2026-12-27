#include <cassert>
#include <iostream>
#include "FaultDetector.h"
#include "MotorSimulator.h"

int main() {
    FaultDetector detector;
    telemetry data;

    // Test 1: Normal operation
    data.temperatureC = 35.0;
    data.currentA = 20.0;

    auto faults = detector.detect(data);
    assert(faults.empty());

    // Test 2: Just below both limits
    data.temperatureC = 74.0;
    data.currentA = 49.0;

    faults = detector.detect(data);
    assert(faults.empty());

    // Test 3: Temperature threshold
    data.temperatureC = 75.0;
    data.currentA = 20.0;

    faults = detector.detect(data);

    assert(faults.size() == 1);
    assert(faults[0] == FaultCode::OverTemprature);

    // Test 4: Current threshold
    data.temperatureC = 40.0;
    data.currentA = 50.0;

    faults = detector.detect(data);

    assert(faults.size() == 1);
    assert(faults[0] == FaultCode::OverCurrent);

    // Test 5: Simultaneous faults
    data.temperatureC = 90.0;
    data.currentA = 70.0;

    faults = detector.detect(data);

    assert(faults.size() == 2);
    assert(faults[0] == FaultCode::OverTemprature);
    assert(faults[1] == FaultCode::OverCurrent);

    std::cout << "All fault detection tests passed!\n";
}