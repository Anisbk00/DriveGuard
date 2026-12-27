#include <cassert>
#include <iostream>
#include "DriveController.h"
#include "MotorSimulator.h"



int main(){
    DriveController drive;
    MotorSimulatior motor;
    telemetry data=motor.getTelemetry();
// Test 1: Initial measurements
    assert(data.speedRpm == 0);
    assert(data.currentA == 0.0);
    assert(data.temperatureC == 25.0);
    assert(data.tick == 0);

    // Test 2: First simulation step
    drive.start();
    motor.step(drive.getState_());

    data = motor.getTelemetry();

    assert(data.speedRpm == 300);
    assert(data.currentA == 40.0);
    assert(data.temperatureC == 27.0);
    assert(data.tick == 1);

    // Test 3: Speed limit
    for (int i = 0; i < 5; i++) {
        motor.step(drive.getState_());
    }

    data = motor.getTelemetry();

    assert(data.speedRpm == 1500);
    assert(data.currentA == 20.0);
    assert(data.temperatureC == 37.0);
    assert(data.tick == 6);

    // Test 4: Stopping
    drive.stop();
    motor.step(drive.getState_());

    data = motor.getTelemetry();

    assert(data.speedRpm == 1200);
    assert(data.currentA == 0.0);
    assert(data.temperatureC == 36.0);

    // Test 5: Faulted state
    drive.reportFault();
    motor.step(drive.getState_());

    data = motor.getTelemetry();

    assert(data.speedRpm == 900);
    assert(data.currentA == 0.0);
    assert(data.temperatureC == 35.0);

    // Test 6: Minimum limits
    for (int i = 0; i < 20; i++) {
        motor.step(drive.getState_());
    }

    data = motor.getTelemetry();

    assert(data.speedRpm == 0);
    assert(data.temperatureC == 25.0);
    assert(data.tick == 28);

    std::cout << "All telemetry tests passed!\n";
}