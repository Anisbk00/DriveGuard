#include <iostream>
#include <cassert>
#include "ScenarioLoader.h"

int main() {
    // Test 1: Normal scenario
    auto normal = ScenarioLoader::load(
        "scenarios/normal.csv"
    );

    assert(normal.size() == 6);

    assert(normal[0].temperatureC == 25.0);
    assert(normal[0].currentA == 0.0);
    assert(normal[0].speedRpm == 0);

    // Test 2: Overcurrent scenario
    auto overcurrent = ScenarioLoader::load(
        "scenarios/overcurrent.csv"
    );

    assert(overcurrent.size() == 5);
    assert(overcurrent[2].currentA == 60.0);

    // Test 3: Overtemperature scenario
    auto overtemperature = ScenarioLoader::load(
        "scenarios/overtemperature.csv"
    );

    assert(overtemperature.size() == 6);
    assert(overtemperature[3].temperatureC == 75.0);

    std::cout << "All loader tests passed!\n";
}